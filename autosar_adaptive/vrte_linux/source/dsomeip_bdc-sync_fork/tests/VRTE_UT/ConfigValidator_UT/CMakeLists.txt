setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${CONFIG_VALIDATOR_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(CONFIG_VALIDATOR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/common)
set(CONFIG_VALIDATOR_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/ConfigValidator_UT/Stubs/libsomeip/common)

file(GLOB CONFIG_VALIDATOR_UT_SOURCES *.cpp)
file(GLOB CONFIG_VALIDATOR_SOURCES ${CONFIG_VALIDATOR_SOURCE_PATH}/src/config_validator.cpp)
file(GLOB CONFIG_RDR_STUB_SOURCES ${CONFIG_VALIDATOR_STUB_SOURCE_PATH}/src/*.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${CONFIG_VALIDATOR_UT_SOURCES}
        ${CONFIG_VALIDATOR_SOURCES}
        ${CONFIG_RDR_STUB_SOURCES}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/ConfigValidator_UT/Stubs/libsomeip/common/include
        ${CONFIG_VALIDATOR_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
