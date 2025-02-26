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
    "com/testing/bt/test_restart/bt_restart_serviceinterface")

set(SKELETONS
    "com/testing/bt/test_restart/bt_restart_serviceinterface")

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/ServiceDeployment/Restart_RequiredServiceInstance.arxml"
    "${ARA_HEADER}/ServiceDeployment/SDEventGroupTimingConfig.arxml"
    "${ARA_HEADER}/ServiceDeployment/Restart_ProvidedServiceInstance.arxml"
    "${ARA_HEADER}/ServiceDeployment/Restart_ServiceInterfaceDeployment.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App1_Process.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App2_Process.arxml"
    "${ARA_HEADER}/ApplicationDeployment/App3_Process.arxml"
    "${ARA_HEADER}/MachineConfig/Machine_FS2.arxml"
    "${ARA_HEADER}/MachineConfig/Machine_FS1.arxml"
    "${ARA_HEADER}/ApplicationDesign/ApplicationDesign.arxml"
    "${ARA_HEADER}/ApplicationDesign/App3_Executable.arxml"
    "${ARA_HEADER}/ApplicationDesign/App2_Executable.arxml"
    "${ARA_HEADER}/ApplicationDesign/App1_Executable.arxml")

comtest_add_test_controller_someip()

set(SWCL SWCL_1)

set(PROCS bt_restart_gtest bt_restart_app2 bt_restart_app3)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
