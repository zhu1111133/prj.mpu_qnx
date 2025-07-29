# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        Creditor_UT.cpp
        Debitor_UT.cpp
        Loan_UT.cpp
        LoanedSamplePtr_UT.cpp
        LoanId_UT.cpp
        SamplePool_UT.cpp
        SamplePtr_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_loan pipc_logger)
