cmake_minimum_required(VERSION 3.20)
project(pipc)

include(cmake/config.cmake)
include(FetchContent)

# Helper cmd to enable capabilities required for daemons
set(SETCAP_DAEMON_CMD_PATH ${PROJECT_SOURCE_DIR}/cmake/setcap_daemon.cmake)

message(STATUS "CMAKE_VERSION ${CMAKE_VERSION}")
message(STATUS "System: ${CMAKE_SYSTEM_NAME}")

# Treat all compiler warnings as errors, so they don't pop up in dependent clusters etc.
add_compile_options(-Werror)

add_subdirectory(src)

if(PIPC_ENABLE_CONCEPTS_PLAYGROUND)
    add_subdirectory(concepts_playground)
endif()

if (NOT PIPC_BUILD_STANDALONE)
    if(PIPC_ENABLE_TESTING)
        if(PIPC_FETCH_GTEST_AUTOMATICALLY)
            message(STATUS "Fetching lib gtest from github.")
            # Workaround: Use INSTALL_GTEST as option to not trigger the CMP0077 warning
            # (more info: https://github.com/google/googletest/pull/3119)
            option(INSTALL_GTEST OFF)
            FetchContent_Populate(
                gtest
                GIT_REPOSITORY https://github.com/google/googletest.git
                GIT_TAG        release-1.11.0
                SOURCE_DIR     external/gtest
            )
            add_subdirectory(${gtest_SOURCE_DIR} EXCLUDE_FROM_ALL)
        endif()
        add_subdirectory(tests)
    else()
        # Even if tests shall not be built, we still want the pipc_tests_common library if other
        # components want to test something
        add_subdirectory(tests/common)
    endif()

    if (PIPC_ENABLE_BENCHMARKS)
        # Only compile benchmark if there is no package already available
        find_package(benchmark QUIET)
        if(NOT benchmark_FOUND)
            message(STATUS "Lib benchmark not found, fetching it from github.")
            # Only compile the lib, we are not interested in tests etc.
            set(BENCHMARK_ENABLE_TESTING OFF)
            set(BENCHMARK_ENABLE_EXCEPTIONS OFF)
            set(BENCHMARK_ENABLE_INSTALL OFF)
            set(BENCHMARK_ENABLE_GTEST_TESTS OFF)
            FetchContent_Populate(
                benchmark
                GIT_REPOSITORY https://github.com/google/benchmark.git
                GIT_TAG        v1.6.0
                SOURCE_DIR     external/benchmark
            )
            add_subdirectory(${benchmark_SOURCE_DIR} EXCLUDE_FROM_ALL)
        endif()
        # Only fetch iceoryx if we want to benchmark it
        if(PIPC_ENABLE_IOX_BENCHMARKS)
            message(STATUS "Benchmarks for iceoryx enabled, fetching it from github.")
            # TODO: Restricting the policy leads to error "publisher port already in use" !?
            # set(ONE_TO_MANY_ONLY TRUE)
            set(IOX_MAX_CHUNKS_ALLOCATED_PER_PUBLISHER_SIMULTANEOUSLY 128)
            set(IOX_MAX_PUBLISHER_HISTORY 0)
            set(BUILD_TEST OFF)
            #set(GTest_FOUND OFF)
            include(FetchContent)
            FetchContent_Populate(
                iceoryx
                GIT_REPOSITORY https://github.com/eclipse-iceoryx/iceoryx.git
                GIT_TAG        release_1.0
                SOURCE_DIR     external/iceoryx
            )
            add_subdirectory(${iceoryx_SOURCE_DIR}/iceoryx_utils EXCLUDE_FROM_ALL)
            add_subdirectory(${iceoryx_SOURCE_DIR}/iceoryx_posh EXCLUDE_FROM_ALL)
        endif()
        # Only fetch external queues if we want to benchmark them
        if(PIPC_ENABLE_EXTERNAL_QUEUE_BENCHMARKS)
            message(STATUS "Benchmarks for external queues enabled, fetching them from github.")
            include(FetchContent)
            FetchContent_Populate(
                etl
                GIT_REPOSITORY https://github.com/ETLCPP/etl.git
                GIT_TAG        20.17.2
                SOURCE_DIR     external/etl
            )
            add_subdirectory(${etl_SOURCE_DIR} EXCLUDE_FROM_ALL)
            include(FetchContent)
            FetchContent_Populate(
                rigtorp_mpmc
                GIT_REPOSITORY https://github.com/rigtorp/MPMCQueue.git
                GIT_TAG        v1.0
                SOURCE_DIR     external/rigtorp_mpmc
            )
            add_subdirectory(${rigtorp_mpmc_SOURCE_DIR} EXCLUDE_FROM_ALL)
        endif()
        add_subdirectory(bench)
    endif()
endif()

install(
    EXPORT pipcTargets
    DESTINATION lib/cmake/pipc
    NAMESPACE pipc::
)

include(CMakePackageConfigHelpers)

configure_package_config_file(cmake/pipcConfig.cmake.in
    "${CMAKE_BINARY_DIR}/pipcConfig.cmake"
    INSTALL_DESTINATION lib/cmake/pipc)

install(
    FILES
        "${CMAKE_BINARY_DIR}/pipcConfig.cmake"
    DESTINATION
        lib/cmake/pipc
)
