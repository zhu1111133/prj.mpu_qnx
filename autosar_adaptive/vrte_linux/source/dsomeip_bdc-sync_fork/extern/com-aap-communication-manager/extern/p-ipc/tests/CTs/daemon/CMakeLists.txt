# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "CT"
    ENABLE_CAP_SETUID
    SOURCES
        Segment_CT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} pipc_daemon_lib)
