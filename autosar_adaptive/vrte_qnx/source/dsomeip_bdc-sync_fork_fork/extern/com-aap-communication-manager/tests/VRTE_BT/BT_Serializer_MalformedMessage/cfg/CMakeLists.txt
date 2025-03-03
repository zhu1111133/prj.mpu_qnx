# =================================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------------------
# @copyright (c) 2022-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its
# contents to others without express authorization is prohibited. Offenders will be held liable for
# the payment of damages. All rights reserved in the event of the grant of a patent, utility model
# or design.
# =================================================================================================

############################################
# Set configuration parameters
############################################

set(PROXIES
    "com/testing/bt/serializer_malformed/iappmalformedmessage")

set(SKELETONS
    "com/testing/bt/serializer_malformed/iappmalformedmessage")

set(DSOMEIP_FILES_FS1
    "Machine_BT_Serializer_FS1_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_Serializer_ServiceManifest.hadl"
    "${ARA_HEADER}/BT_Serializer_TransformationProps.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/Machine_BT_Serializer_FS1.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

set(SWCL SWCL_1)

set(PROCS bt_serializer_malformedmessage_app1_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
