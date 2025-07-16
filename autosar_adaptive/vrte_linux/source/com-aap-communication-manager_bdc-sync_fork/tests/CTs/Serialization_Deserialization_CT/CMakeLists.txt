
setup_component_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        Array_Serialization_Deserialization_CT.cpp
        Enum_Serialization_Deserialization_CT.cpp
        Map_Serialization_Deserialization_CT.cpp
        String_Serialization_Deserialization_CT.cpp
        Struct_Serialization_Deserialization_CT.cpp
        Variant_Serialization_Deserialization_CT.cpp
        Vector_Serialization_Deserialization_CT.cpp
)

add_subdirectory(cfg)

target_link_libraries(${THIS_TEST_NAME}
    ${THIS_TEST_NAME}_comapi
    com_test_common
    pipc_tests_common
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(test.json.in test.json @ONLY)
