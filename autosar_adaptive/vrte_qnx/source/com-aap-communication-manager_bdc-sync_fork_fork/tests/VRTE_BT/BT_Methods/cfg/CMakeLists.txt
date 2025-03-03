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

############################################
# Set configuration parameters
############################################

set(PROXIES
    "com/bosch/vrte/com/it/method/imethodapp1"
    "com/bosch/vrte/com/it/method/imethodapp3"
    "com/bosch/vrte/com/it/method/imethodmaxslots"
    "com/bosch/vrte/com/it/method/imethodprocessingmode")

set(SKELETONS
    "com/bosch/vrte/com/it/method/imethodapp1"
    "com/bosch/vrte/com/it/method/imethodapp3"
    "com/bosch/vrte/com/it/method/imethodmaxslots"
    "com/bosch/vrte/com/it/method/imethodprocessingmode")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_Methods_ServiceManifest.hadl"
    "${ARA_HEADER}/BT_Methods_TransformationProps.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machine_BT_Methods_FS1.arxml"
    "${ARA_HEADER}/Machine_BT_Methods_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

set(SWCL SWCL_1)

set(PROCS bt_methods_gtest bt_methods_app3)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

comtest_add_test_controller_someip()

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
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machine_BT_Methods_FS1_IAM_ON.arxml"
    "${ARA_HEADER}/executables.arxml"
    "${ARA_HEADER}/gateway_iam_grants.arxml"
    "${ARA_HEADER}/instance_mappings.arxml"
    "${ARA_HEADER}/com-communication-manager-secoc_deployment.arxml"
    "${ARA_HEADER}/com-communication-manager-verification_status_interfaces.arxml"
    "${TEST_COMMON_ARXMLS}"
)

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
