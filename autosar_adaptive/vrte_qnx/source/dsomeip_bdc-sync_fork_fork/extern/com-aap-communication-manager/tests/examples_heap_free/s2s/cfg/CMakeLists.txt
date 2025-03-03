# @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

############################################
# Set configuration parameters
############################################

set(THIS_TEST_NAME "com_example_s2s")

set(PROXIES
    "vrte/com/examples/s2sexample")

set(SKELETONS
    "vrte/com/examples/s2sexample")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machines.arxml"
    "${ARA_HEADER}/S2SDeployment.arxml"
    "${ARA_HEADER}/S2SExample_ApplicationDesign.arxml"
    "${ARA_HEADER}/S2SExample_ServiceInstanceManifest.arxml"
    "${ARA_HEADER}/SDEventGroupTimingConfig.arxml")

set(SWCL SWCL_1)

set(PROCS s2s_example_proxy s2s_example_skeleton)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
