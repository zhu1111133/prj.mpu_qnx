# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "CT"
    SOURCES
        LoanPublisher_CT.cpp
        LoanSubscriber_CT.cpp
        LoanSubscriberBase_CT.cpp
        PublisherBase_CT.cpp
        Subscriber_CT.cpp
)
