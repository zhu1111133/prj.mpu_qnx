# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    ENABLE_CAP_SETUID
    START_PIPC_DAEMON
    EXECUTABLES
        publisher_abort_reinit
        publisher_abort
        publisher_disconnect
        subscriber
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_publisher_abort PRIVATE publisher_abort.cpp)
target_sources(${CURRENT_TEST_NAME}_publisher_abort_reinit PRIVATE publisher_abort_reinit.cpp)
target_sources(${CURRENT_TEST_NAME}_publisher_disconnect PRIVATE publisher_disconnect.cpp)
target_sources(${CURRENT_TEST_NAME}_subscriber PRIVATE subscriber.cpp)
