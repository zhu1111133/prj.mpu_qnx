# Add test executable & ctest
pipc_add_ut(
    LINK_LIBS
        pipc_daemon_lib
    SOURCES
        Globals.cpp
        Daemon_UT.cpp
        ProcEntryPair_UT.cpp
        ProcRegistry_UT.cpp
        ProcSocketRegistry_UT.cpp
        SdRegistry_UT.cpp
)
