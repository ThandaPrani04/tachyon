include(GoogleTest)

# tachyon_add_test(<name> <label> <source>): one test executable per file.
# Labels let you run a group: ctest --preset debug -L unit  (or -L stress)
function(tachyon_add_test name label src)
    add_executable(${name} ${src})
    target_link_libraries(${name} PRIVATE tachyon::tachyon GTest::gtest_main)
    target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${PROJECT_SOURCE_DIR})
    tachyon_set_warnings(${name})
    gtest_discover_tests(${name} PROPERTIES LABELS ${label} TIMEOUT 300 DISCOVERY_TIMEOUT 60)
endfunction()

foreach(t smoke core mutex_queue histogram spsc_queue mpsc_queue job thread_pool)
    tachyon_add_test(test_${t} unit unit/test_${t}.cpp)
endforeach()

# Stress tests: many threads, millions of operations, nothing lost.
foreach(t spsc mpsc)
    tachyon_add_test(stress_${t} stress stress/stress_${t}.cpp)
endforeach()
