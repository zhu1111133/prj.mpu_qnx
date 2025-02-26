link_libraries(pipc)

# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    ENABLE_CAP_SETUID
    EXECUTABLES
        uds_daemon
        uds_client_a
        uds_client_b
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_uds_daemon PRIVATE uds_daemon.cpp)
target_sources(${CURRENT_TEST_NAME}_uds_client_a PRIVATE uds_client_a.cpp)
target_sources(${CURRENT_TEST_NAME}_uds_client_b PRIVATE uds_client_b.cpp)

target_link_libraries(${CURRENT_TEST_NAME}_uds_daemon PRIVATE)
target_link_libraries(${CURRENT_TEST_NAME}_uds_client_a PRIVATE)
target_link_libraries(${CURRENT_TEST_NAME}_uds_client_b PRIVATE)
