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
