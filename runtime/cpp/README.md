English | [简体中文](./README_cn.md)

# RepGhost C++ Cross-Compilation & Deployment (C1200 & A1000)

Use the SDK container supplied for the target platform. Run platform examples separately, starting in a fresh shell at the repository root and loading only the target SDK environment.

## SDK Cross-Compilation

```bash
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

Compiled AArch64 binaries are automatically copied to `../prebuild/repghost-c1200` and `../prebuild/repghost-a1000` (linked against bundled `usr/lib64/libbsnnrt.so.0` and OpenCV 4.5.4).

> Always recompile when upgrading the board BSNN runtime so `usr/include/bsnn.h` matches the on-board `libbsnnrt.so`.

## On-Board Execution (Aura C1200 / Kalos A1000)

Enter `runtime/cpp`:

```bash
# Run default variant (repghost_1_0x, auto-detects NX-5000-D016-M / NX-3000-D008-M)
./run_demo.sh

# Explicitly specify platform
./run_demo.sh a1000
./run_demo.sh a1000 repghost_2_0x

# Run all 8 variants
./run_demo.sh --all
```

Or invoke the binary directly:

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

## CLI Options

| Flag | Description |
|---|---|
| `-i <image>` | Input image path (default: `./bus.jpg`) |
| `-m <model_dir>` | Model package directory or `.meta` file path (default: `./model`) |
| `-o <output>` | Optional annotated output image path (`none` to disable) |
| `-k <K>` | Number of Top-K predictions to display (default: `5`) |
| `-w, --warmup <W>` | Warmup iterations before timing (default: `10`) |
| `-n, --num-runs <N>` | Timed iterations (default: `50`) |
| `-q, --quiet` | Quiet benchmark mode (print `BENCH_SUMMARY` only) |
| `-v, --verbose` | Print per-iteration latency breakdown |
