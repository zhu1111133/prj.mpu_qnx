set(TARGET_NAME "${THIS_TEST_NAME}_app2")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        app2.cpp
    LINK_LIBS
        GTest::gtest_main
        ara_com
        com_config
        com_utils
        com_test_common
        pipc_tests_common
    DEPENDENCIES
        ${THIS_TEST_NAME}_client_flatcfg
)

target_link_include_directories(${TARGET_NAME} com_config)
