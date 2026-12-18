# repghost · `repghost_0_58x-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `repghost_0_58x`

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
| Latency (median) | **1.269 ms** (rounds: 1.269, 1.264, 1.274 ms, 50 inferences per round) |
| Equivalent rate | **787.98 FPS** |
| Probe latency | 1.323 ms |
| NPU memory | 4.6 MiB (weights 3.1 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 3857 inferences in 5.00 s, 0 failures |
| Model UID | `0x76c9d00d` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 224 × 224 × 3 × 1 | UINT8 | WHD |
| out 0 | 1000 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/repghost_0_58x-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `repghost_0_58x.ModelGraph.bin` | 440 | `c5dae7720954934864aac0caa7e23d68d14ef4639aaa8dd18722383f3acd634e` |
| `repghost_0_58x.ModelGraph.bin.txt` | 7,652 | `ffce16e83e0456ad1dd1782de40f69880716c2cce56e4e82de575dc4e384f9f7` |
| `repghost_0_58x.meta` | 1,550 | `1fc3a9ae8874cd42d8255f68c0cb78e195ee660b4c0c117d8e2d23c7212e6f8b` |
| `repghost_0_58x.sdag.bin` | 38,400 | `20ecf5be490850e87c39e70bbfa109b31bf9cda34d65d273526349dd89cc1818` |
| `weights.bin` | 3,209,728 | `235c8a6896df3c86229f66804e3b3edcd32939d77db98821c9c6af94bc214be9` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/repghost_0_58x-c1200
```
