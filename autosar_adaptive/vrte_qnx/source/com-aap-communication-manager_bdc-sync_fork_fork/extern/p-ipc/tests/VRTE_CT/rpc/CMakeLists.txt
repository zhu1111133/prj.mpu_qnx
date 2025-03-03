# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "CT"
    SOURCES
        Client_CT.cpp
        ClientFireAndForget_CT.cpp
        LoanClient_CT.cpp
        LoanClientFireAndForget_CT.cpp
)
