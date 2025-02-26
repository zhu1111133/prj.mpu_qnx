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
    "com/testing/bt/testproxyinterface")

set(SKELETONS
    "com/testing/bt/testskeletoninterface")

set(ARXML_FILES
    "AP_SWCL.arxml"
    "BT_GW_Service_Manifest.arxml"
    "BT_GW_ServiceInterfaceDeployment.arxml"
    "ExecutionManifest.arxml"
    "Machine_FS1.arxml")

set(SWCL SWCL_1)

set(PROCS bt_gw_someip_mock_app1_gtest)

# ############################################
# # Call helper function for add & install
# ############################################
set(IPC_TEST "false")

setup_binary_test_gen()
