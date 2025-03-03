# © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

############################################
# Set configuration parameters
############################################

set(PROXIES
    "com/testing/bt/multipledeployments/testinterface")

set(SKELETONS
    "com/testing/bt/multipledeployments/testinterface")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_MultipleDeployments_ServiceInstanceManifest.arxml"
    "${ARA_HEADER}/BT_MultipleDeployments_ServiceManifest.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machine_FS1.arxml"
    "${ARA_HEADER}/Machine_FS2.arxml")

comtest_add_test_controller_someip()

set(SWCL SWCL_1)

set(PROCS bt_multipledeployments_gtest bt_multipledeployments_app2 bt_multipledeployments_app3)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
