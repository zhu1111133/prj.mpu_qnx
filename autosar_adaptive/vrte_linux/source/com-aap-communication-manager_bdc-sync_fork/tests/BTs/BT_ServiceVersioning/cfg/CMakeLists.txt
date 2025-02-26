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
    "com/testing/bt/service_versioning/findbehaviorexactok"
    "com/testing/bt/service_versioning/findbehaviorminok"
    "com/testing/bt/service_versioning/findbehaviorotherminok"
    "com/testing/bt/service_versioning/minorallok"
    "com/testing/bt/service_versioning/instanceallok"
    "com/testing/bt/service_versioning/othermajordiffng"
    "com/testing/bt/service_versioning/findbehaviorexactng"
    "com/testing/bt/service_versioning/findbehaviorminng"
    "com/testing/bt/service_versioning/blacklistng")

set(SKELETONS
    "com/testing/bt/service_versioning/findbehaviorexactok"
    "com/testing/bt/service_versioning/findbehaviorminok"
    "com/testing/bt/service_versioning/minorallok"
    "com/testing/bt/service_versioning/instanceallok"
    "com/testing/bt/service_versioning/majordiffng"
    "com/testing/bt/service_versioning/findbehaviorexactng"
    "com/testing/bt/service_versioning/findbehaviorminng"
    "com/testing/bt/service_versioning/blacklistng")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/BT_ServiceVersioning_ServiceManifest.arxml"
    "${ARA_HEADER}/BT_ServiceVersioning_TransformationProps.arxml"
    "${ARA_HEADER}/Machine_BT_ServiceVersioning_FS1.arxml"
    "${ARA_HEADER}/Machine_BT_ServiceVersioning_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

comtest_add_test_controller_someip()

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
