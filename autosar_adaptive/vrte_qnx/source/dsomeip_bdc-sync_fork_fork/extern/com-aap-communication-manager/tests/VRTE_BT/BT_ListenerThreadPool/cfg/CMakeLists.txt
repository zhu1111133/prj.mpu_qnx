# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

set(PROXIES
    "com/testing/bt/listenerthread_pool/bt_threadpool_serviceinterface")

set(SKELETONS
    "com/testing/bt/listenerthread_pool/bt_threadpool_serviceinterface")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json"
    )

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_ListenerThreadPool_ServiceManifest.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machine_FS1.arxml")

set(SWCL SWCL_1)

set(PROCS bt_listenerthreadpool_gtest bt_listenerthreadpool_app3)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
