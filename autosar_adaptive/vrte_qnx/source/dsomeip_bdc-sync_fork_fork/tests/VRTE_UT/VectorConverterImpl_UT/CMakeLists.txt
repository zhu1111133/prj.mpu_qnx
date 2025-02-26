setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${VECTOR_CONVERTER_IMPL_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(VECTOR_CONVERT_IMPL_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/message)

file(GLOB VECTOR_CONVERT_IMPL_SOURCE ${VECTOR_CONVERT_IMPL_SOURCE_PATH}/src/vector_converter_impl.cpp)
file(GLOB VECTOR_CONVERT_UT_SOURCE *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${VECTOR_CONVERT_UT_SOURCE}
        ${VECTOR_CONVERT_IMPL_SOURCE}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${VECTOR_CONVERT_IMPL_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
