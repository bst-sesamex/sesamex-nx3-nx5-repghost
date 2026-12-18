# repghost · `repghost_1_11x-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `repghost_1_11x`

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
| Latency (median) | **1.587 ms** (rounds: 1.587, 1.584, 1.599 ms, 50 inferences per round) |
| Equivalent rate | **630.10 FPS** |
| Probe latency | 1.667 ms |
| NPU memory | 7.7 MiB (weights 5.5 MiB, internal 2.0 MiB, I/O 0.2 MiB) |
| Stability | 3093 inferences in 5.00 s, 0 failures |
| Model UID | `0x48828347` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 224 × 224 × 3 × 1 | UINT8 | WHD |
| out 0 | 1000 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/repghost_1_11x-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `repghost_1_11x.ModelGraph.bin` | 440 | `c5dae7720954934864aac0caa7e23d68d14ef4639aaa8dd18722383f3acd634e` |
| `repghost_1_11x.ModelGraph.bin.txt` | 7,652 | `ffce16e83e0456ad1dd1782de40f69880716c2cce56e4e82de575dc4e384f9f7` |
| `repghost_1_11x.meta` | 1,550 | `52872909006c6a8ee4e9fb2fdb3f0fe97c521c95878f64e4fa96ac05c9609909` |
| `repghost_1_11x.sdag.bin` | 38,400 | `f66b867a403fa63dc296dd107933d02df3253a8c7ba044ba197851f4dd911b01` |
| `weights.bin` | 5,775,808 | `1bf39f814f66ac1e5388861674baa6b74220d1d74426be11f246a346833c049e` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/repghost_1_11x-c1200
```
