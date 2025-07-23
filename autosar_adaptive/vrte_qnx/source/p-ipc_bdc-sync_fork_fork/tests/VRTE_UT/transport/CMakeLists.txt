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

# Enable access to private includes
target_link_include_directories(${CURRENT_TEST_NAME} pipc_transport)
target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_logger)

