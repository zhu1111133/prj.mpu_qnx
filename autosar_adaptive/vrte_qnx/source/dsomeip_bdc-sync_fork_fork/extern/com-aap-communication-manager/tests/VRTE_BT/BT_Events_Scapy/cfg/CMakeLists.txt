#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2024 by DENSO CORPORATION and Robert Bosch GmbH/ETAS GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH/ETAS GmbH.
# Any unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

############################################
# Set configuration parameters
############################################

set(PROXIES
    "com/testing/bt/events_scapy/iappeventprofilecheckstatus")

set(SKELETONS
    "com/testing/bt/events_scapy/iappeventprofilecheckstatus")

set(DSOMEIP_FILES_FS1
    "Machine_BT_Events_Scapy_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "Machine_BT_Events_Scapy_FS2_someip.json")


set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_Events_Scapy_ServiceManifest.arxml"
    "${ARA_HEADER}/BT_Events_Scapy_TransformationProps.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machine_BT_Events_Scapy_FS1.arxml"
    "${ARA_HEADER}/Machine_BT_Events_Scapy_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

set(SWCL SWCL_1)

set(PROCS bt_events_scapy_app1_gtest bt_events_scapy_app2_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
