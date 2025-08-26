# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        Channel_UT.cpp
        Connection_UT.cpp
)
target_link_include_directories(${CURRENT_TEST_NAME} pipc_qnx)
target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_logger)
