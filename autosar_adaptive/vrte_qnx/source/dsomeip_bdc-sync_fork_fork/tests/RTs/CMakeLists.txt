
# Workaround for duplicate symbols, because we link against the lib we provide externally
# TODO: Remove this once we have link against a shared lib of pipc
add_link_options(LINKER:--allow-multiple-definition)

# Some generic variables, which are the same for all ITs
set(ECUCFG_FILES
    "COM_nodeData.ecucfg")

set(CURRENT_TEST_TYPE "RTs")

# Set the "RTs" suffix for any executable
set(CMAKE_EXECUTABLE_SUFFIX "_${CURRENT_TEST_TYPE}")

# Name of test-runner application
set(MAIN_TEST_EXE "_main_test_exe")

# Custom target for building all INT tests
add_custom_target(${CURRENT_TEST_TYPE})

# Add all tests which shall be considered for build & test
add_subdirectory("RT_High_Stress")
add_subdirectory("RT_SendNotification_Immediately")

