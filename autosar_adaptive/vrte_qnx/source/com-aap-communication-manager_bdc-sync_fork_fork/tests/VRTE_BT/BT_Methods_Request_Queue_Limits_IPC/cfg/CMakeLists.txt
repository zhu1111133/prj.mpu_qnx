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
    "com/testing/bt/methodsrequestqueuelimitsipc/imethodapp")

set(SKELETONS
    "com/testing/bt/methodsrequestqueuelimitsipc/imethodapp")

set(ARXML_FILES
    "${ARA_HEADER}/BT_Methods_Request_Queue_Limits_IPC_ServiceManifest.hadl"
    # "${ARA_HEADER}/AP_SWCL.arxml"
    # "${ARA_HEADER}/BT_methodsrequestqueuelimitsipc_ServiceInstanceManifest.arxml"
    # "${ARA_HEADER}/Machine_FS1.arxml"
    # "${ARA_HEADER}/Machine_FS2.arxml"
)

# set(SWCL SWCL_1)

# set(PROCS bt_methodcounter_app1_gtest bt_methodcounter_app3)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "true")

comtest_add_test_controller_ipc()

setup_binary_test_gen()
