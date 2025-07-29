# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    # ENABLE_CAP_SETUID
    START_PIPC_DAEMON
    EXECUTABLES
        app
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_app
    PRIVATE
        pub_sub.cpp
        rpc.cpp
)
target_link_libraries(${CURRENT_TEST_NAME}_app pipc_proc_reg)
