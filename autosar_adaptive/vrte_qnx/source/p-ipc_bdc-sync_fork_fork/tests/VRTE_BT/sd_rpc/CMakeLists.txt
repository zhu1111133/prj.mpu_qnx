# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    START_PIPC_DAEMON
    EXECUTABLES
        client_b
        client_c
        server_a
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_server_a PRIVATE server_a.cpp)
target_sources(${CURRENT_TEST_NAME}_client_b PRIVATE client_b.cpp)
target_sources(${CURRENT_TEST_NAME}_client_c PRIVATE client_c.cpp)
