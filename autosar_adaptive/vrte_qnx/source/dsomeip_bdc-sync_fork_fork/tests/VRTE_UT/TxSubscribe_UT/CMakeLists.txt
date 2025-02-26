setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${TX_SUBSCRIBE_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(TX_SUBSCRIBE_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd/service_discovery)
set(TX_SUBSCRIBE_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TxSubscribe_UT/Stubs)

file(GLOB LIBSOMEIP_THREAD_STUB_SOURCE ${TX_SUBSCRIBE_STUB_SOURCE_PATH}/libsomeip/thread/src/*.cpp)
file(GLOB TX_SUBSCRIBE_SOURCE ${TX_SUBSCRIBE_SOURCE_PATH}/src/tx_subscribe.cpp)
file(GLOB TX_SUBSCRIBE_UT_SOURCE *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${TX_SUBSCRIBE_UT_SOURCE}
        ${TX_SUBSCRIBE_SOURCE}
        ${LIBSOMEIP_THREAD_STUB_SOURCE}
    INCLUDE_DIRS
        ${TX_SUBSCRIBE_STUB_SOURCE_PATH}/libsomeip/thread/include/
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${TX_SUBSCRIBE_STUB_SOURCE_PATH}/libsomeip/common/include/
        ${TX_SUBSCRIBE_STUB_SOURCE_PATH}/libsomeip_sd/message/include/
        ${TX_SUBSCRIBE_SOURCE_PATH}/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
