setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${RX_OFFER_SERVICE_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(RX_OFFER_SERVICE_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd/service_discovery)
set(RX_OFFER_SERVICE_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/RxOfferService_UT/Stubs)
set(THREAD_STUB_SOURCE_PATH ${RX_OFFER_SERVICE_STUB_SOURCE_PATH}/libsomeip/thread)

file(GLOB THREAD_STUB_SOURCE ${THREAD_STUB_SOURCE_PATH}/src/*.cpp)
file(GLOB RX_OFFER_SERVICE_SOURCE ${RX_OFFER_SERVICE_SOURCE_PATH}/src/rx_offer_service.cpp)
file(GLOB RX_OFFER_SERVICE_UT_SOURCE *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${RX_OFFER_SERVICE_UT_SOURCE}
        ${RX_OFFER_SERVICE_SOURCE}
        ${THREAD_STUB_SOURCE}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${RX_OFFER_SERVICE_STUB_SOURCE_PATH}/libsomeip/common/include/
        ${RX_OFFER_SERVICE_STUB_SOURCE_PATH}/libsomeip_sd/message/include/
        ${RX_OFFER_SERVICE_SOURCE_PATH}/include/
        ${THREAD_STUB_SOURCE_PATH}/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
