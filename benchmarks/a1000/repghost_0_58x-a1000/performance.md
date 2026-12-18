# repghost · `repghost_0_58x-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `repghost_0_58x`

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
| Latency (median) | **2.031 ms** (rounds: 2.034, 2.031, 2.026 ms, 50 inferences per round) |
| Equivalent rate | **492.44 FPS** |
| Probe latency | 2.043 ms |
| NPU memory | 4.3 MiB (weights 3.1 MiB, internal 1.1 MiB, I/O 0.2 MiB) |
| Stability | 2408 inferences in 5.00 s, 0 failures |
| Model UID | `0xd81a960f` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 224 × 224 × 3 × 1 | UINT8 | WHD |
| out 0 | 1000 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/repghost_0_58x-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `repghost_0_58x.ModelGraph.bin` | 440 | `c5dae7720954934864aac0caa7e23d68d14ef4639aaa8dd18722383f3acd634e` |
| `repghost_0_58x.ModelGraph.bin.txt` | 7,652 | `ffce16e83e0456ad1dd1782de40f69880716c2cce56e4e82de575dc4e384f9f7` |
| `repghost_0_58x.meta` | 1,552 | `a22a7d0b0fc493da1745b0c3b53c13130c57b6e14d50dce89597342aac779b27` |
| `repghost_0_58x.sdag.bin` | 38,400 | `77db80cbaaa643f6c7d83347ba914e08a9f7d00558545cc556a6f5547e857092` |
| `weights.bin` | 3,206,848 | `adb45335cd5b6776f8149991d099da9de1c4a69abac679f13de230fed88b3fdb` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/repghost_0_58x-a1000
```
