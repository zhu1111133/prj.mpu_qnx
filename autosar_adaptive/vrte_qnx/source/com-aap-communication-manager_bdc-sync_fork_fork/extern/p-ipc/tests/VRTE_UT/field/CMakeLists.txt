# Add test executable & ctest
pipc_add_ut(
    SOURCES
        LoanSubscriber_UT.cpp
        LoanPublisher_UT.cpp
        LoanPublisherPtmpLayer_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME_LIB} PRIVATE pipc_field)
target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_logger)


