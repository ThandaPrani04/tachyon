include(GoogleTest)

# One test executable per file in tests/unit/.
function(tachyon_add_test name)
    add_executable(${name} unit/${name}.cpp)
    target_link_libraries(${name} PRIVATE tachyon::tachyon GTest::gtest_main)
    tachyon_set_warnings(${name})
    gtest_discover_tests(${name})
endfunction()

tachyon_add_test(test_smoke)
