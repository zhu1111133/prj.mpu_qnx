
setup_component_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        Common_CT.cpp
        S2SMapping_CT.cpp
        S2SSerialization_DeserializationCT.cpp
)

add_subdirectory(cfg)

target_link_libraries(${THIS_TEST_NAME}
    ${THIS_TEST_NAME}_comapi
    com_test_common
    pipc_tests_common
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(test.json.in test.json @ONLY)
