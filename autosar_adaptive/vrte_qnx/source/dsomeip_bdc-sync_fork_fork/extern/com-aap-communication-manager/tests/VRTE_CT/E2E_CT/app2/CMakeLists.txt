set(TARGET_NAME "${THIS_TEST_NAME}_app2")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        E2ECheck_Skeleton_Method_CT.cpp
    LINK_LIBS
        GTest::gtest_main
        ${THIS_TEST_NAME}_comapi
        com_test_common
        pipc_tests_common
    DEPENDENCIES
        ${THIS_TEST_NAME}_client_flatcfg
)

target_link_include_directories(${TARGET_NAME} com_e2e com_config)
