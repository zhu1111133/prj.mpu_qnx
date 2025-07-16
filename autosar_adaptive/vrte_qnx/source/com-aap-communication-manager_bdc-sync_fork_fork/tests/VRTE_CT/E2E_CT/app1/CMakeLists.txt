set(TARGET_NAME "${THIS_TEST_NAME}_app1")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        E2EConfig_Proxy_Event_CT.cpp
        E2EConfig_Proxy_Event_S2S_CT.cpp
        E2EConfig_Proxy_Field_CT.cpp
        E2EConfig_Proxy_Method_CT.cpp
        E2EConfig_Skeleton_Event_CT.cpp
        E2EConfig_Skeleton_Event_S2S_CT.cpp
        E2EConfig_Skeleton_Field_CT.cpp
        E2EConfig_Skeleton_Method_CT.cpp
        E2EConfig_Skeleton_NoMethods_CT.cpp
    LINK_LIBS
        GTest::gtest_main
        ${THIS_TEST_NAME}_comapi
        com_test_common
        pipc_tests_common
    DEPENDENCIES
        ${THIS_TEST_NAME}_client_flatcfg
)

target_link_include_directories(${TARGET_NAME} com_e2e com_config)
