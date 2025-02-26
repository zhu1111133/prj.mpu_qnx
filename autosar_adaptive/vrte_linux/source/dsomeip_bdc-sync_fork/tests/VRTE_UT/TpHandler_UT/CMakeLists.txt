setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${TP_HANDLER_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(CMN_STUBS_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/common/stubs)
set(COMM_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/communicator)
set(TP_HANDLER_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TpHandler_UT/Stubs)
set(THREAD_STUB_PATH ${TP_HANDLER_STUB_SOURCE_PATH}/libsomeip/thread)
set(LOG_MGR_STUB_PATH ${TP_HANDLER_STUB_SOURCE_PATH}/libsomeip/logging)

file(GLOB TP_HANDLER_SOURCE ${COMM_SOURCE_PATH}/src/tp_handler.cpp)
file(GLOB THREAD_STUB_SOURCE ${THREAD_STUB_PATH}/src/*.cpp)
file(GLOB TP_HANDLER_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${TP_HANDLER_UT_SOURCES}
        ${TP_HANDLER_SOURCE}
        ${THREAD_STUB_SOURCE}
    INCLUDE_DIRS
        ${TP_HANDLER_STUB_SOURCE_PATH}
        ${LOG_MGR_STUB_PATH}/include
        ${THREAD_STUB_PATH}/include
        ${COMM_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
