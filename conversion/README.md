English | [简体中文](./README_cn.md)

# RepGhost Model Conversion

Three steps: export deploy-mode + CLE ONNX -> prepare `224×224` center-cropped calibration images -> quantized compile with `bstnnx_run` (`bsnn_tools:8.3.1`). Training-side code is not part of this repository.

## Published Models

| Model | Input | Calibration Method | NX-5000-D016-M DAGs | Format |
|---|---|---|:---:|---|
| `repghost_0_5x` | `1×3×224×224` BGR888P (`WHD`, `pitch_w=256`, on-chip BGR→RGB Prep) | `weight_perchannel_kl` | 31 | `.bin` model package |
| `repghost_0_58x` | `1×3×224×224` BGR888P (`WHD`, `pitch_w=256`, on-chip BGR→RGB Prep) | `weight_perchannel_kl` | 31 | `.bin` model package |
| `repghost_0_8x` | `1×3×224×224` BGR888P (`WHD`, `pitch_w=256`, on-chip BGR→RGB Prep) | `weight_perchannel` | 31 | `.bin` model package |
| `repghost_1_0x` | `1×3×224×224` BGR888P (`WHD`, `pitch_w=256`, on-chip BGR→RGB Prep) | `weight_perchannel_kl` | 31 | `.bin` model package |
| `repghost_1_11x` | `1×3×224×224` BGR888P (`WHD`, `pitch_w=256`, on-chip BGR→RGB Prep) | `weight_perchannel_kl` | 31 | `.bin` model package |
| `repghost_1_3x` | `1×3×224×224` BGR888P (`WHD`, `pitch_w=256`, on-chip BGR→RGB Prep) | `weight_perchannel_kl` | 31 | `.bin` model package |
| `repghost_1_5x` | `1×3×224×224` BGR888P (`WHD`, `pitch_w=256`, on-chip BGR→RGB Prep) | `weight_perchannel_kl` | 31 | `.bin` model package |
| `repghost_2_0x` | `1×3×224×224` BGR888P (`WHD`, `pitch_w=256`, on-chip BGR→RGB Prep) | `weight_perchannel_kl` | 31 | `.bin` model package |

## Key Conversion Notes

1. **Step 1 — Re-parameterization & Exact Bias-Aware CLE (`assets/<variant>/<variant>.onnx`)**:
   - Upstream implementation: ChengpengChen/RepGhost (MIT) — https://github.com/ChengpengChen/RepGhost (`state_dict_ema` checkpoints).
   - Each model is converted to deploy mode via `repghost_model_convert()`, fusing the parallel `fusion_bn` identity branch into the 3×3 depthwise `cheap_operation` conv.
   - Because fused depthwise weights reach magnitudes up to `70.27` (exceeding NX-5000-D016-M's INT8 weight scale ceiling `3.96875`), iterative **bias-aware Cross-Layer Equalization (CLE)** is applied across consecutive `Conv -> [ReLU] -> DWConv/PWConv` pairs before ONNX export (`max_diff <= 1.57e-5` vs PyTorch FP32, mathematically equivalent, zero retraining).
   - All 8 static `[1, 3, 224, 224]` ONNX files (`input` → `output`, 212 nodes) are archived under `assets/`.
2. **Step 2 — Calibration Data**:
   - Prepare 100 representative `224×224` images using ImageNet validation spatial preprocessing (resize shorter side to `256 = floor(224 / 0.875)` with bicubic interpolation, center-crop `224×224`) and place them in `./calibration_images/coco_val_224`.
   - NX-5000-D016-M's hardware `Prep` engine requires `scale` to be an exact integer multiple of $2^{-12} = 1/4096$:
     - `source_image_format: BGR`, `target_image_format: RGB`
     - `mean: [123.675, 116.28, 103.53]`
     - `scale: [0.01708984375, 0.017578125, 0.017333984375]` (`[70, 72, 71] / 4096`)
3. **Step 3 — Quantized Compile (`bstnnx_run`, `bsnn_tools:8.3.1`)**:

```bash
cd conversion
bstnnx_run --config configs/c1200/repghost_1_0x_c1200.yaml --result_dir ./output/repghost_1_0x_c1200 --extra save_output_level=1   # NX-5000-D016-M
bstnnx_run --config configs/a1000/repghost_1_0x_a1000.yaml --result_dir ./output/repghost_1_0x_a1000 --extra save_output_level=1   # NX-3000-D008-M
```

## Variant Configs (8 C1200 + 8 A1000 YAMLs)

- `repghost_0_5x`: [`configs/c1200/repghost_0_5x_c1200.yaml`](./configs/c1200/repghost_0_5x_c1200.yaml) / [`configs/a1000/repghost_0_5x_a1000.yaml`](./configs/a1000/repghost_0_5x_a1000.yaml)
- `repghost_0_58x`: [`configs/c1200/repghost_0_58x_c1200.yaml`](./configs/c1200/repghost_0_58x_c1200.yaml) / [`configs/a1000/repghost_0_58x_a1000.yaml`](./configs/a1000/repghost_0_58x_a1000.yaml)
- `repghost_0_8x`: [`configs/c1200/repghost_0_8x_c1200.yaml`](./configs/c1200/repghost_0_8x_c1200.yaml) / [`configs/a1000/repghost_0_8x_a1000.yaml`](./configs/a1000/repghost_0_8x_a1000.yaml)
- `repghost_1_0x`: [`configs/c1200/repghost_1_0x_c1200.yaml`](./configs/c1200/repghost_1_0x_c1200.yaml) / [`configs/a1000/repghost_1_0x_a1000.yaml`](./configs/a1000/repghost_1_0x_a1000.yaml)
- `repghost_1_11x`: [`configs/c1200/repghost_1_11x_c1200.yaml`](./configs/c1200/repghost_1_11x_c1200.yaml) / [`configs/a1000/repghost_1_11x_a1000.yaml`](./configs/a1000/repghost_1_11x_a1000.yaml)
- `repghost_1_3x`: [`configs/c1200/repghost_1_3x_c1200.yaml`](./configs/c1200/repghost_1_3x_c1200.yaml) / [`configs/a1000/repghost_1_3x_a1000.yaml`](./configs/a1000/repghost_1_3x_a1000.yaml)
- `repghost_1_5x`: [`configs/c1200/repghost_1_5x_c1200.yaml`](./configs/c1200/repghost_1_5x_c1200.yaml) / [`configs/a1000/repghost_1_5x_a1000.yaml`](./configs/a1000/repghost_1_5x_a1000.yaml)
- `repghost_2_0x`: [`configs/c1200/repghost_2_0x_c1200.yaml`](./configs/c1200/repghost_2_0x_c1200.yaml) / [`configs/a1000/repghost_2_0x_a1000.yaml`](./configs/a1000/repghost_2_0x_a1000.yaml)

## Input & Output Protocol

- **Input**: `rf_000_DMA_IN_000_ts` (`input`), `UINT8`, `WHD`, `size=[224, 224, 3, 1]`, `pitch=[256, 224, 3, 1]`. Supply planar **BGR** `uint8` (NX-5000-D016-M Prep converts BGR→RGB and applies mean/scale on-chip).
- **Output**: `ddr_rf_output_ts` (`output`), `INT8`, `DWH`, `size=[1000, 1, 1, 1]`, `pitch=[1008, 1, 1, 1]` (1000 ImageNet class logits). Dequantize by `dequant_scale` and apply softmax to obtain probabilities. See `runtime/python/pybsnn_demo.py` and `runtime/cpp/src/image_process.cpp`.
