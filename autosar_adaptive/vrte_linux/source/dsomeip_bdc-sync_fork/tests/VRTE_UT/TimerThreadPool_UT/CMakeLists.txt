setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${THREAD_POOL_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(TIMER_THREAD_POOL_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/thread)
set(TIMER_THREAD_POOL_STUB_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TimerThreadPool_UT/Stubs/libsomeip/thread)

file(GLOB THREAD_POOL_SOURCE ${TIMER_THREAD_POOL_SOURCE_PATH}/src/timer_thread_pool.cpp)
file(GLOB THREAD_IMPL_STUB_SOURCE ${TIMER_THREAD_POOL_STUB_PATH}/src/timer_thread_impl.cpp)
file(GLOB TIMER_THREAD_POOL_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${THREAD_IMPL_STUB_SOURCE}
        ${TIMER_THREAD_POOL_UT_SOURCES}
        ${THREAD_POOL_SOURCE}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${TIMER_THREAD_POOL_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
