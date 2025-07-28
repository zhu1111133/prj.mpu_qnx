set(TARGET_NAME "${THIS_TEST_NAME}_app1")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        AraOnPipcDaemon_CT_app1.cpp
    LINK_LIBS
        GTest::gtest_main
        com_config
        ${THIS_TEST_NAME}_comapi
        com_test_common
        pipc_tests_common
    DEPENDENCIES
        ${THIS_TEST_NAME}_client_flatcfg
)

target_include_directories(${TARGET_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/source/
)

target_link_include_directories(${TARGET_NAME} com_sd com_config pipc_daemon_lib)
