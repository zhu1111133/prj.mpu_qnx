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
    "ara/com/testing/test_secocs2s")

set(SKELETONS
    "ara/com/testing/test_secocs2s")

set(DSOMEIP_FILES_FS1
    "MachineDesign_1_someip.json")

set(ARXML_FILES
    "AP_SWCL.arxml"
    "BT_SecOC_S2S.arxml"
    "Deployment.arxml"
    "ExecutionManifest.arxml")

set(SWCL SWCL_1)

set(PROCS bt_secoc_s2s_app1)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
