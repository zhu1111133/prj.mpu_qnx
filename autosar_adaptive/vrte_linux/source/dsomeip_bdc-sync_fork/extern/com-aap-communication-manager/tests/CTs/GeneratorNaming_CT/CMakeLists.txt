
setup_component_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        IncludeFiles_CT.cpp
        IncludeFilesSkeleton_CT.cpp
        IncludeFilesProxy_CT.cpp
        NameSpaces_CT.cpp
        ServiceClasses_CT.cpp
)

add_subdirectory(cfg)

target_link_libraries(${THIS_TEST_NAME}
    ${THIS_TEST_NAME}_comapi
    com_test_common
    pipc_tests_common
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(test.json.in test.json @ONLY)
