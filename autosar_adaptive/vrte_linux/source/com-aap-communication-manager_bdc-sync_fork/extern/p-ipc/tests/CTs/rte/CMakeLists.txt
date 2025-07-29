# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "CT"
    SOURCES
        ProviderEndpoint_CT.cpp
        User_CT.cpp
        UserEndpoint_CT.cpp
)
