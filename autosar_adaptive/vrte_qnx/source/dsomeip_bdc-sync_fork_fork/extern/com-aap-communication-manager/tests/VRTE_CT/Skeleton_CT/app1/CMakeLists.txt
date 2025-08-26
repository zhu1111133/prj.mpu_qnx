set(TARGET_NAME "${THIS_TEST_NAME}_app1")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        Skeleton_CT_general.cpp
        Skeleton_CT_generalWithFields.cpp
        SkeletonWithAppErrors_CT.cpp
    LINK_LIBS
        GTest::gtest_main
        ${THIS_TEST_NAME}_comapi
        com_test_common
        pipc_tests_common
    DEPENDENCIES
        ${THIS_TEST_NAME}_client_flatcfg
)

target_link_include_directories(${TARGET_NAME} com_sd com_config)
