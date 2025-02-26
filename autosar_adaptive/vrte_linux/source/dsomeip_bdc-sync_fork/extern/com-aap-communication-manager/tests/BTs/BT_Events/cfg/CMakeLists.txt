#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

############################################
# Set configuration parameters
############################################

set(PROXIES
    "com/testing/bt/api/iapp3notification"
    "com/testing/bt/api/setgethandlertest")

set(SKELETONS
    "com/testing/bt/api/iapp3notification"
    "com/testing/bt/api/setgethandlertest")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/ApplicationDesign/BT_Events_App1_ApplicationDesign.arxml"
    "${ARA_HEADER}/ApplicationDesign/BT_Events_App3_ApplicationDesign.arxml"
    "${ARA_HEADER}/ApplicationDesign/App1_Executable.arxml"
    "${ARA_HEADER}/ApplicationDesign/App3_Executable.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App1_Process.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App3_Process.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App1_ProcessToMachineMapping.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App3_ProcessToMachineMapping.arxml"
    "${ARA_HEADER}/MachineConfig/Machine_FS1.arxml"
    "${ARA_HEADER}/MachineConfig/Machine_FS2.arxml"
    "${ARA_HEADER}/MachineConfig/SDEventGroupTimingConfig.arxml"
    "${ARA_HEADER}/ServiceInterfaceDesign/BT_Events_IApp3Notification_ServiceInterface.arxml"
    "${ARA_HEADER}/ServiceInterfaceDesign/BT_Events_SetGetHandlerTest_ServiceInterface.arxml"
    "${ARA_HEADER}/ServiceInterfaceDesign/BT_Events_ImplDatatypes.arxml"
    "${ARA_HEADER}/ServiceInterfaceDesign/BT_Events_TransformationProps.arxml"
    "${ARA_HEADER}/ServiceDeployment/IApp3Notification_ProvidedServiceInstance.arxml"
    "${ARA_HEADER}/ServiceDeployment/IApp3Notification_RequiredServiceInstance.arxml"
    "${ARA_HEADER}/ServiceDeployment/IApp3Notification_ServiceInterfaceDeployment.arxml"
    "${ARA_HEADER}/ServiceDeployment/SetGetHandlerTest_ProvidedServiceInstance.arxml"
    "${ARA_HEADER}/ServiceDeployment/SetGetHandlerTest_RequiredServiceInstance.arxml"
    "${ARA_HEADER}/ServiceDeployment/SetGetHandlerTest_ServiceInterfaceDeployment.arxml")

comtest_add_test_controller_someip()

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
