
setup_unit_test_base()

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DENDIAN_OVERRIDE")

if (gcov-coverage)
  message ("-- S2SLib_UT: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${S2S_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
            "${CMAKE_SOURCE_DIR}/build/*"
            "${CMAKE_SOURCE_DIR}/extern/*"
            "${CMAKE_SOURCE_DIR}/source/serializer/*"
            "${CMAKE_SOURCE_DIR}/source/ara/*"
            "${CMAKE_SOURCE_DIR}/source/binding_iox/*"
            "${CMAKE_SOURCE_DIR}/source/e2e/*"
            "${CMAKE_SOURCE_DIR}/source/service_deployment/*"
            "${CMAKE_SOURCE_DIR}/source/utils/*"
            "${CMAKE_SOURCE_DIR}/tests/*"
    )
endif()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        s2s_e2e_factory_UT.cpp
        s2s_log_UT.cpp
        s2s_translation_UT.cpp
        s2s_type_convert_UT.cpp
        s2s_utils_UT.cpp
        s2s_validation_UT.cpp
)

# Enable access to private includes
target_link_include_directories(${THIS_TEST_NAME} com_s2s)

target_link_libraries(${THIS_TEST_NAME}
    ara_com
    # TODO: Stub the E2E factory
    com_e2e
    com_utils
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)
