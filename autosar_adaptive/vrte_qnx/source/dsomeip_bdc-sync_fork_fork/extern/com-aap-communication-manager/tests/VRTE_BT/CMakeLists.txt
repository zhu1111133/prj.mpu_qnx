# =================================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------------------
# @copyright (c) 2017-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its
# contents to others without express authorization is prohibited. Offenders will be held liable for
# the payment of damages. All rights reserved in the event of the grant of a patent, utility model
# or design.
# =================================================================================================

# Include ac3log for all tests
link_libraries(iox_ac3log_adapter)

# Workaround for duplicate symbols, because we link against the lib we provide externally
# TODO: Remove this once we have link against a shared lib of pipc
add_link_options(LINKER:--allow-multiple-definition)

# Name of test-runner application
set(GTEST_EXE "_gtest")

# Custom target "BTs" for building all Binary tests
set(CURRENT_TEST_TYPE "BT")
add_custom_target(${CURRENT_TEST_TYPE}s)

if ("${COM_BUILD_SINGLE_BT}" STREQUAL "")
    add_subdirectory("BT_App_error")
    add_subdirectory("BT_App_error_Scapy")
    add_subdirectory("BT_AraPipcDaemonLimits")
    add_subdirectory("BT_ChangeConfig")
    add_subdirectory("BT_Events")
    add_subdirectory("BT_Events_Scapy")
    add_subdirectory("BT_E2E")
    add_subdirectory("BT_Fields")
    add_subdirectory("BT_Fields_Scapy")
    #add_subdirectory("BT_GoldenExample")
    #add_subdirectory("BT_GoldenExample_Scapy")
    add_subdirectory("BT_GW_someip_mock")
    add_subdirectory("BT_IAM")
    add_subdirectory("BT_IAM_disabled")
    add_subdirectory("BT_InstanceSpecifierStability")
    add_subdirectory("BT_IPC_Explicit")
    add_subdirectory("BT_IPC_Implicit")
    add_subdirectory("BT_ListenerThreadPool")
    add_subdirectory("BT_ListenerThreadPool_Implicit")
    add_subdirectory("BT_Methods_Request_Queue_Limits_IPC")
    add_subdirectory("BT_Methods")
    add_subdirectory("BT_Methods_Scapy")
    add_subdirectory("BT_MultiClient")
    add_subdirectory("BT_MultipleDeployments")
    add_subdirectory("BT_MultiProcesses")
    add_subdirectory("BT_Restart")
    add_subdirectory("BT_S2S")
    add_subdirectory("BT_SD")
    add_subdirectory("BT_SD_AppCrash")
    add_subdirectory("BT_SecOC")
    add_subdirectory("BT_SecOC_S2S")
    add_subdirectory("BT_Serializer")
    add_subdirectory("BT_Serializer_LengthField")
    add_subdirectory("BT_Serializer_MalformedMessage")
    add_subdirectory("BT_ServiceInterfaceMismatch")
    add_subdirectory("BT_ServiceVersioning")
    add_subdirectory("BT_Slow_Event_Receivers")
    add_subdirectory("BT_TLV_Struct")
    add_subdirectory("BT_Types")
    add_subdirectory("BT_VerificationStatus")
    add_subdirectory("IT_E2E_Method")
else()
    add_subdirectory(${COM_BUILD_SINGLE_BT})
endif()

add_subdirectory(someip_mock)