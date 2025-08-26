# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        App_UT.cpp
        CustomProviderId_UT.cpp
        Provider_UT.cpp
        ProviderEndpoint_UT.cpp
        ProviderId_UT.cpp
        StandaloneRuntime_UT.cpp
        User_UT.cpp
        UserEndpoint_UT.cpp
)

# Enable access to private includes
target_link_include_directories(${CURRENT_TEST_NAME} pipc_rte)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_transport pipc_logger)
