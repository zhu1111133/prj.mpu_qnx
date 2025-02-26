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
    "com/testing/bt/serializer/testprimitivedata"
    "com/testing/bt/serializer/teststringdata"
    "com/testing/bt/serializer/testarraydata"
    "com/testing/bt/serializer/testenumdata"
    "com/testing/bt/serializer/testvariantdata"
    "com/testing/bt/serializer/testvectordata"
    "com/testing/bt/serializer/teststructdata")

set(SKELETONS
    "com/testing/bt/serializer/testprimitivedata"
    "com/testing/bt/serializer/teststringdata"
    "com/testing/bt/serializer/testarraydata"
    "com/testing/bt/serializer/testenumdata"
    "com/testing/bt/serializer/testvariantdata"
    "com/testing/bt/serializer/testvectordata"
    "com/testing/bt/serializer/teststructdata")

set(DSOMEIP_FILES_FS1
    "Machine_IT_Serializer_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "Machine_IT_Serializer_FS2_someip.json")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/BT_Serializer_ServiceManifest.arxml"
    "${ARA_HEADER}/BT_Serializer_TransformationProps.arxml"
    "${ARA_HEADER}/Machine_IT_Serializer_FS1.arxml"
    "${ARA_HEADER}/Machine_IT_Serializer_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
