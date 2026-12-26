# Throughput benchmarks use Google Benchmark (bench_*). Latency benchmarks
# (latency_*) are plain programs that print p50/p99/p99.9 and write JSON.
function(tachyon_add_bench name file)
    add_executable(${name} ${file})
    target_link_libraries(${name} PRIVATE tachyon::tachyon benchmark::benchmark)
    target_include_directories(${name} PRIVATE ${PROJECT_SOURCE_DIR})
    tachyon_set_warnings(${name})
endfunction()
tachyon_add_bench(bench_mutex_queue queue/bench_mutex_queue.cpp)
tachyon_add_bench(bench_spsc queue/bench_spsc.cpp)
tachyon_add_bench(bench_mpsc queue/bench_mpsc.cpp)
tachyon_add_bench(bench_thread_pool sched/bench_thread_pool.cpp)

function(tachyon_add_latency name file)
    add_executable(${name} ${file})
    target_link_libraries(${name} PRIVATE tachyon::tachyon)
    target_include_directories(${name} PRIVATE ${PROJECT_SOURCE_DIR})
    tachyon_set_warnings(${name})
endfunction()

tachyon_add_latency(latency_spsc latency/latency_spsc.cpp)
