# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        Psx_UT.cpp
        Psx_Acl_UT.cpp
        Stub/Psx.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_psx pipc_logger)
