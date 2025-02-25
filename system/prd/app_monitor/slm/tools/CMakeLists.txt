if (USE_TOOLS_WAIT_FOR)
    add_subdirectory(wait_for)
endif()

if (USE_TOOLS_RESET_SOC)
    add_subdirectory(reset_soc)
endif()

if (USE_TOOLS_PNAME_2_PID)
    add_subdirectory(process_name_2_pid)
endif()

if (USE_TOOLS_SLEEP_FOREVER)
    add_subdirectory(sleep_forever)
endif()

if (USE_TOOLS_WATCHDOG_TESTS)
    add_subdirectory(watchdog_tests)
endif()

if (USE_TOOLS_DEPENDENCIES_TEST_TOOLS)
    add_subdirectory(dependencies_test_tools)
endif()