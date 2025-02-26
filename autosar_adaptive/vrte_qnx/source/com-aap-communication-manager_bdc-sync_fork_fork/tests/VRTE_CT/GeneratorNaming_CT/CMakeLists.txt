setup_component_test_base()

set(TARGET_NAME "${THIS_TEST_NAME}_app1")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        IncludeFiles_CT.cpp
        IncludeFilesSkeleton_CT.cpp
        IncludeFilesProxy_CT.cpp
        NameSpaces_CT.cpp
        ServiceClasses_CT.cpp
    LINK_LIBS
        GTest::gtest_main
        ${THIS_TEST_NAME}_comapi
)

add_subdirectory(cfg)
