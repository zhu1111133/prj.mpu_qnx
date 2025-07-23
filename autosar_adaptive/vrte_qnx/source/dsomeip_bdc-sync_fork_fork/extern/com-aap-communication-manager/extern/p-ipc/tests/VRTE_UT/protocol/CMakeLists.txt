# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        DefaultLayer_UT.cpp
        EndpointBase_UT.cpp
        EndpointEntry_UT.cpp
        Layer_UT.cpp
        Message_UT.cpp
        PtmpEndpoint_UT.cpp
        PtpEndpoint_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_protocol)
