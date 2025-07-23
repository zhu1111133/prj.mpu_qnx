# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        AccessControlList_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_psx pipc_logger)
