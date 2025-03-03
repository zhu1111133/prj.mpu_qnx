# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    ENABLE_CAP_SETUID
    START_PIPC_DAEMON
    EXECUTABLES
        publisher
        subscriber
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_publisher PRIVATE publisher.cpp)
target_link_libraries(${CURRENT_TEST_NAME}_publisher pipc_proc_reg)
target_sources(${CURRENT_TEST_NAME}_subscriber PRIVATE subscriber.cpp)
target_link_libraries(${CURRENT_TEST_NAME}_subscriber pipc_proc_reg)