English | [简体中文](./README_cn.md)

# RepGhost

Supported platforms: **NX-3000-D008-M** and **NX-5000-D016-M**.

Deployment sample of **RepGhostNet** (all **8** ImageNet-1k classification width variants: `0.5x`, `0.58x`, `0.8x`, `1.0x`, `1.11x`, `1.3x`, `1.5x`, `2.0x`, `224×224`): model conversion configs & ONNX assets, precompiled model packages, Python (`pybsnn`) & C++ (`libbsnnrt`) runtimes, and on-board benchmark/accuracy reports.

## Overview

- **Task**: Image Classification (ImageNet-1k, 1000 classes)
- **Paper**: *RepGhost: A Hardware-Efficient Ghost Module via Re-parameterization* (https://arxiv.org/abs/2211.06088)
- **Official Implementation**: ChengpengChen/RepGhost (MIT) — https://github.com/ChengpengChen/RepGhost
- **Quantization Key Technique**: Structural re-parameterization (`repghost_model_convert()`) + mathematically exact **bias-aware Cross-Layer Equalization (CLE)** (`max_diff <= 1.57e-5` vs PyTorch FP32, zero retraining), keeping all non-stem Conv weights within NX-5000-D016-M's INT8 weight ceiling (`3.96875`). All **8 / 8** models compile as single-part graphs (`31` DAGs).

Training-side code is NOT part of this repository (see [`conversion/README.md`](./conversion/README.md)).

Quantized Top-5 hit rate measures agreement with float predictions on 200 COCO images. Official ImageNet-1k classification accuracy is listed separately.

## NPU inference benchmark

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds.

| Model | Packages | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `repghost_0_58x` | 1 | 2.031 / 492.44 ([1](benchmarks/a1000/repghost_0_58x-a1000/performance.md)) | 1.269 / 787.98 ([1](benchmarks/c1200/repghost_0_58x-c1200/performance.md)) |
| `repghost_0_5x` | 1 | 1.941 / 515.30 ([1](benchmarks/a1000/repghost_0_5x-a1000/performance.md)) | 1.206 / 829.23 ([1](benchmarks/c1200/repghost_0_5x-c1200/performance.md)) |
| `repghost_0_8x` | 1 | 2.131 / 469.19 ([1](benchmarks/a1000/repghost_0_8x-a1000/performance.md)) | 1.365 / 732.60 ([1](benchmarks/c1200/repghost_0_8x-c1200/performance.md)) |
| `repghost_1_0x` | 1 | 2.293 / 436.12 ([1](benchmarks/a1000/repghost_1_0x-a1000/performance.md)) | 1.475 / 677.91 ([1](benchmarks/c1200/repghost_1_0x-c1200/performance.md)) |
| `repghost_1_11x` | 1 | 2.483 / 402.76 ([1](benchmarks/a1000/repghost_1_11x-a1000/performance.md)) | 1.587 / 630.10 ([1](benchmarks/c1200/repghost_1_11x-c1200/performance.md)) |
| `repghost_1_3x` | 1 | 2.584 / 386.93 ([1](benchmarks/a1000/repghost_1_3x-a1000/performance.md)) | 1.705 / 586.63 ([1](benchmarks/c1200/repghost_1_3x-c1200/performance.md)) |
| `repghost_1_5x` | 1 | 2.865 / 349.09 ([1](benchmarks/a1000/repghost_1_5x-a1000/performance.md)) | 1.896 / 527.54 ([1](benchmarks/c1200/repghost_1_5x-c1200/performance.md)) |
| `repghost_2_0x` | 1 | 3.246 / 308.08 ([1](benchmarks/a1000/repghost_2_0x-a1000/performance.md)) | 2.216 / 451.27 ([1](benchmarks/c1200/repghost_2_0x-c1200/performance.md)) |

Numbered links lead to individual reports. See [test conditions and reproduction commands](./evaluator/README.md).

The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The original C++ demo includes input and output memory synchronization.

## Supported Models (Aura C1200, `224×224`)

| Model | Input | PyBSNN FPS (Med) | Quant Top-5 Hit (200 imgs) |
| --- | --- | ---: | ---: |
| `repghost_0_5x` | 224×224 | 1031.48 | 85.5% |
| `repghost_0_58x` | 224×224 | 983.41 | 92.0% |
| `repghost_0_8x` | 224×224 | 907.56 | 88.0% |
| `repghost_1_0x` *(default)* | 224×224 | 796.62 | 97.5% |
| `repghost_1_11x` | 224×224 | 730.78 | **99.5%** |
| `repghost_1_3x` | 224×224 | 716.67 | 90.0% |
| `repghost_1_5x` | 224×224 | 628.39 | 99.0% |
| `repghost_2_0x` | 224×224 | 531.27 | 99.0% |

Official ImageNet-1k accuracy on labeled data (separate reference)

| Model | Official FP32 Top-1 / Top-5 (%) |
| --- | :---: |
| `repghost_0_5x` | 66.95 / 86.93 |
| `repghost_0_58x` | 68.94 / 88.42 |
| `repghost_0_8x` | 72.24 / 90.49 |
| `repghost_1_0x` *(default)* | 74.22 / 91.55 |
| `repghost_1_11x` | 75.07 / 92.19 |
| `repghost_1_3x` | 76.37 / 92.90 |
| `repghost_1_5x` | 77.45 / 93.50 |
| `repghost_2_0x` | 78.81 / 94.33 |

NX-5000-D016-M timing is the median of post-warmup C++ `libbsnnrt` (`sync+run+wait+sync`) calls measured with a board-side monotonic clock (`std::chrono::steady_clock`, 10 warmup + 50 timed runs); FPS = 1000 / latency, excluding CPU pre/postprocessing.

## Supported Models (Kalos A1000, `224×224`)

| Model | Input | PyBSNN FPS (Med) | Quant Top-5 Hit (200 imgs) |
| --- | --- | ---: | ---: |
| `repghost_0_5x` | 224×224 | 441.24 | 88.0% |
| `repghost_0_58x` | 224×224 | 412.34 | 89.0% |
| `repghost_0_8x` | 224×224 | 405.86 | 91.5% |
| `repghost_1_0x` *(default)* | 224×224 | 364.92 | **99.5%** |
| `repghost_1_11x` | 224×224 | 328.54 | 99.0% |
| `repghost_1_3x` | 224×224 | 327.77 | 93.5% |
| `repghost_1_5x` | 224×224 | 295.11 | **100.0%** |
| `repghost_2_0x` | 224×224 | 254.20 | 98.0% |

Official ImageNet-1k accuracy on labeled data (separate reference)

| Model | Official FP32 Top-1 / Top-5 (%) |
| --- | :---: |
| `repghost_0_5x` | 66.95 / 86.93 |
| `repghost_0_58x` | 68.94 / 88.42 |
| `repghost_0_8x` | 72.24 / 90.49 |
| `repghost_1_0x` *(default)* | 74.22 / 91.55 |
| `repghost_1_11x` | 75.07 / 92.19 |
| `repghost_1_3x` | 76.37 / 92.90 |
| `repghost_1_5x` | 77.45 / 93.50 |
| `repghost_2_0x` | 78.81 / 94.33 |

## Layout

```text
.
├── conversion/                   # 8 NX-5000-D016-M + 8 NX-3000-D008-M YAMLs and deploy-mode + CLE ONNX assets
├── evaluator/                    # NX-5000-D016-M & NX-3000-D008-M benchmarks and 200-image Float vs Quant accuracy
├── model/                        # 8 NX-5000-D016-M + 8 NX-3000-D008-M precompiled 5-file model packages (c1200/, a1000/)
├── runtime/python/               # PyBSNN Python runtime (auto-detects NX-5000-D016-M / NX-3000-D008-M)
├── runtime/cpp/                  # C++ runtime source, build.sh [c1200|a1000], run_demo.sh, bundled usr/ SDK
├── runtime/prebuild/             # Cross-compiled AArch64 binaries (repghost-c1200, repghost-a1000)
└── test_data/                    # Input images (bus.jpg, 000000000139.jpg) + board output
```

## Quick start

Copy the repository to the target board with its directory structure and executable permissions intact. Use `a1000` for NX-3000-D008-M and `c1200` for NX-5000-D016-M. The board needs libbsnnrt 0.13.0. The Python examples also require PyBSNN for the installed image, NumPy and OpenCV. Run each example separately from the repository root on the board.

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_demo.py --all)
```

### C++

Skip compilation when using the supplied binaries. The launcher selects the package for the detected board.

```bash
(cd runtime/cpp && bash run_demo.sh)
(cd runtime/cpp && bash run_demo.sh --all)
```

### Optional host cross-compilation

From the repository root in the SDK container supplied for the target board, choose one command for that platform.

```bash
# NX-5000-D016-M
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
# NX-3000-D008-M
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

Deploy the resulting binary from `runtime/prebuild/` with the repository, including `model/`, `test_data/` and runtime dependencies. Run the C++ example above on the board.

## On-Board Visual Result

![cls](./test_data/bus_cls.jpg)

## Evaluation

Full NX-5000-D016-M `bsnn_sample_internal`, C++ `libbsnnrt`, Python `pybsnn` benchmarks, and 200-image Float vs Quant ONNX classification metrics are in [`evaluator/README.md`](./evaluator/README.md).
