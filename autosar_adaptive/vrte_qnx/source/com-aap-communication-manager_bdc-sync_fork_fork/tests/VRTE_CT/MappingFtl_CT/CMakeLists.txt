setup_component_test_base()

set(TARGET_NAME "${THIS_TEST_NAME}_app1")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        MappingFtl_CT.cpp
    LINK_LIBS
        GTest::gtest_main
        ${THIS_TEST_NAME}_comapi
        com_test_common
)

add_subdirectory(cfg)
