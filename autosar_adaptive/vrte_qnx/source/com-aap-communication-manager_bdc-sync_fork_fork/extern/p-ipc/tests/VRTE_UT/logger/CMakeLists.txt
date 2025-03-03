# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        Logger_UT.cpp
)

target_link_include_directories(${CURRENT_TEST_NAME} pipc_logger)