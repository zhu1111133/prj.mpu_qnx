# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        ProviderId_UT.cpp
        ProviderPtpLayer_UT.cpp
        ProviderPtmpLayer_UT.cpp
        UserPtpLayer_UT.cpp
        UserMsg_UT.cpp   
)
