setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${SD_DEFINES_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(SD_DEFINES_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd/service_discovery)
set(SD_DEFINES_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/SDDefines_UT/Stubs)

file(GLOB SD_DEFINES_UT_SOURCE *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${SD_DEFINES_UT_SOURCE}
    INCLUDE_DIRS
        ${SD_DEFINES_STUB_SOURCE_PATH}/libsomeip_sd/message/include/
        ${SD_DEFINES_SOURCE_PATH}/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
