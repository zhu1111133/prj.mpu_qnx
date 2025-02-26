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
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/ApplicationDesign/BT_Events_App1_ApplicationDesign.arxml"
    "${ARA_HEADER}/ApplicationDesign/BT_Events_App3_ApplicationDesign.arxml"
    "${ARA_HEADER}/ApplicationDesign/App1_Executable.arxml"
    "${ARA_HEADER}/ApplicationDesign/App3_Executable.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App1_Process.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App3_Process.arxml"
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

set(SWCL SWCL_1)

set(PROCS bt_events_gtest bt_events_app3)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()

#######################################################
# Install another test but with different configuration
#######################################################
set(BASE_TEST_NAME ${THIS_TEST_NAME}) 
set(THIS_TEST_NAME "${THIS_TEST_NAME}_cfg_IAM_enabled")

# Change only the install folder, and the gen add an extension one
set(INSTALL_FOLDER ${INSTALL_FOLDER}_cfg_IAM_enabled)
set(GEN_FOLDER_EX ${GEN_FOLDER}_cfg_IAM_enabled)

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL_IAM_MODULE.arxml"
    "${ARA_HEADER}/ApplicationDesign/App1_Executable.arxml"
    "${ARA_HEADER}/ApplicationDesign/App3_Executable.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App1_Process.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App3_Process.arxml"
    "${ARA_HEADER}/MachineConfig/Machine_FS1_IAM_ON.arxml"
    "${ARA_HEADER}/executables.arxml"
    "${ARA_HEADER}/gateway_iam_grants.arxml"
    "${ARA_HEADER}/instance_mappings.arxml"
    "${ARA_HEADER}/com-communication-manager-secoc_deployment.arxml"
    "${ARA_HEADER}/com-communication-manager-verification_status_interfaces.arxml"
    "${TEST_COMMON_ARXMLS}")

add_vrte_iam_proc_flatcfg_config(
    ${THIS_TEST_NAME}_iam_flatcfg
    SWCL
        ${SWCL}
    ARXMLS
        ${ARXML_FILES}
    GEN_DIR
        ${GEN_FOLDER}_cfg_IAM_enabled/flatcfg/arapipcd
    VERBOSE
)
    
install_test_app(${BASE_TEST_NAME}${GTEST_EXE} FS1)
install_test_app(${BASE_TEST_NAME}_app3 FS2)
install_all_gen()

add_dependencies(${BASE_TEST_NAME} ${THIS_TEST_NAME}_iam_flatcfg)
