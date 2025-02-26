# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    START_PIPC_DAEMON
    EXECUTABLES
        app1
        app2_1
        app2_2
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_app1 PRIVATE app1.cpp)
target_sources(${CURRENT_TEST_NAME}_app2_1 PRIVATE app2_1.cpp)
target_sources(${CURRENT_TEST_NAME}_app2_2 PRIVATE app2_2.cpp)