#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

############################################
# Set configuration parameters
############################################

set(PROXIES
    "com/testing/bt/methods/imethods")

set(SKELETONS
    "com/testing/bt/methods/imethods")

set(DSOMEIP_FILES_FS1
    "Machine_BT_Method_FS1_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_Method_ServiceManifest.arxml"
    "${ARA_HEADER}/BT_Method_app1_ExecutionManifest.arxml"
    "${ARA_HEADER}/Machine_BT_Method_FS1.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

set(SWCL SWCL_1)

set(PROCS bt_methods_scapy_app1_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
