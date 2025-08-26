# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        DispatchEntry_UT.cpp
        Message_UT.cpp
        MsgDispatcher_UT.cpp
        Port_UT.cpp
        PtpLayer_UT.cpp
)
