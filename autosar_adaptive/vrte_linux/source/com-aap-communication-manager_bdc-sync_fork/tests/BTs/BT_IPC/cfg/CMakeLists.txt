# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

set(PROXIES
    "com/testing/bt/ipc/testuint8notification"
    "com/testing/bt/ipc/teststringnotification"
    "com/testing/bt/ipc/testmethods"
    "com/testing/bt/ipc/testfields")

set(SKELETONS
    "com/testing/bt/ipc/testuint8notification"
    "com/testing/bt/ipc/teststringnotification"
    "com/testing/bt/ipc/testmethods"
    "com/testing/bt/ipc/testfields")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/BT_IPC_Service_Manifest.arxml")


############################################
# Call helper function for add & install
############################################
set(IPC_TEST "true")

comtest_add_test_controller_ipc()

setup_int_test_gen()
