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
    "com/testing/bt/field/notification/ifieldtestdefault"
    "com/testing/bt/field/notification/ifieldtestpoll"
    "com/testing/bt/field/notification/ifieldtestsinglethread"
    "com/testing/bt/field/notification/ifieldtestemptystruct"
)

set(SKELETONS
    "com/testing/bt/field/notification/ifieldtestdefault"
    "com/testing/bt/field/notification/ifieldtestpoll"
    "com/testing/bt/field/notification/ifieldtestsinglethread"
    "com/testing/bt/field/notification/ifieldtestemptystruct"
)

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json"
)

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json"
)

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_Fields_ServiceManifest.arxml"
    "${ARA_HEADER}/TransformationProps.arxml"
    "${ARA_HEADER}/Machine_FS1.arxml"
    "${ARA_HEADER}/Machine_FS2.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
)

comtest_add_test_controller_someip()

set(SWCL SWCL_1)

set(PROCS bt_fields_gtest bt_fields_app3)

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
    "${ARA_HEADER}/Machine_FS1_IAM_ON.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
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
