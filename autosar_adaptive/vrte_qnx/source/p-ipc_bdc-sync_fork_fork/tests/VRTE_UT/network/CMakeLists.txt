# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES 
        Listener_UT.cpp
        PtpLayer_UT.cpp
        Socket_UT.cpp
        TISocket_UT.cpp
)

# Enable access to private includes
target_link_include_directories(${CURRENT_TEST_NAME} pipc_protocol)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_network pipc_logger)
