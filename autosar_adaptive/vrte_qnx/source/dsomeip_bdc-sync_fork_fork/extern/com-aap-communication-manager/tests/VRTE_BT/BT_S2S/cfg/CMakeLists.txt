# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

############################################
# Set configuration parameters
############################################

set(PROXIES
    "com/testing/bt/s2s/bt_s2s_serviceinterface")

set(SKELETONS
    "com/testing/bt/s2s/bt_s2s_serviceinterface")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_S2S_ApplicationDesign.arxml"
    "${ARA_HEADER}/BT_S2S_ServiceInstanceManifest.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machine_FS1.arxml"
    "${ARA_HEADER}/S2SDeployment.arxml"
    "${ARA_HEADER}/SDEventGroupTimingConfig.arxml")

set(SWCL SWCL_1)

set(PROCS bt_s2s_app1_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
