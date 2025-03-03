setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${SD_VLDTR_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(SD_VLDTR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd/routing)
set(SD_VLDTR_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/SDValidator_UT/Stubs)

file(GLOB SD_VLDTR_SOURCE ${SD_VLDTR_SOURCE_PATH}/src/sd_validator.cpp)
file(GLOB SD_VLDTR_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${SD_VLDTR_UT_SOURCES}
        ${SD_VLDTR_SOURCE}
        ${SD_VLDTR_STUB_SOURCE_PATH}/libsomeip_sd/routing/src/sd_map_handler.cpp
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${SD_VLDTR_STUB_SOURCE_PATH}/libsomeip/common/include/
        ${SD_VLDTR_STUB_SOURCE_PATH}/libsomeip/thread/include/
        ${SD_VLDTR_STUB_SOURCE_PATH}/libsomeip_sd/message/include/
        ${SD_VLDTR_STUB_SOURCE_PATH}/libsomeip_sd/service_discovery/include/
        ${SD_VLDTR_STUB_SOURCE_PATH}/libsomeip/message/include/
        ${SD_VLDTR_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/message/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
