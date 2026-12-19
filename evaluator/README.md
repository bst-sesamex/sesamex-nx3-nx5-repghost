English | [简体中文](./README_cn.md)

# RepGhost Evaluation & Benchmarks

## NPU inference benchmark

2026-12-18 · libbsnnrt 0.13.0 · firmware master-v8.0.0 · automatic engine selection.

| Board | System | Kernel | bstnpu driver |
|---|---|---|---|
| NX-3000-D008-M | 2.1.0_20261117-001338_371859 | 5.10.59+2.0.0-rt52 | 0.1.5 |
| NX-5000-D016-M | V2.1.1_20261210-224245_391612 | 6.1.64-rt17 | 0.2.3 |

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds.

An independent two-call probe sets N to 50 below 15 ms, 20 from 15 to under 80 ms, 8 from 80 to under 300 ms, or 3 at 300 ms and above. Single-package rates use unrounded latency. Split estimates add the reported millisecond values. A separate stability test runs for at least five seconds and counts calls by completion status. Numbered links lead to the reports. Timing does not verify accuracy.

| Model | Packages | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `repghost_0_58x` | 1 | 2.031 / 492.44 ([1](../benchmarks/a1000/repghost_0_58x-a1000/performance.md)) | 1.269 / 787.98 ([1](../benchmarks/c1200/repghost_0_58x-c1200/performance.md)) |
| `repghost_0_5x` | 1 | 1.941 / 515.30 ([1](../benchmarks/a1000/repghost_0_5x-a1000/performance.md)) | 1.206 / 829.23 ([1](../benchmarks/c1200/repghost_0_5x-c1200/performance.md)) |
| `repghost_0_8x` | 1 | 2.131 / 469.19 ([1](../benchmarks/a1000/repghost_0_8x-a1000/performance.md)) | 1.365 / 732.60 ([1](../benchmarks/c1200/repghost_0_8x-c1200/performance.md)) |
| `repghost_1_0x` | 1 | 2.293 / 436.12 ([1](../benchmarks/a1000/repghost_1_0x-a1000/performance.md)) | 1.475 / 677.91 ([1](../benchmarks/c1200/repghost_1_0x-c1200/performance.md)) |
| `repghost_1_11x` | 1 | 2.483 / 402.76 ([1](../benchmarks/a1000/repghost_1_11x-a1000/performance.md)) | 1.587 / 630.10 ([1](../benchmarks/c1200/repghost_1_11x-c1200/performance.md)) |
| `repghost_1_3x` | 1 | 2.584 / 386.93 ([1](../benchmarks/a1000/repghost_1_3x-a1000/performance.md)) | 1.705 / 586.63 ([1](../benchmarks/c1200/repghost_1_3x-c1200/performance.md)) |
| `repghost_1_5x` | 1 | 2.865 / 349.09 ([1](../benchmarks/a1000/repghost_1_5x-a1000/performance.md)) | 1.896 / 527.54 ([1](../benchmarks/c1200/repghost_1_5x-c1200/performance.md)) |
| `repghost_2_0x` | 1 | 3.246 / 308.08 ([1](../benchmarks/a1000/repghost_2_0x-a1000/performance.md)) | 2.216 / 451.27 ([1](../benchmarks/c1200/repghost_2_0x-c1200/performance.md)) |

### Reproduce on the board

Install g++ with C++17 support and the libbsnnrt and libbsrpc development files on the board. Start Bash at the repository root and select the target platform.

```bash
CHIP=c1200  # NX-5000-D016-M: c1200, NX-3000-D008-M: a1000
sh tools/bench/build.sh
for pkg in model/"$CHIP"/*/; do
    [ -f "$pkg/weights.bin" ] || continue
    printf "%s\n" "$pkg"
    sh tools/benchmark.sh "$pkg" || break
done
```

> The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The original C++ demo includes input and output memory synchronization.

This document reports NX-5000-D016-M and NX-3000-D008-M on-board throughput/latency benchmarks (`bsnn_sample_internal`, C++ `libbsnnrt`, Python `pybsnn`) and 200-image held-out Float vs Quant ONNX classification metrics across all **8** RepGhost models compiled with **BSTNNX 8.3.1**.

## 1. Prerequisites & Usage

- **Board**: SesameX NX-5000-D016-M or NX-3000-D008-M, `libbsnnrt.so.0.13.0`, `kernel=bstnpu-v0.2.3`, `firmware=master-v8.0.0`
- **Compiler**: `bsnn_tools:8.3.1` (`8.3.1-de1720ad`)
- **Python runtime**: `cd ../runtime/python && python3 pybsnn_demo.py [--all]`
- **C++ runtime**: `cd ../runtime/cpp && ./run_demo.sh [--all]`
- **Demo image**: `../test_data/bus.jpg`

---

## 2. Aura C1200 On-Board Performance Benchmarks (`224×224`, BSTNNX 8.3.1)

Conditions: NX-5000-D016-M (`libbsnnrt.so.0.13.0`), default auto engine. C++ timings use `std::chrono::steady_clock` over 10 warmup + 50 timed iterations on `bus.jpg` (`810×1080 → 256×341 → 224×224`); Python `pybsnn` timings use 3 warmup + 10 timed iterations.

| Model | `bsnn_sample` Default FPS | `bsnn_sample` `-p 1` FPS (ms) | C++ NPU Mean / Med (ms) | C++ NPU FPS (Mean / Med) | PyBSNN Med (ms / FPS) | Prep / Post (ms) | C++ E2E Mean (ms / FPS) |
|---|---:|---:|---:|---:|---:|---:|---:|
| `repghost_0_5x` | 878.70 | 455.37 (2.20) | **1.247 / 1.246** | **802.18 / 802.89** | 1.298 / 770.69 | 2.80 / 0.02 | 4.06 / 246.2 |
| `repghost_0_58x` | 839.00 | 453.35 (2.21) | **1.318 / 1.316** | **758.88 / 759.88** | 1.366 / 732.27 | 2.98 / 0.02 | 4.31 / 231.8 |
| `repghost_0_8x` | 779.37 | 453.82 (2.20) | **1.396 / 1.395** | **716.27 / 716.59** | 1.448 / 690.41 | 2.83 / 0.02 | 4.24 / 235.8 |
| `repghost_1_0x` | 719.23 | 452.40 (2.21) | **1.501 / 1.500** | **666.05 / 666.89** | 1.552 / 644.14 | 2.79 / 0.02 | 4.31 / 232.1 |
| `repghost_1_11x` | 662.16 | 452.96 (2.21) | **1.641 / 1.642** | **609.54 / 609.01** | 1.679 / 595.75 | 2.76 / 0.02 | 4.42 / 226.4 |
| `repghost_1_3x` | 616.75 | 454.57 (2.20) | **1.773 / 1.743** | **564.00 / 573.89** | 1.800 / 555.41 | 2.77 / 0.02 | 4.56 / 219.2 |
| `repghost_1_5x` | 551.80 | 458.79 (2.18) | **1.923 / 1.921** | **520.15 / 520.70** | 1.991 / 502.26 | 2.74 / 0.02 | 4.68 / 213.6 |
| `repghost_2_0x` | 468.06 | 305.82 (3.27) | **2.257 / 2.256** | **443.14 / 443.26** | 2.307 / 433.48 | 2.74 / 0.02 | 5.02 / 199.3 |

---

## 2b. Kalos A1000 On-Board Performance Benchmarks (`224×224`, BSTNNX 8.3.1)

Conditions: NX-3000-D008-M (`libbsnnrt.so.0.13.0`), default auto engine. For all 8 models, C++ (`repghost-a1000`) and Python (`pybsnn_demo.py`) produce identical Top-5 outputs on `bus.jpg`.

| Model | Total Mem | `bsnn_sample` Default FPS | `bsnn_sample` `-p 1` FPS | C++ NPU Med (ms) | C++ NPU FPS (Med) | PyBSNN Med (ms / FPS) |
|---|---:|---:|---:|---:|---:|---:|
| `repghost_0_5x` | 3.90 MB | 693.60 | 398.52 | **2.132** | **469.04** | 2.266 / 441.24 |
| `repghost_0_58x` | 4.31 MB | 667.49 | 404.47 | **2.240** | **446.33** | 2.425 / 412.34 |
| `repghost_0_8x` | 5.56 MB | 667.94 | 413.67 | **2.337** | **427.99** | 2.464 / 405.86 |
| `repghost_1_0x` | 6.68 MB | 598.58 | 322.96 | **2.514** | **397.77** | 2.740 / 364.92 |
| `repghost_1_11x` | 7.48 MB | 558.71 | 285.11 | **2.676** | **373.69** | 3.044 / 328.54 |
| `repghost_1_3x` | 8.65 MB | 563.92 | 280.80 | **2.869** | **348.55** | 3.051 / 327.77 |
| `repghost_1_5x` | 10.33 MB | 490.51 | 284.00 | **3.108** | **321.75** | 3.389 / 295.11 |
| `repghost_2_0x` | 14.20 MB | 440.35 | 286.39 | **3.508** | **285.02** | 3.934 / 254.20 |

---

## 3. Float ONNX vs Quant ONNX Classification Metrics (200 Held-Out COCO Images, BSTNNX 8.3.1)

Protocol: **200** uniformly sampled images from COCO `val2017`, strictly disjoint from the **100** calibration images, preprocessed with ImageNet validation settings (`resize short side 256 bicubic → center crop 224×224`, RGB normalized by `mean=[123.675, 116.28, 103.53]`, `scale=[0.01708984375, 0.017578125, 0.017333984375]`). Float ONNX serves as reference for **Top-1 Agreement**, **Top-5 Hit Rate**, **Top-5 Set Overlap**, **Logit/Prob Cosine Similarity**, and **KL Divergence**, reported alongside official ImageNet-1k FP32 Top-1 / Top-5 accuracies.

| Model | Calibration | Stage 301 Cos | Top-1 Agree (%) | Top-5 Hit (%) | Top-5 Overlap (%) | Mean Logit Cos | Mean Prob Cos | Mean KL Div |
| --- | --- | :---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `repghost_0_5x` | `weight_perchannel_kl` (100) | 0.8794 | 55.5% | 85.0% | 60.4% | 0.8531 | 0.7748 | 0.4645 |
| `repghost_0_58x` | `weight_perchannel_kl` (100) | 0.9063 | 64.5% | 92.0% | 65.4% | 0.8916 | 0.8435 | 0.3330 |
| `repghost_0_8x` | `weight_perchannel` (100) | 0.9147 | 65.5% | 95.0% | 72.3% | 0.9089 | 0.8671 | 0.2917 |
| `repghost_1_0x` | `weight_perchannel_kl` (100) | 0.9572 | 76.5% | 98.5% | 78.4% | 0.9452 | 0.9296 | 0.1642 |
| `repghost_1_11x` | `weight_perchannel_kl` (100) | 0.9511 | 84.0% | **100.0%** | 82.2% | **0.9605** | 0.9506 | 0.1278 |
| `repghost_1_3x` | `weight_perchannel_kl` (100) | 0.9096 | 67.0% | 94.5% | 70.7% | 0.9019 | 0.8538 | 0.3325 |
| `repghost_1_5x` | `weight_perchannel_kl` (100) | 0.9664 | **85.0%** | 99.0% | 82.1% | 0.9594 | **0.9583** | **0.0975** |
| `repghost_2_0x` | `weight_perchannel_kl` (100) | **0.9764** | 83.0% | 99.5% | **84.0%** | 0.9576 | 0.9524 | 0.1432 |

Official ImageNet-1k accuracy on labeled data (separate reference)

| Model | Official FP32 Top-1 / Top-5 (%) |
| --- | :---: |
| `repghost_0_5x` | 66.95 / 86.93 |
| `repghost_0_58x` | 68.94 / 88.42 |
| `repghost_0_8x` | 72.24 / 90.49 |
| `repghost_1_0x` | 74.22 / 91.55 |
| `repghost_1_11x` | 75.07 / 92.19 |
| `repghost_1_3x` | 76.37 / 92.90 |
| `repghost_1_5x` | 77.45 / 93.50 |
| `repghost_2_0x` | 78.81 / 94.33 |

### Kalos A1000 Quant ONNX Metrics (200 Held-Out COCO Images, BSTNNX 8.3.1)

| Model | Stage 301 Cos | NX-3000-D008-M Top-1 Agree (%) | NX-3000-D008-M Top-5 Hit (%) | NX-3000-D008-M Mean Logit Cos |
| --- | :---: | ---: | ---: | ---: |
| `repghost_0_5x` | 0.8794 | 53.0% | 88.0% | 0.8522 |
| `repghost_0_58x` | 0.9063 | 58.0% | 89.0% | 0.8837 |
| `repghost_0_8x` | 0.9147 | 65.0% | 91.5% | 0.9015 |
| `repghost_1_0x` | 0.9572 | 79.0% | 99.5% | 0.9436 |
| `repghost_1_11x` | 0.9511 | 81.0% | 99.0% | 0.9565 |
| `repghost_1_3x` | 0.9096 | 71.5% | 93.5% | 0.8997 |
| `repghost_1_5x` | 0.9664 | 74.5% | **100.0%** | 0.9600 |
| `repghost_2_0x` | **0.9764** | **82.5%** | 98.0% | **0.9617** |

Official ImageNet-1k accuracy on labeled data (separate reference)

| Model | Official FP32 Top-1 / Top-5 (%) |
| --- | :---: |
| `repghost_0_5x` | 66.95 / 86.93 |
| `repghost_0_58x` | 68.94 / 88.42 |
| `repghost_0_8x` | 72.24 / 90.49 |
| `repghost_1_0x` | 74.22 / 91.55 |
| `repghost_1_11x` | 75.07 / 92.19 |
| `repghost_1_3x` | 76.37 / 92.90 |
| `repghost_1_5x` | 77.45 / 93.50 |
| `repghost_2_0x` | 78.81 / 94.33 |

---

## 4. Verification Summary

- **Cross-runtime parity**: On `bus.jpg`, C++ `repghost-c1200` and Python `pybsnn_demo.py` produce bit-identical Top-5 predictions and probabilities across all 8 variants (e.g., `repghost_1_0x` Top-1 `class_id=654`, `prob=0.5201`, `logit=9.625`).
