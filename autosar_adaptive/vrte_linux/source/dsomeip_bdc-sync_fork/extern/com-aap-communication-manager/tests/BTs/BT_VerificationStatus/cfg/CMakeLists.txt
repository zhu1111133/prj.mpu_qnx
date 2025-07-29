# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

############################################
# Set configuration parameters
############################################

set(PROXIES
    "ara/com/testing/test_verificationstatus")

set(SKELETONS
    "ara/com/testing/test_verificationstatus")

set(DSOMEIP_FILES_FS1
    "MachineDesign_0_someip.json"
    )

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/BT_VerificationStatus_ServiceManifest.arxml"
    "${ARA_HEADER}/Deployment.arxml")


############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
