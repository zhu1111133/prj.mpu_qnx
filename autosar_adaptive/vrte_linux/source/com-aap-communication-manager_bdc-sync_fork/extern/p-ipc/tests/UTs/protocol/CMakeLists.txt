# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        EndpointEntry_UT.cpp
        Message_UT.cpp
        PtmpEndpoint_UT.cpp
        PtpEndpoint_UT.cpp
)
