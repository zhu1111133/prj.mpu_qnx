# @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

############################################
# Set configuration parameters
############################################

set(THIS_TEST_NAME "com_example_e2e")

set(PROXIES
    "vrte/com/examples/e2e_example")

set(SKELETONS
    "vrte/com/examples/e2e_example")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machines.arxml"
    "${ARA_HEADER}/E2E_Example_ApplicationDesign.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

set(SWCL SWCL_1)

set(PROCS e2e_example_proxy e2e_example_skeleton)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
