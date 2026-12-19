[English](./README.md) | 简体中文

# RepGhost 模型说明

适用平台为 **NX-3000-D008-M** 和 **NX-5000-D016-M**。

本目录提供 **RepGhostNet** 全部 **8** 个 ImageNet-1k 图像分类宽度变体（`0.5x`、`0.58x`、`0.8x`、`1.0x`、`1.11x`、`1.3x`、`1.5x`、`2.0x`，`224×224`）的完整部署流水线，包括转换配置与 ONNX 资产、预编译模型包、Python（`pybsnn`）与 C++（`libbsnnrt`）运行时及板端实测性能/精度报告。

## 算法概述

- **任务**：图像分类（ImageNet-1k，1000 类）
- **论文**：*RepGhost: A Hardware-Efficient Ghost Module via Re-parameterization*（https://arxiv.org/abs/2211.06088）
- **官方实现**：ChengpengChen/RepGhost（MIT）— https://github.com/ChengpengChen/RepGhost
- **量化核心优化**：先完成结构重参数化（`repghost_model_convert()`），再施加数学严格等价的**偏置感知跨层权重均衡（Bias-Aware CLE）**（相对 PyTorch FP32 误差 `<= 1.57e-5`，无需重训），将所有非首层深度可分离卷积权重约束在 NX-5000-D016-M INT8 硬件权重上限（`3.96875`）以内。全部 **8 / 8** 个模型均以单图编译通过（`31` DAGs）。

训练侧代码不随本仓库发布（见 [`conversion/README_cn.md`](./conversion/README_cn.md)）。

下表的量化 Top-5 命中率比较 200 张 COCO 图像上的量化预测与浮点预测。官方 ImageNet-1k 分类精度另表列出。

## NPU 推理基准

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。

| 模型 | 包数 | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `repghost_0_58x` | 1 | 2.031 / 492.44 ([1](benchmarks/a1000/repghost_0_58x-a1000/performance.md)) | 1.269 / 787.98 ([1](benchmarks/c1200/repghost_0_58x-c1200/performance.md)) |
| `repghost_0_5x` | 1 | 1.941 / 515.30 ([1](benchmarks/a1000/repghost_0_5x-a1000/performance.md)) | 1.206 / 829.23 ([1](benchmarks/c1200/repghost_0_5x-c1200/performance.md)) |
| `repghost_0_8x` | 1 | 2.131 / 469.19 ([1](benchmarks/a1000/repghost_0_8x-a1000/performance.md)) | 1.365 / 732.60 ([1](benchmarks/c1200/repghost_0_8x-c1200/performance.md)) |
| `repghost_1_0x` | 1 | 2.293 / 436.12 ([1](benchmarks/a1000/repghost_1_0x-a1000/performance.md)) | 1.475 / 677.91 ([1](benchmarks/c1200/repghost_1_0x-c1200/performance.md)) |
| `repghost_1_11x` | 1 | 2.483 / 402.76 ([1](benchmarks/a1000/repghost_1_11x-a1000/performance.md)) | 1.587 / 630.10 ([1](benchmarks/c1200/repghost_1_11x-c1200/performance.md)) |
| `repghost_1_3x` | 1 | 2.584 / 386.93 ([1](benchmarks/a1000/repghost_1_3x-a1000/performance.md)) | 1.705 / 586.63 ([1](benchmarks/c1200/repghost_1_3x-c1200/performance.md)) |
| `repghost_1_5x` | 1 | 2.865 / 349.09 ([1](benchmarks/a1000/repghost_1_5x-a1000/performance.md)) | 1.896 / 527.54 ([1](benchmarks/c1200/repghost_1_5x-c1200/performance.md)) |
| `repghost_2_0x` | 1 | 3.246 / 308.08 ([1](benchmarks/a1000/repghost_2_0x-a1000/performance.md)) | 2.216 / 451.27 ([1](benchmarks/c1200/repghost_2_0x-c1200/performance.md)) |

数字链接为逐包报告。详见 [测试环境和复测命令](./evaluator/README_cn.md)。

以下运行示例和历史测量仅作单独参考。精度数据沿用此前的评测结果，本轮仅测试性能。原 C++ 示例计入输入与输出内存同步。

## 支持的模型（Aura C1200，`224×224`）

| 模型 | 输入尺寸 | PyBSNN FPS（中位数） | 量化 Top-5 命中率（200 图） |
| --- | --- | ---: | ---: |
| `repghost_0_5x` | 224×224 | 1031.48 | 85.5% |
| `repghost_0_58x` | 224×224 | 983.41 | 92.0% |
| `repghost_0_8x` | 224×224 | 907.56 | 88.0% |
| `repghost_1_0x`（默认） | 224×224 | 796.62 | 97.5% |
| `repghost_1_11x` | 224×224 | 730.78 | **99.5%** |
| `repghost_1_3x` | 224×224 | 716.67 | 90.0% |
| `repghost_1_5x` | 224×224 | 628.39 | 99.0% |
| `repghost_2_0x` | 224×224 | 531.27 | 99.0% |

官方 ImageNet-1k 带标签分类精度（独立参考）

| 模型 | 官方 FP32 Top-1 / Top-5 (%) |
| --- | :---: |
| `repghost_0_5x` | 66.95 / 86.93 |
| `repghost_0_58x` | 68.94 / 88.42 |
| `repghost_0_8x` | 72.24 / 90.49 |
| `repghost_1_0x`（默认） | 74.22 / 91.55 |
| `repghost_1_11x` | 75.07 / 92.19 |
| `repghost_1_3x` | 76.37 / 92.90 |
| `repghost_1_5x` | 77.45 / 93.50 |
| `repghost_2_0x` | 78.81 / 94.33 |

NX-5000-D016-M 耗时为预热 10 帧后连续 50 帧 C++ `libbsnnrt`（`sync+run+wait+sync`）板端单调时钟中位数；FPS = 1000 / 耗时，不含 CPU 前后处理。

## 支持的模型（Kalos A1000，`224×224`）

| 模型 | 输入尺寸 | PyBSNN FPS（中位数） | 量化 Top-5 命中率（200 图） |
| --- | --- | ---: | ---: |
| `repghost_0_5x` | 224×224 | 441.24 | 88.0% |
| `repghost_0_58x` | 224×224 | 412.34 | 89.0% |
| `repghost_0_8x` | 224×224 | 405.86 | 91.5% |
| `repghost_1_0x`（默认） | 224×224 | 364.92 | **99.5%** |
| `repghost_1_11x` | 224×224 | 328.54 | 99.0% |
| `repghost_1_3x` | 224×224 | 327.77 | 93.5% |
| `repghost_1_5x` | 224×224 | 295.11 | **100.0%** |
| `repghost_2_0x` | 224×224 | 254.20 | 98.0% |

官方 ImageNet-1k 带标签分类精度（独立参考）

| 模型 | 官方 FP32 Top-1 / Top-5 (%) |
| --- | :---: |
| `repghost_0_5x` | 66.95 / 86.93 |
| `repghost_0_58x` | 68.94 / 88.42 |
| `repghost_0_8x` | 72.24 / 90.49 |
| `repghost_1_0x`（默认） | 74.22 / 91.55 |
| `repghost_1_11x` | 75.07 / 92.19 |
| `repghost_1_3x` | 76.37 / 92.90 |
| `repghost_1_5x` | 77.45 / 93.50 |
| `repghost_2_0x` | 78.81 / 94.33 |

## 目录结构

```text
.
├── conversion/                   # 8 份 NX-5000-D016-M + 8 份 NX-3000-D008-M 转换 YAML 与重参数化 + CLE ONNX 资产
├── evaluator/                    # NX-5000-D016-M 与 NX-3000-D008-M 板端测速及 200 图浮点 vs 量化精度评测
├── model/                        # 8 套 NX-5000-D016-M + 8 套 NX-3000-D008-M 预编译 5 件套模型包（c1200/、a1000/）
├── runtime/python/               # PyBSNN Python 推理（自动识别 NX-5000-D016-M / NX-3000-D008-M）
├── runtime/cpp/                  # C++ 推理源码、build.sh [c1200|a1000]、run_demo.sh 与内置 usr/ SDK
├── runtime/prebuild/             # 交叉编译完成的 AArch64 二进制（repghost-c1200、repghost-a1000）
└── test_data/                    # 测试图（bus.jpg、000000000139.jpg）与板端输出图
```

## 快速开始

将完整仓库复制到目标板并保留目录结构和执行权限。NX-3000-D008-M 使用 `a1000`，NX-5000-D016-M 使用 `c1200`。板端需安装 libbsnnrt 0.13.0。Python 示例还需要与系统镜像匹配的 PyBSNN、NumPy 和 OpenCV。以下命令在板端仓库根目录分别执行，任选所需示例。

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_demo.py --all)
```

### C++

使用随附的预编译程序即可跳过编译。启动脚本根据板卡选择模型。

```bash
(cd runtime/cpp && bash run_demo.sh)
(cd runtime/cpp && bash run_demo.sh --all)
```

### 可选的主机交叉编译

在目标板配套的 SDK 容器内，从仓库根目录选择对应平台的一条命令。

```bash
# NX-5000-D016-M
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
# NX-3000-D008-M
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

将生成的 `runtime/prebuild/` 中对应平台的程序随仓库部署到板端，保留 `model/`、`test_data/` 和运行时依赖，再执行上面的 C++ 示例。

## 板端输出结果

![cls](./test_data/bus_cls.jpg)

## 评测说明

完整的 `bsnn_sample_internal`、C++ `libbsnnrt`、Python `pybsnn` 板端实测数据以及 200 图浮点 vs 量化分类指标详见 [`evaluator/README_cn.md`](./evaluator/README_cn.md)。
