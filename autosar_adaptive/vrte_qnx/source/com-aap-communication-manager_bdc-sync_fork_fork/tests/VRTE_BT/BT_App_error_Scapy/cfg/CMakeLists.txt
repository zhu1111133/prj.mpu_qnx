
set(PROXIES
    "com/testing/bt/app_error/testmethodssomeip")

set(SKELETONS
    "com/testing/bt/app_error/testmethodssomeip")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_App_error_Service_Manifest.hadl"
    "${ARA_HEADER}/Machine_FS1.arxml"
    "${ARA_HEADER}/Deployment.arxml")

set(SWCL SWCL_1)
set(PROCS bt_app_error_scapy_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
