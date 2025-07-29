# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "CT"
    ENABLE_CAP_SETUID
    SOURCES
        AccessControlList_CT.cpp
)
