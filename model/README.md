English | [简体中文](./README_cn.md)

# RepGhost Model Files

See [current performance](../README.md) and [the per-package protocol](../evaluator/README.md). The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The original C++ demo includes input and output memory synchronization.

All **8** compiled NX-5000-D016-M model packages are committed under `model/c1200/<variant>-c1200/` and all **8** compiled NX-3000-D008-M model packages under `model/a1000/<variant>-a1000/`.

## Default Model

- `repghost_1_0x` (`c1200`)

## Supported Models & Per-Model Throughput (`bsnn_sample_internal`)

Each `<variant>-c1200/` directory contains the 5-file BSNNRT package: `weights.bin`, `<variant>.meta`, `<variant>.ModelGraph.bin`, `<variant>.ModelGraph.bin.txt`, and `<variant>.sdag.bin`.

| Model Directory | DAGs | Weight / Imm / Total Alloc | `bsnn_sample` Default FPS (ms) | `bsnn_sample` `-p 1` FPS (ms) | C++ NPU FPS (Med) |
|---|:---:|:---:|---:|---:|---:|
| `repghost_0_5x-c1200` | 31 | 2.74 / 0.75 / 3.68 MB | 1241.96 (0.805) | 855.33 (1.169) | **1094.69** (0.913 ms) |
| `repghost_0_58x-c1200` | 31 | 3.06 / 0.82 / 4.08 MB | 1155.37 (0.866) | 859.40 (1.164) | **1018.33** (0.982 ms) |
| `repghost_0_8x-c1200` | 31 | 3.93 / 0.96 / 5.09 MB | 1066.42 (0.938) | 851.95 (1.174) | **961.54** (1.040 ms) |
| `repghost_1_0x-c1200` | 31 | 4.88 / 1.14 / 6.21 MB | 961.72 (1.040) | 636.66 (1.571) | **869.19** (1.151 ms) |
| `repghost_1_11x-c1200` | 31 | 5.51 / 1.32 / 7.02 MB | 866.97 (1.153) | 459.55 (2.176) | **793.34** (1.260 ms) |
| `repghost_1_3x-c1200` | 31 | 6.53 / 1.39 / 8.11 MB | 804.47 (1.243) | 456.45 (2.191) | **742.39** (1.347 ms) |
| `repghost_1_5x-c1200` | 31 | 7.79 / 1.65 / 9.64 MB | 702.09 (1.424) | 452.08 (2.212) | **653.17** (1.531 ms) |
| `repghost_2_0x-c1200` | 31 | 11.25 / 2.09 / 13.54 MB | 579.49 (1.726) | 452.96 (2.208) | **542.59** (1.843 ms) |

### Kalos A1000 (`model/a1000/<variant>-a1000/`)

| Model Directory | Total Alloc | `bsnn_sample` Default FPS | `bsnn_sample` `-p 1` FPS | C++ NPU FPS (Med) | PyBSNN FPS (Med) |
|---|---:|---:|---:|---:|---:|
| `repghost_0_5x-a1000` | 3.90 MB | 693.60 | 398.52 | **469.04** (2.132 ms) | 441.24 (2.266 ms) |
| `repghost_0_58x-a1000` | 4.31 MB | 667.49 | 404.47 | **446.33** (2.240 ms) | 412.34 (2.425 ms) |
| `repghost_0_8x-a1000` | 5.56 MB | 667.94 | 413.67 | **427.99** (2.337 ms) | 405.86 (2.464 ms) |
| `repghost_1_0x-a1000` | 6.68 MB | 598.58 | 322.96 | **397.77** (2.514 ms) | 364.92 (2.740 ms) |
| `repghost_1_11x-a1000` | 7.48 MB | 558.71 | 285.11 | **373.69** (2.676 ms) | 328.54 (3.044 ms) |
| `repghost_1_3x-a1000` | 8.65 MB | 563.92 | 280.80 | **348.55** (2.869 ms) | 327.77 (3.051 ms) |
| `repghost_1_5x-a1000` | 10.33 MB | 490.51 | 284.00 | **321.75** (3.108 ms) | 295.11 (3.389 ms) |
| `repghost_2_0x-a1000` | 14.20 MB | 440.35 | 286.39 | **285.02** (3.508 ms) | 254.20 (3.934 ms) |

Layout:

```text
model/
└── c1200/
    └── <variant>-c1200/
        ├── weights.bin
        ├── <variant>.meta
        ├── <variant>.ModelGraph.bin
        ├── <variant>.ModelGraph.bin.txt
        └── <variant>.sdag.bin
```

## Licensing

Model packages are produced by the BST quantization pipeline (`bsnn_tools:8.3.1`) and distributed under this repository's license; training-side code is not part of this repository (see `../conversion/`).
