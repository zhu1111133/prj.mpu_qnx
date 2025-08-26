add_library(bench_common INTERFACE)

target_include_directories(bench_common
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(bench_common INTERFACE
    benchmark::benchmark
    benchmark::benchmark_main
    pipc_tests_common
    pipc
)
