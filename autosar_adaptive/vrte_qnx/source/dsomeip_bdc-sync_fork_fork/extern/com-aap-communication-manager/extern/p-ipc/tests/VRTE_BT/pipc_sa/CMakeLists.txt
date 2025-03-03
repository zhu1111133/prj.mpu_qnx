# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    EXECUTABLES
        client
        server
        server_daemon
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_server PRIVATE server.cpp)
target_sources(${CURRENT_TEST_NAME}_server_daemon PRIVATE server_daemon.cpp)
target_sources(${CURRENT_TEST_NAME}_client PRIVATE client.cpp)
