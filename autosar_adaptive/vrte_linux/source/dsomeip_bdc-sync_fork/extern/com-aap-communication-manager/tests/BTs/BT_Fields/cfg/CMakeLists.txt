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
    "com/testing/bt/field/notification/ifieldtestdefault"
    "com/testing/bt/field/notification/ifieldtestpoll"
    "com/testing/bt/field/notification/ifieldtestsinglethread"
)

set(SKELETONS
    "com/testing/bt/field/notification/ifieldtestdefault"
    "com/testing/bt/field/notification/ifieldtestpoll"
    "com/testing/bt/field/notification/ifieldtestsinglethread"
)

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json"
)

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json"
)

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/BT_Fields_ServiceManifest.arxml"
    "${ARA_HEADER}/TransformationProps.arxml"
    "${ARA_HEADER}/Machine_FS1.arxml"
    "${ARA_HEADER}/Machine_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
)

comtest_add_test_controller_someip()

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
