
# Workaround for duplicate symbols, because we link against the lib we provide externally
# TODO: Remove this once we have link against a shared lib of pipc
add_link_options(LINKER:--allow-multiple-definition)

# Some generic variables, which are the same for all ITs
set(ECUCFG_FILES
    "COM_nodeData.ecucfg")

set(CURRENT_TEST_TYPE "BTs_DSOMEIP")

# Set the "_IT" suffix for any executable
set(CMAKE_EXECUTABLE_SUFFIX "_${CURRENT_TEST_TYPE}") 

# Name of test-runner application
set(MAIN_TEST_EXE "_main_test_exe")

# Custom target for building all INT tests
add_custom_target(${CURRENT_TEST_TYPE})

# Add all tests which shall be considered for build & test
add_subdirectory("BT_Dynamic_3_1_RequestResponse_UDP_and_TCP")
add_subdirectory("BT_Dynamic_6_2_SendNotification_TCP")
add_subdirectory("BT_Dynamic_6_6_SendNotification_TP")
add_subdirectory("BT_Dynamic_RequestResponse_TP_UDP")
if(NOT PIPELINE_IS_PULL_REQUEST)
   add_subdirectory("BT_Dynamic_EmptyEvent")
   add_subdirectory("BT_Dynamic_1_1_RequestResponse_UDP")
   add_subdirectory("BT_Dynamic_2_1_RequestResponse_TCP")
   add_subdirectory("BT_Dynamic_3_3_Big_TP")
   add_subdirectory("BT_Dynamic_4_1_RequestResponse_UDP_Restart_Offer")
   add_subdirectory("BT_Dynamic_6_1_SendNotification_UDP")
   add_subdirectory("BT_Dynamic_6_5_SendNotification_UDP_TCP")
   add_subdirectory("BT_Dynamic_8_1_SendNotification_UDP_TCP")
   add_subdirectory("BT_Dynamic_9_1_SendNotification_UDP_TCP")
   add_subdirectory("BT_Dynamic_Accumulation_UdpCollectionTrigger")
   add_subdirectory("BT_Dynamic_Accumulation_UdpCollectionBufferTimeout")
   add_subdirectory("BT_Dynamic_Accumulation_UdpCollectionBufferSizeThreshold")
   add_subdirectory("BT_Dynamic_Accumulation_MaxSize")
   add_subdirectory("BT_Dynamic_All_SD_Phases")
   add_subdirectory("BT_Dynamic_Identify_The_Right_Event")
   add_subdirectory("BT_Dynamic_link_up_link_down")
   add_subdirectory("BT_Dynamic_MultiEntry")
   add_subdirectory("BT_Dynamic_MultipleMessage_TCP")
   add_subdirectory("BT_Dynamic_Repetition_Phase_and_PRS_Example")
   add_subdirectory("BT_Dynamic_Skip_Repetition_Phase")
   add_subdirectory("BT_Dynamic_StopOfferService")
   add_subdirectory("BT_Dynamic_SubscribeNack")
   add_subdirectory("BT_Dynamic_TTL_expire")
   add_subdirectory("BT_MultiServiceInstance")
   add_subdirectory("BT_Multiclient_UDP")
   add_subdirectory("BT_RadarScapy_Fusion_Fusion_UDP")
   add_subdirectory("BT_SessionHandling")
   add_subdirectory("BT_Static_1_1_RequestResponse_UDP")
   add_subdirectory("BT_Static_SameMethodID_DifferentServiceInstanceID")
   add_subdirectory("BT_Dynamic_RequestResponse_ConsecutiveTP_UDP")
   add_subdirectory("BT_Dynamic_RequestResponse_BoundaryTP_UDP")
   add_subdirectory("BT_Dynamic_Shutdown_Behavior")
   add_subdirectory("BT_Dynamic_RequestResponse_UDP_MultipleEntries_1")
   add_subdirectory("BT_Dynamic_RequestResponse_UDP_MultipleEntries_2")
   add_subdirectory("BT_Dynamic_RequestResponse_UDP_MultipleEntries_3")
   add_subdirectory("BT_Dynamic_Only_TTL_Configured")
   add_subdirectory("BT_Dynamic_Packing_Entries_Together")
   add_subdirectory("BT_Dynamic_DifferentServices_SameEndpoints")
   add_subdirectory("BT_Dynamic_link_down_link_up_reboot_session_id_1")
   add_subdirectory("BT_Dynamic_Endpoint_Options")
   add_subdirectory("BT_Dynamic_Change_System_Time")
   add_subdirectory("BT_Dynamic_ErrorHandlingMessageSize")
   add_subdirectory("BT_Dynamic_Scapy_Serialization")
   add_subdirectory("BT_Dynamic_Multiple_Network_Interface")
   add_subdirectory("BT_Dynamic_Options_and_Entries")
   add_subdirectory("BT_Dynamic_SendNotification_Fail_When_TTL_Expire")
   add_subdirectory("BT_Dynamic_TCP_KeepAlive")
   add_subdirectory("BT_RadarScapy_Fusion_Fusion_Same_ECU")
endif()
