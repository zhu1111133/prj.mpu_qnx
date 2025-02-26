set(TARGET_NAME "${THIS_TEST_NAME}_app1")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        IAM_Integration_CT_app1.cpp
    LINK_LIBS
        GTest::gtest_main
        com_config
        ${THIS_TEST_NAME}_comapi
        com_test_common
        pipc_tests_common
        com_iam
        DEPENDENCIES
        ${THIS_TEST_NAME}_client_flatcfg
        ${THIS_TEST_NAME}_iam_flatcfg
)

target_link_include_directories(${TARGET_NAME} com_sd com_config)
