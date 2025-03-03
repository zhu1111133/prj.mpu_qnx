setup_component_test_base()

set(TARGET_NAME "${THIS_TEST_NAME}_app1")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        Array_Serialization_Deserialization_CT.cpp
        Enum_Serialization_Deserialization_CT.cpp
        Map_Serialization_Deserialization_CT.cpp
        String_Serialization_Deserialization_CT.cpp
        Struct_Serialization_Deserialization_CT.cpp
        S2S_Serialization_Deserialization_CT.cpp
        Variant_Serialization_Deserialization_CT.cpp
        Vector_Serialization_Deserialization_CT.cpp
    LINK_LIBS
        GTest::gtest_main
        ${THIS_TEST_NAME}_comapi
)

add_subdirectory(cfg)
