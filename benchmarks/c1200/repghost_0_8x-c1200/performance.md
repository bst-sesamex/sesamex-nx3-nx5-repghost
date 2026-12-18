# repghost · `repghost_0_8x-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `repghost_0_8x`

## Test environment

| Item | Value |
|---|---|
| Board | Aura · NX-5 (C1200) |
| System | BST OS `V2.1.1_20261210-224245_391612`, kernel `6.1.64-rt17` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.2.3`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **1.365 ms** (rounds: 1.371, 1.357, 1.365 ms, 50 inferences per round) |
| Equivalent rate | **732.60 FPS** |
| Probe latency | 1.375 ms |
| NPU memory | 5.6 MiB (weights 3.9 MiB, internal 1.5 MiB, I/O 0.2 MiB) |
| Stability | 3607 inferences in 5.00 s, 0 failures |
| Model UID | `0x39b51100` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 224 × 224 × 3 × 1 | UINT8 | WHD |
| out 0 | 1000 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/repghost_0_8x-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `repghost_0_8x.ModelGraph.bin` | 440 | `c5dae7720954934864aac0caa7e23d68d14ef4639aaa8dd18722383f3acd634e` |
| `repghost_0_8x.ModelGraph.bin.txt` | 7,652 | `ffce16e83e0456ad1dd1782de40f69880716c2cce56e4e82de575dc4e384f9f7` |
| `repghost_0_8x.meta` | 1,548 | `56b42a1bc69e0f4f89c8c18ad3189b673da6e2e2bf40ec353c47a8facd3c9b8f` |
| `repghost_0_8x.sdag.bin` | 38,400 | `26a640675a2326b93953c7e2fc71fc9a2972e8e04e2d59ac804d84f99503c8b8` |
| `weights.bin` | 4,124,480 | `a8198afe3ff6554310965ef4347424e1f8bcd2a8a79c7d5d8747a38b431212bd` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/repghost_0_8x-c1200
```
