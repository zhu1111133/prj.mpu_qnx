# Add test executable & ctest
pipc_add_ut(
    SOURCES
        Client_UT.cpp
        ClientBase_UT.cpp
        ClientFireAndForget_UT.cpp
        ClientPtpLayer_UT.cpp
        LoanClient_UT.cpp
        LoanClientBase_UT.cpp
        LoanClientFireAndForget_UT.cpp
        LoanClientFireAndForgetUntyped_UT.cpp
        LoanClientPtpLayer_UT.cpp
        LoanClientUntyped_UT.cpp
        LoanServer_UT.cpp
        LoanServerBase_UT.cpp
        LoanServerPtmpLayer_UT.cpp
        LoanServerFireAndForgetUntyped_UT.cpp
        Server_UT.cpp
        ServerFireAndForget_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME_LIB} PRIVATE pipc_rpc)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE 
    pipc_rte 
    pipc_transport
    pipc_logger)
