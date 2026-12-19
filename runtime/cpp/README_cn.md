[English](./README.md) | 简体中文

# RepGhost C++ 交叉编译与板端部署（C1200 & A1000）

主机编译请使用目标平台配套的 SDK 容器。以下各平台示例独立执行。在新终端中从仓库根目录开始，按目标平台加载一个 SDK 环境。

## SDK 交叉编译

```bash
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

编译生成的 AArch64 二进制会自动拷贝至 `../prebuild/repghost-c1200` 与 `../prebuild/repghost-a1000`（链接内置 `usr/lib64/libbsnnrt.so.0` 与 OpenCV 4.5.4）。

> 若升级板端 BSNN 运行时，请同步更新 `usr/include/bsnn.h` 与 `usr/lib64/libbsnnrt.so*` 并重新执行 `./build.sh`。

## 板端运行（Aura C1200 / Kalos A1000）

在板端进入 `runtime/cpp`：

```bash
# 运行默认变体（repghost_1_0x，自动识别 NX-5000-D016-M / NX-3000-D008-M）
./run_demo.sh

# 显式指定平台
./run_demo.sh a1000
./run_demo.sh a1000 repghost_2_0x

# 运行全部 8 个变体
./run_demo.sh --all
```

也可直接调用预编译二进制：

```bash
# NX-5000-D016-M
../prebuild/repghost-c1200 \
  -i ../../test_data/bus.jpg \
  -m ../../model/c1200/repghost_1_11x-c1200 \
  -o ./output/bus_repghost_1_11x_c1200.jpg \
  -w 10 -n 50

# NX-3000-D008-M
../prebuild/repghost-a1000 \
  -i ../../test_data/bus.jpg \
  -m ../../model/a1000/repghost_1_11x-a1000 \
  -o ./output/bus_repghost_1_11x_a1000.jpg \
  -w 10 -n 50
```

## 命令行参数

| 参数 | 说明 |
|---|---|
| `-i <image>` | 输入图像路径（默认 `./bus.jpg`） |
| `-m <model_dir>` | 模型包目录或 `.meta` 文件路径（默认 `./model`） |
| `-o <output>` | 可选可视化输出图像路径（`none` 表示不保存） |
| `-k <K>` | 输出 Top-K 分类数（默认 `5`） |
| `-w, --warmup <W>` | 预热次数（默认 `10`） |
| `-n, --num-runs <N>` | 计时推理次数（默认 `50`） |
| `-q, --quiet` | 静默测速模式（仅输出 `BENCH_SUMMARY`） |
| `-v, --verbose` | 打印逐帧耗时明细 |
