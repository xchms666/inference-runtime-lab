# inference-runtime-lab

A clean, test-driven C++17 inference SDK & runtime engineering lab targeting Linux / ONNX Runtime / TensorRT / CUDA.

## Roadmap
- `v0.1` (Weeks 1–2): Linux C++17 build + `Tensor` core library (shape/stride, alignment, RAII, normal & error-path tests, ASan/UBSan, CI)
- `v0.2` (Weeks 3–6): Single-backend C++ SDK on ONNX Runtime + PyTorch numerical parity + thread safety & fault tests
- `v0.3` (Weeks 7–9): Multi-backend `Backend` abstraction + TensorRT backend (RTX 5060) + Nsight profiling + custom CUDA kernel benchmark report
- `v0.4` (Weeks 10–12): Multi-threaded concurrency benchmark (P50/P99/QPS/VRAM) + single-path runtime source study

## Quick Start (Linux / WSL2 Ubuntu 24.04)

```bash
cmake -S . -B build -G Ninja -DIRL_ENABLE_SANITIZERS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```
