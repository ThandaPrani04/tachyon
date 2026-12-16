# Tachyon

[![CI](https://github.com/ThandaPrani04/tachyon/actions/workflows/ci.yml/badge.svg)](https://github.com/ThandaPrani04/tachyon/actions/workflows/ci.yml)

A C++20 lock-free async runtime for low-latency work, in the spirit of
Tokio (Rust) and Seastar (C++), built from scratch step by step.

**Planned pieces:** lock-free SPSC and MPSC queues, a work-stealing scheduler
with CPU pinning, a memory pool, C++20 coroutines (`co_await`) and io_uring
for file and network I/O. Every "faster" version comes with a benchmark.

> Work in progress. Targets Linux (io_uring, CPU pinning).

## Build and test

Needs Linux, a C++20 compiler (GCC 13+ or Clang 18+), CMake 3.25+ and Ninja.

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

## License

MIT, see [LICENSE](LICENSE).
