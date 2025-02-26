# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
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
    "com/testing/bt/arapipcdaemonlimits/imethodapp")

set(SKELETONS
    "com/testing/bt/arapipcdaemonlimits/imethodapp")
   
set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/BT_AraPipcDaemonLimits_ServiceManifest.hadl"
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_AraPipcDaemonLimits_ServiceInstanceManifest.arxml"
    "${ARA_HEADER}/Machine_FS1.arxml"
    "${ARA_HEADER}/Machine_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

comtest_add_test_controller_someip()

set(SWCL SWCL_1)

set(PROCS bt_arapipcdaemonlimits_app1_gtest bt_arapipcdaemonlimits_app2_gtest bt_arapipcdaemonlimits_app3 bt_arapipcdaemonlimits_app4_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
