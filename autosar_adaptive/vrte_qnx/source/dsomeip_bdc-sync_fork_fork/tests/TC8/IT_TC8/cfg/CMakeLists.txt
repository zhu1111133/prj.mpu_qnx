#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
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
    "com/bosch/vrte/com/it/tc8/dutclient"
    "com/bosch/vrte/com/it/tc8/dutserverff00"
    "com/bosch/vrte/com/it/tc8/dutserverff01"
    "com/bosch/vrte/com/it/tc8/dutserverff02"
    "com/bosch/vrte/com/it/tc8/dutserverff10"
    "com/bosch/vrte/com/it/tc8/dutserverfff0")

set(SKELETONS
    "com/bosch/vrte/com/it/tc8/dutclient"
    "com/bosch/vrte/com/it/tc8/dutserverff00"
    "com/bosch/vrte/com/it/tc8/dutserverff01"
    "com/bosch/vrte/com/it/tc8/dutserverff02"
    "com/bosch/vrte/com/it/tc8/dutserverff10"
    "com/bosch/vrte/com/it/tc8/dutserverfff0")

set(DSOMEIP_FILES_FS1
    "Machine_IT_TC8_FS1_someip.json"
    )

set(DSOMEIP_FILES_FS2
    "Machine_IT_TC8_FS2_someip.json")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/IT_TC8_ServiceManifest.arxml"
    "${ARA_HEADER}/IT_TC8_TransformationProps_32.arxml"
    "${ARA_HEADER}/Machine_IT_TC8_FS1.arxml"
    "${ARA_HEADER}/Machine_IT_TC8_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
    "${ARA_HEADER}/IT_TC8_app1_ExecutionManifest.arxml"
    "${ARA_HEADER}/IT_TC8_app2_ExecutionManifest.arxml")


############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
