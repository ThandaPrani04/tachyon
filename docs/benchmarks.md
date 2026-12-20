# Benchmarks

How Tachyon's numbers are measured, so anyone can check them.

## Two kinds of numbers

- **Throughput:** how many items per second move through a queue or pool.
  Measured with [Google Benchmark](https://github.com/google/benchmark)
  (`bench/*/bench_*.cpp`). Higher is better.
- **Latency:** how long *one* item takes, reported as percentiles.
  `p99 = 120 ns` means 99 out of 100 items took 120 ns or less. p99.9 matters
  most for trading, because the rare slow message is the one that costs money.
  Measured by plain programs (`bench/latency/latency_*.cpp`) that time a
  ping-pong round trip with the CPU's time-stamp counter (`rdtsc`).

## Method

- Release build (`-O3` via the `release` preset), run with `scripts/bench.sh`.
- The two threads of a queue test are **pinned** to different physical cores
  (`TACHYON_CPU_A=2`, `TACHYON_CPU_B=4` by default) so the OS can't move them
  and they don't share one core's hyper-threads.
- Latency runs do 10,000 warm-up round trips first, then record 1,000,000.
- Every sample is kept and sorted, so percentiles are exact (nearest rank).
- Each benchmark is run several times; the tables report the median run.

## Machine

| | |
|---|---|
| CPU | Intel Core i5-13450HX (6 P-cores + 4 E-cores, 16 threads, up to 4.6 GHz) |
| OS | Ubuntu, Linux 7.0, bare metal (not a VM) |
| Compiler | GCC 15.2 |

On this CPU, logical CPUs (0,1), (2,3) ... (10,11) are hyper-thread pairs of
the P-cores and 12-15 are E-cores, which is why the defaults are CPUs 2 and 4.

**WSL2 note:** WSL2 runs Linux in a virtual machine, so its CPUs are virtual.
Numbers measured there will be slower and noisier than the ones here.

## Results

Filled in as each component lands; see the final tables and graphs at the end.
