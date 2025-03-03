# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

############################################
# Set configuration parameters
############################################

set(PROXIES
    "com/bosch/vrte/com/it/method/imethodapp1"
    "com/bosch/vrte/com/it/method/imethodapp3")

set(SKELETONS
    "com/bosch/vrte/com/it/method/imethodapp1"
    "com/bosch/vrte/com/it/method/imethodapp3")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/BT_Methods_ServiceManifest.arxml"
    "${ARA_HEADER}/BT_Methods_TransformationProps.arxml"
    "${ARA_HEADER}/Machine_BT_Methods_FS1.arxml"
    "${ARA_HEADER}/Machine_BT_Methods_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

comtest_add_test_controller_someip()

setup_int_test_gen()
