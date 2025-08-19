# Add test executable & ctest
pipc_add_ut(
    SOURCES
        LoanPublisher_UT.cpp
        LoanPublisherBase_UT.cpp
        LoanPublisherPtmpLayer_UT.cpp
        LoanPublisherPtpLayer_UT.cpp
        LoanSubscriber_UT.cpp
        LoanSubscriberBase_UT.cpp
        LoanSubscriberPtpLayer_UT.cpp
        MaxSampleCount_UT.cpp
        Publisher_UT.cpp
        PublisherBase_UT.cpp
        PublisherPtmpLayer_UT.cpp
        Subscriber_UT.cpp
        SubscriberPtpLayer_UT.cpp
        SubscriberPublicState_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME_LIB} PRIVATE pipc_pub_sub)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_rte pipc_transport pipc_logger)
