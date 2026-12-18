# repghost · `repghost_2_0x-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `repghost_2_0x`

## Test environment

| Item | Value |
|---|---|
| Board | Kalos · NX-3 (A1000) |
| System | BST OS `2.1.0_20261117-001338_371859`, kernel `5.10.59+2.0.0-rt52` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.1.5`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **3.246 ms** (rounds: 3.252, 3.246, 3.240 ms, 50 inferences per round) |
| Equivalent rate | **308.08 FPS** |
| Probe latency | 3.252 ms |
| NPU memory | 14.2 MiB (weights 11.2 MiB, internal 2.8 MiB, I/O 0.2 MiB) |
| Stability | 1518 inferences in 5.00 s, 0 failures |
| Model UID | `0xc97598c5` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 224 × 224 × 3 × 1 | UINT8 | WHD |
| out 0 | 1000 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/repghost_2_0x-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `repghost_2_0x.ModelGraph.bin` | 440 | `c5dae7720954934864aac0caa7e23d68d14ef4639aaa8dd18722383f3acd634e` |
| `repghost_2_0x.ModelGraph.bin.txt` | 7,652 | `ffce16e83e0456ad1dd1782de40f69880716c2cce56e4e82de575dc4e384f9f7` |
| `repghost_2_0x.meta` | 1,552 | `8d2c84e32d76ef657da749a6da7c040b9f29488ac9f9d81ff4ab831291b69b3f` |
| `repghost_2_0x.sdag.bin` | 38,656 | `de1960e30a257eeb86524fd15707bc09ddb9954a60cb9344bba4d2b6ef1c21c5` |
| `weights.bin` | 11,796,224 | `a77af671cf473290db9d72bce86e6e4b75fff7152b2a9371e2671e24fca45ac4` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/repghost_2_0x-a1000
```
