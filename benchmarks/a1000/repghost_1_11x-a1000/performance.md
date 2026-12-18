# repghost · `repghost_1_11x-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `repghost_1_11x`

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
| Latency (median) | **2.483 ms** (rounds: 2.485, 2.483, 2.480 ms, 50 inferences per round) |
| Equivalent rate | **402.76 FPS** |
| Probe latency | 2.495 ms |
| NPU memory | 7.4 MiB (weights 5.5 MiB, internal 1.8 MiB, I/O 0.2 MiB) |
| Stability | 1976 inferences in 5.00 s, 0 failures |
| Model UID | `0xcb4f57eb` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 224 × 224 × 3 × 1 | UINT8 | WHD |
| out 0 | 1000 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/repghost_1_11x-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `repghost_1_11x.ModelGraph.bin` | 440 | `c5dae7720954934864aac0caa7e23d68d14ef4639aaa8dd18722383f3acd634e` |
| `repghost_1_11x.ModelGraph.bin.txt` | 7,652 | `ffce16e83e0456ad1dd1782de40f69880716c2cce56e4e82de575dc4e384f9f7` |
| `repghost_1_11x.meta` | 1,552 | `ad955f27fc8330f147def43032b849bd24ff0e7d4b7b3404d02ea2825968545d` |
| `repghost_1_11x.sdag.bin` | 38,400 | `26fb720709199dfab1b0cad98a8d61a240707dc73031a3b55b46150a573c74aa` |
| `weights.bin` | 5,772,928 | `0cebd9247c9198d6d76ca5dd1d58c54795e00ba97e33477a8187f69815087f49` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/repghost_1_11x-a1000
```
