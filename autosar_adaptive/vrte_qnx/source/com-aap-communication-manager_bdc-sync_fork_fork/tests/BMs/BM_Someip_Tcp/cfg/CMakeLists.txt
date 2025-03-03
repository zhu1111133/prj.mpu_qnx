set(PROXIES
    "com/testing/bm/testbmevent"
    "com/testing/bm/testbmmethod")

set(SKELETONS
    "com/testing/bm/testbmevent"
    "com/testing/bm/testbmmethod")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "BM_Someip_Tcp.arxml"
    "Deployment.arxml"
    "Machine_FS1.arxml"
    "Machine_FS2.arxml"
    "SDEventGroupTimingConfig.arxml")


############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
