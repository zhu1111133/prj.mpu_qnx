setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${TIMER_MNGR_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(TIMER_MNGR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/thread)
set(TIMER_MNGR_UT_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TimerManager_UT)

file(GLOB TIMER_MNGR_UT_SOURCES *.cpp)
file(GLOB TIMER_MNGR_SOURCES ${TIMER_MNGR_SOURCE_PATH}/src/timer_manager.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${TIMER_MNGR_UT_SOURCES}
        ${TIMER_MNGR_SOURCES}
    INCLUDE_DIRS
        ${TIMER_MNGR_UT_SOURCE_PATH}
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${TIMER_MNGR_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
