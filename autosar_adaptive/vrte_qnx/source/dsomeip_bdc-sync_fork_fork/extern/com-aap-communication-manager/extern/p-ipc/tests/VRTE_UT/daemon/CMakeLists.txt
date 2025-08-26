# Add test executable & ctest
pipc_add_ut(
    SOURCES
        Globals.cpp
        ContextContainer_UT.cpp
        Daemon_UT.cpp
        main_UT.cpp
        ProcEntry_UT.cpp
        ProcEntryPair_UT.cpp
        ProcRegistry_UT.cpp
        ProcSocketRegistry_UT.cpp
        SdRegistry_UT.cpp
        Segment_UT.cpp
        SegmentContainer_UT.cpp
        UserSegmentContainer_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME_LIB} PRIVATE pipc_daemon_lib)
target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_logger)
