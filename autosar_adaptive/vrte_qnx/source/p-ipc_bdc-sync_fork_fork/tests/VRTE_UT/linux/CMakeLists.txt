# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        Epoll_UT.cpp
        SocketBase_UT.cpp
        UdsConnection_UT.cpp
        UdsListener_UT.cpp
)

target_link_include_directories(${CURRENT_TEST_NAME} pipc_linux)
target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_logger)
