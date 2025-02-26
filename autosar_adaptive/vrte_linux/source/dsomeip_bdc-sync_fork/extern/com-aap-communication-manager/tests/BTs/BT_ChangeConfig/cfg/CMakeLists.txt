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
    "com/testing/bt/test_changeconfig/bt_changeconfig_serviceinterface")

set(SKELETONS
    "com/testing/bt/test_changeconfig/bt_changeconfig_serviceinterface")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/ServiceDeployment/ProvidedServiceInstance.arxml"
    "${ARA_HEADER}/ServiceDeployment/RequiredServiceInstance.arxml"
    "${ARA_HEADER}/ServiceDeployment/SDEventGroupTimingConfig.arxml"
    "${ARA_HEADER}/ServiceDeployment/ServiceInterfaceDeployment.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App1_Process.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App1_ProcessToMachineMapping.arxml"
    "${ARA_HEADER}/MachineConfig/Machine_FS1.arxml"
    "${ARA_HEADER}/ApplicationDesign/ApplicationDesign.arxml"
    "${ARA_HEADER}/ApplicationDesign/App1_Executable.arxml")

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
