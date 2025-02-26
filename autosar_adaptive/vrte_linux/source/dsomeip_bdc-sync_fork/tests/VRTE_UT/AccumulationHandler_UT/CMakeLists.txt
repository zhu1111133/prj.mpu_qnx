setup_unit_test_base()

if(${do_Coverage} STREQUAL "gcov")
message ("-- ${THIS_TEST_NAME}: generate test coverage")
append_coverage_compiler_flags()
setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${ACCUMULATION_HANDLER_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(LIB_COMMUNICATOR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/communicator)
set(STUB_THREAD_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/AccumulationHandler_UT/Stubs/libsomeip/thread)
set(STUB_LOG_INCLUDE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/AccumulationHandler_UT/Stubs/ara/log/)
set(STUB_LOG_MANAGER_INCLUDE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/AccumulationHandler_UT/Stubs/libsomeip/logging/)

file(GLOB ACCUMULATION_HANDLER_SOURCE ${LIB_COMMUNICATOR_SOURCE_PATH}/src/accumulation_handler.cpp)
file(GLOB THREAD_STUB_SOURCE ${STUB_THREAD_SOURCE_PATH}/src/*.cpp)
file(GLOB ACCUMULATION_HANDLER_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${ACCUMULATION_HANDLER_UT_SOURCES}
        ${ACCUMULATION_HANDLER_SOURCE}
        ${THREAD_STUB_SOURCE}
    INCLUDE_DIRS
        ${STUB_LOG_INCLUDE_PATH}
        ${STUB_LOG_MANAGER_INCLUDE_PATH}/include
        ${STUB_THREAD_SOURCE_PATH}/include
        ${LIB_COMMUNICATOR_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/internal/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
