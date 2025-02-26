
# Workaround for duplicate symbols, because we link against the lib we provide externally
# TODO: Remove this once we have link against a shared lib of pipc
add_link_options(LINKER:--allow-multiple-definition)

# Some generic variables, which are the same for all ITs
set(ECUCFG_FILES
    "COM_nodeData.ecucfg")

set(CURRENT_TEST_TYPE "TC8")

# Set the "TC8" suffix for any executable
set(CMAKE_EXECUTABLE_SUFFIX "_${CURRENT_TEST_TYPE}")

# Name of test-runner application
set(MAIN_TEST_EXE "_main_test_exe")

# Custom target for building all INT tests
add_custom_target(${CURRENT_TEST_TYPE})

add_subdirectory("common_cpp/iox_ac3log_adapter")
add_subdirectory("common_cpp/utils")
add_subdirectory("common_cpp/TC8_app")

# Add all tests which shall be considered for build & test
add_subdirectory("SOMEIPSRV_SETUP_01")
add_subdirectory("SOMEIPSRV_FORMAT_01")
add_subdirectory("SOMEIPSRV_FORMAT_03")
add_subdirectory("SOMEIPSRV_OPTIONS_01")
add_subdirectory("SOMEIPSRV_OPTIONS_02")
add_subdirectory("SOMEIPSRV_ONWIRE_02")
add_subdirectory("SOMEIPSRV_ONWIRE_03")
add_subdirectory("SOMEIPSRV_RPC_02")
add_subdirectory("SOMEIP_ETS_03")
add_subdirectory("SOMEIP_ETS_05")
