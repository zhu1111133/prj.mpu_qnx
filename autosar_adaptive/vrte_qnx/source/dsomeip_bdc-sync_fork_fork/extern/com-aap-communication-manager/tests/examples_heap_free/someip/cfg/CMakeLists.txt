# @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

############################################
# Set configuration parameters
############################################

set(THIS_TEST_NAME "com_example_someip")

set(PROXIES
    "vrte/com/examples/someipexample")

set(SKELETONS
    "vrte/com/examples/someipexample")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machines.arxml"
    "${ARA_HEADER}/SomeipExample_ApplicationDesign.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
    "${ARA_HEADER}/SomeipExample_SerializationProps.arxml")

set(SWCL SWCL_1)

set(PROCS someip_example_proxy someip_example_skeleton)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
