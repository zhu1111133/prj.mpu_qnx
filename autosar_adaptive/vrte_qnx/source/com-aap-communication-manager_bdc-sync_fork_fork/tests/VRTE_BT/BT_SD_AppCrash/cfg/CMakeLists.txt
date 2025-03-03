#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

set(PROXIES
    "com/testing/bt/ipc/testmethods")

set(SKELETONS
    "com/testing/bt/ipc/testmethods")

set(ARXML_FILES
    "${ARA_HEADER}/BT_SD_AppCrash_Manifest.hadl")


############################################
# Call helper function for add & install
############################################
set(IPC_TEST "true")

setup_binary_test_gen()
