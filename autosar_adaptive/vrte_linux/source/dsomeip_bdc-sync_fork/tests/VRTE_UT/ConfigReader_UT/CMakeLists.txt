setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${CONFIG_READER_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(CONFIG_RDR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/common)
set(CONFIG_RDR_STUB_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/ConfigReader_UT/Stubs)

file(GLOB CONFIG_RDR_UT_SOURCES *.cpp)
file(GLOB CONFIG_RDR_SOURCES ${CONFIG_RDR_SOURCE_PATH}/src/config_reader.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${CONFIG_RDR_UT_SOURCES}
        ${CONFIG_RDR_SOURCES}
    INCLUDE_DIRS
        ${CONFIG_RDR_STUB_PATH}
        ${CONFIG_RDR_STUB_PATH}/libsomeip/include
        ${CONFIG_RDR_STUB_PATH}/libsomeip/common/include
        ${CONFIG_RDR_STUB_PATH}/libsomeip/common/include/config
        ${CONFIG_RDR_STUB_PATH}/libsomeip/logging/include
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
