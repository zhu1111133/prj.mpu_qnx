# Include ac3log for all tests
link_libraries(iox_ac3log_adapter)

# Workaround for duplicate symbols, because we link against the lib we provide externally
# TODO: Remove this once we have link against a shared lib of pipc
add_link_options(LINKER:--allow-multiple-definition)

# Some generic variables, which are the same for all ITs

set(CURRENT_TEST_TYPE "BTs")

# Name of test-runner application
set(MAIN_TEST_EXE "_main_test_exe")

# Custom target for building all INT tests
add_custom_target(${CURRENT_TEST_TYPE})

if ("${COM_BUILD_SINGLE_BT}" STREQUAL "")
    add_subdirectory("BT_ChangeConfig")
    add_subdirectory("BT_Events")
    add_subdirectory("BT_E2E")
    add_subdirectory("BT_Fields")
    add_subdirectory("BT_Fields_Scapy")
    add_subdirectory("BT_GW_someip_mock")
    add_subdirectory("BT_IPC")
    # add_subdirectory("BT_GoldenExample")
    # add_subdirectory("BT_GoldenExample_Scapy")
    add_subdirectory("BT_Methods")
    add_subdirectory("BT_Methods_Scapy")
    add_subdirectory("BT_MultiClient")
    add_subdirectory("BT_Restart")
    add_subdirectory("BT_S2S")
    add_subdirectory("BT_SD")
    add_subdirectory("BT_SecOC")
    add_subdirectory("BT_SecOC_S2S")
    add_subdirectory("BT_Serializer")
    add_subdirectory("BT_Serializer_LengthField")
    add_subdirectory("BT_Serializer_MalformedMessage")
    add_subdirectory("BT_ServiceVersioning")
    add_subdirectory("BT_Types")
    add_subdirectory("BT_VerificationStatus")
    add_subdirectory("IT_E2E_Method")
    # TODO: Consider again for benchmarks if required
    # add_subdirectory("IT_ShortInterval")
else()
    add_subdirectory(${COM_BUILD_SINGLE_BT})
endif()

add_subdirectory(someip_mock)
