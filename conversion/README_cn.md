[English](./README.md) | 简体中文

# RepGhost 模型转换

本目录记录 RepGhostNet 全部 8 个宽度变体在 SesameX NX-5000-D016-M 上的转换配置与 ONNX 资产。转换流程分三步：导出重参数化 + CLE 的 ONNX → 准备 `224×224` 中心裁剪校准图 → 使用 `bstnnx_run`（`bsnn_tools:8.3.1`）量化编译。训练侧代码不随本仓库发布。

## 已发布模型

| 模型 | 输入格式 | 量化策略 | NX-5000-D016-M DAG 数 | 运行格式 |
|---|---|---|:---:|---|
| `repghost_0_5x` | `1×3×224×224` BGR888P（`WHD`，`pitch_w=256`，片上 Prep 转 RGB） | `weight_perchannel_kl` | 31 | `.bin` 模型包 |
| `repghost_0_58x` | `1×3×224×224` BGR888P（`WHD`，`pitch_w=256`，片上 Prep 转 RGB） | `weight_perchannel_kl` | 31 | `.bin` 模型包 |
| `repghost_0_8x` | `1×3×224×224` BGR888P（`WHD`，`pitch_w=256`，片上 Prep 转 RGB） | `weight_perchannel` | 31 | `.bin` 模型包 |
| `repghost_1_0x` | `1×3×224×224` BGR888P（`WHD`，`pitch_w=256`，片上 Prep 转 RGB） | `weight_perchannel_kl` | 31 | `.bin` 模型包 |
| `repghost_1_11x` | `1×3×224×224` BGR888P（`WHD`，`pitch_w=256`，片上 Prep 转 RGB） | `weight_perchannel_kl` | 31 | `.bin` 模型包 |
| `repghost_1_3x` | `1×3×224×224` BGR888P（`WHD`，`pitch_w=256`，片上 Prep 转 RGB） | `weight_perchannel_kl` | 31 | `.bin` 模型包 |
| `repghost_1_5x` | `1×3×224×224` BGR888P（`WHD`，`pitch_w=256`，片上 Prep 转 RGB） | `weight_perchannel_kl` | 31 | `.bin` 模型包 |
| `repghost_2_0x` | `1×3×224×224` BGR888P（`WHD`，`pitch_w=256`，片上 Prep 转 RGB） | `weight_perchannel_kl` | 31 | `.bin` 模型包 |

## 三步转换说明

1. **第 1 步：重参数化与偏置感知 CLE 导出 ONNX（`assets/<variant>/<variant>.onnx`）**
   - 上游实现：ChengpengChen/RepGhost（MIT）— https://github.com/ChengpengChen/RepGhost（使用 `state_dict_ema` 权重）。
   - 导出前调用 `repghost_model_convert()` 将并行 `fusion_bn` 恒等分支融合进 3×3 深度卷积 `cheap_operation`。
   - 融合后的深度卷积权重幅值最高可达 `70.27`，会触发 NX-5000-D016-M INT8 硬件权重上限（`3.96875`）截断；导出时在相邻 `Conv -> [ReLU] -> DWConv/PWConv` 间执行迭代**偏置感知跨层权重均衡（Bias-Aware CLE）**（FP32 数学严格等价，`max_diff <= 1.57e-5`，无需重训）。
   - 全部 8 份静态 `[1, 3, 224, 224]` ONNX 模型均已归档至 `assets/`。
2. **第 2 步：准备校准数据**
   - 从代表性图像集中按 ImageNet 验证空间预处理（短边双三次缩放至 `256 = floor(224 / 0.875)` 再中心裁剪至 `224×224`）生成 100 张校准图放入 `./calibration_images/coco_val_224`。
   - NX-5000-D016-M 硬件 `Prep` 引擎要求 `scale` 为 $2^{-12} = 1/4096$ 的精确整数倍：
     - `source_image_format: BGR`，`target_image_format: RGB`
     - `mean: [123.675, 116.28, 103.53]`
     - `scale: [0.01708984375, 0.017578125, 0.017333984375]`（即 `[70, 72, 71] / 4096`）
3. **第 3 步：`bstnnx_run` 量化编译（`bsnn_tools:8.3.1`）**

```bash
cd conversion
bstnnx_run --config configs/c1200/repghost_1_0x_c1200.yaml --result_dir ./output/repghost_1_0x_c1200 --extra save_output_level=1   # NX-5000-D016-M
bstnnx_run --config configs/a1000/repghost_1_0x_a1000.yaml --result_dir ./output/repghost_1_0x_a1000 --extra save_output_level=1   # NX-3000-D008-M
```

## 各变体配置（8 份 C1200 + 8 份 A1000 YAML）

- `repghost_0_5x`：[`configs/c1200/repghost_0_5x_c1200.yaml`](./configs/c1200/repghost_0_5x_c1200.yaml) / [`configs/a1000/repghost_0_5x_a1000.yaml`](./configs/a1000/repghost_0_5x_a1000.yaml)
- `repghost_0_58x`：[`configs/c1200/repghost_0_58x_c1200.yaml`](./configs/c1200/repghost_0_58x_c1200.yaml) / [`configs/a1000/repghost_0_58x_a1000.yaml`](./configs/a1000/repghost_0_58x_a1000.yaml)
- `repghost_0_8x`：[`configs/c1200/repghost_0_8x_c1200.yaml`](./configs/c1200/repghost_0_8x_c1200.yaml) / [`configs/a1000/repghost_0_8x_a1000.yaml`](./configs/a1000/repghost_0_8x_a1000.yaml)
- `repghost_1_0x`：[`configs/c1200/repghost_1_0x_c1200.yaml`](./configs/c1200/repghost_1_0x_c1200.yaml) / [`configs/a1000/repghost_1_0x_a1000.yaml`](./configs/a1000/repghost_1_0x_a1000.yaml)
- `repghost_1_11x`：[`configs/c1200/repghost_1_11x_c1200.yaml`](./configs/c1200/repghost_1_11x_c1200.yaml) / [`configs/a1000/repghost_1_11x_a1000.yaml`](./configs/a1000/repghost_1_11x_a1000.yaml)
- `repghost_1_3x`：[`configs/c1200/repghost_1_3x_c1200.yaml`](./configs/c1200/repghost_1_3x_c1200.yaml) / [`configs/a1000/repghost_1_3x_a1000.yaml`](./configs/a1000/repghost_1_3x_a1000.yaml)
- `repghost_1_5x`：[`configs/c1200/repghost_1_5x_c1200.yaml`](./configs/c1200/repghost_1_5x_c1200.yaml) / [`configs/a1000/repghost_1_5x_a1000.yaml`](./configs/a1000/repghost_1_5x_a1000.yaml)
- `repghost_2_0x`：[`configs/c1200/repghost_2_0x_c1200.yaml`](./configs/c1200/repghost_2_0x_c1200.yaml) / [`configs/a1000/repghost_2_0x_a1000.yaml`](./configs/a1000/repghost_2_0x_a1000.yaml)

## 输入输出协议

- **输入**：`rf_000_DMA_IN_000_ts`（`input`），`UINT8`，`WHD`，`size=[224, 224, 3, 1]`，`pitch=[256, 224, 3, 1]`。板端直接送入平面 **BGR** `uint8` 数据（由 NX-5000-D016-M 片上 Prep 完成 BGR→RGB 与均值/缩放归一化）。
- **输出**：`ddr_rf_output_ts`（`output`），`INT8`，`DWH`，`size=[1000, 1, 1, 1]`，`pitch=[1008, 1, 1, 1]`（ImageNet 1000 类 logits）。按 `dequant_scale` 反量化后做 Softmax 即得类别概率，详见 `runtime/python/pybsnn_demo.py` 与 `runtime/cpp/src/image_process.cpp`。
