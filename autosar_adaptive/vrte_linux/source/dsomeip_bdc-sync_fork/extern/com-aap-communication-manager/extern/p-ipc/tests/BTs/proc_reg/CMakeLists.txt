# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    ENABLE_CAP_SETUID
    EXECUTABLES
        client_a
        client_b
        server
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_client_a PRIVATE client_a.cpp)
target_sources(${CURRENT_TEST_NAME}_client_b PRIVATE client_b.cpp)
target_sources(${CURRENT_TEST_NAME}_server PRIVATE server.cpp)

if (NOT PIPC_ENABLE_VRTE_PIPELINE_BUILD)
    add_custom_command(
      TARGET ${CURRENT_TEST_NAME}_server POST_BUILD
      COMMAND cmake -P ${SETCAP_DAEMON_CMD_PATH} ${CURRENT_TEST_NAME}_server
      COMMENT "Enabling CAP_SETUID for proc_reg server"
    )
endif()
