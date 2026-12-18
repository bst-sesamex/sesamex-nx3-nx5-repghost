import argparse
import math
import os
import sys
import time

import cv2
import numpy as np
from pybsnn import BSNNLite

ALL_VARIANTS = [
    "repghost_0_5x",
    "repghost_0_58x",
    "repghost_0_8x",
    "repghost_1_0x",
    "repghost_1_11x",
    "repghost_1_3x",
    "repghost_1_5x",
    "repghost_2_0x",
]


def softmax(x):
    e_x = np.exp(x - np.max(x))
    return e_x / np.sum(e_x)


class RepGhostDemo:
    def __init__(self, model_path, input_size=224, crop_pct=0.875):
        self.model = BSNNLite(model_path)
        self.input_size = input_size
        self.crop_pct = crop_pct

    def preprocess(self, img_bgr):
        """ImageNet/timm spatial preprocess (256 -> center-crop 224) + planar BGR uint8.

        C1200's on-chip Prep engine converts BGR -> RGB and applies ImageNet mean/scale
        normalization directly in hardware.
        """
        h, w = img_bgr.shape[:2]
        if w == self.input_size and h == self.input_size:
            cropped = img_bgr
        else:
            scale_size = int(math.floor(self.input_size / self.crop_pct))
            if w < h:
                nw = scale_size
                nh = int(round(h * scale_size / w))
            else:
                nh = scale_size
                nw = int(round(w * scale_size / h))
            resized = cv2.resize(img_bgr, (nw, nh), interpolation=cv2.INTER_CUBIC)
            left = max(0, (nw - self.input_size) // 2)
            top = max(0, (nh - self.input_size) // 2)
            cropped = resized[top : top + self.input_size, left : left + self.input_size]
            if cropped.shape[0] != self.input_size or cropped.shape[1] != self.input_size:
                cropped = cv2.resize(
                    cropped, (self.input_size, self.input_size), interpolation=cv2.INTER_CUBIC
                )
        return np.ascontiguousarray(cropped.transpose(2, 0, 1), dtype=np.uint8)

    def postprocess(self, raw_outputs, topk=5):
        logits = raw_outputs[0].reshape(-1).astype(np.float32)
        probs = softmax(logits)
        top_idx = np.argsort(logits)[-topk:][::-1]
        return [
            {
                "class_id": int(idx),
                "prob": float(probs[idx]),
                "logit": float(logits[idx]),
            }
            for idx in top_idx
        ]

    def run(self, image_path, topk=5, warmup=3, runs=10):
        img_orig = cv2.imread(image_path)
        if img_orig is None:
            print(f"Error: Could not read image {image_path}")
            return None, None, 0.0

        img_input = self.preprocess(img_orig)
        for _ in range(max(0, warmup)):
            _ = self.model.inference([img_input])

        times_ms = []
        raw_outputs = None
        for _ in range(max(1, runs)):
            t0 = time.perf_counter()
            raw_outputs = self.model.inference([img_input])
            times_ms.append((time.perf_counter() - t0) * 1000.0)

        med_ms = float(np.median(times_ms))
        print(
            f"-> pybsnn inference time (median of {len(times_ms)}): "
            f"{med_ms:.3f} ms ({1000.0 / med_ms:.2f} FPS)"
        )
        return self.postprocess(raw_outputs, topk=topk), img_orig, med_ms


def draw_results(img, results):
    vis = img.copy()
    y = 28
    for i, res in enumerate(results[:5]):
        label = f"Top{i + 1}: class={res['class_id']} prob={res['prob']:.4f} (logit={res['logit']:.2f})"
        cv2.putText(vis, label, (12, y), cv2.FONT_HERSHEY_SIMPLEX, 0.55, (0, 0, 0), 3, cv2.LINE_AA)
        cv2.putText(vis, label, (12, y), cv2.FONT_HERSHEY_SIMPLEX, 0.55, (0, 255, 0), 1, cv2.LINE_AA)
        y += 24
    return vis


def main():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    py_utils = os.path.normpath(os.path.join(base_dir, "../../../../../utils/py_utils/deploy"))
    if os.path.isdir(py_utils):
        sys.path.insert(0, py_utils)
        from pybsnn_paths import resolve_model_dir, resolve_prebuild_asset
    else:
        def resolve_model_dir(sdir, variant):
            return os.path.normpath(os.path.join(sdir, "../../model/c1200", f"{variant}-c1200"))

        def resolve_prebuild_asset(sdir, *parts):
            return os.path.normpath(os.path.join(sdir, "../../test_data", *parts))

    parser = argparse.ArgumentParser(description="RepGhost PyBSNN Classification Demo (C1200)")
    parser.add_argument(
        "--variant",
        default="repghost_1_0x",
        choices=ALL_VARIANTS,
        help="RepGhost variant name (default: repghost_1_0x)",
    )
    parser.add_argument("--model", default=None, help="Explicit model directory or .meta path")
    parser.add_argument("--image", default=resolve_prebuild_asset(base_dir, "bus.jpg"))
    parser.add_argument("--output", default="pybsnn_result.jpg")
    parser.add_argument("--topk", type=int, default=5)
    parser.add_argument("--warmup", type=int, default=3)
    parser.add_argument("--runs", type=int, default=10)
    parser.add_argument("--all", action="store_true", help="Run all 8 RepGhost variants")
    args = parser.parse_args()

    variants = ALL_VARIANTS if args.all else [args.variant]
    for variant in variants:
        model_path = args.model if (args.model and not args.all) else resolve_model_dir(base_dir, variant)
        print(f"Running RepGhost PyBSNN Demo ({variant})...\nModel: {model_path}\nImage: {args.image}")
        demo = RepGhostDemo(model_path)
        results, img, _ = demo.run(args.image, topk=args.topk, warmup=args.warmup, runs=args.runs)
        if not results:
            sys.exit(1)

        print(f"Top-{len(results)} Predictions ({variant}):")
        for i, res in enumerate(results):
            print(f"  [{i}] class_id={res['class_id']}  prob={res['prob']:.4f}  logit={res['logit']:.3f}")

        if not args.all or variant == "repghost_1_0x":
            vis = draw_results(img, results)
            cv2.imwrite(args.output, vis)
            print(f"Saved result to {args.output}")


if __name__ == "__main__":
    main()
