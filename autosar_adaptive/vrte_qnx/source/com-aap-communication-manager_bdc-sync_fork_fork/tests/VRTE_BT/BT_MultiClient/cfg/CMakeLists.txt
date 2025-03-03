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
    "com/testing/bt/multiclient/iapp1notification")

set(SKELETONS
    "com/testing/bt/multiclient/iapp1notification")

set(DSOMEIP_FILES_FS1
    "Machine_BT_MultiClient_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "Machine_BT_MultiClient_FS2_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_MultiClient_ServiceManifest.arxml"
    "${ARA_HEADER}/BT_MultiClient_TransformationProps.arxml"
    "${ARA_HEADER}/Machine_BT_MultiClient_FS1.arxml"
    "${ARA_HEADER}/Machine_BT_MultiClient_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

set(SWCL SWCL_1)

set(PROCS bt_multiclient_app1_gtest bt_multiclient_app2_gtest bt_multiclient_app3_gtest bt_multiclient_app4_gtest bt_multiclient_app5_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
