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
    "com/bosch/vrte/com/it/e2emethod/ie2emethod"
    "com/bosch/vrte/com/it/e2e_method_void_input/ie2emethodvoidinput")

set(SKELETONS
    "com/bosch/vrte/com/it/e2emethod/ie2emethod"
    "com/bosch/vrte/com/it/e2e_method_void_input/ie2emethodvoidinput")

set(DSOMEIP_FILES_FS1
    "Machine_IT_E2EMethod_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "Machine_IT_E2EMethod_FS2_someip.json")

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/IT_E2EMethod_ServiceManifest.arxml"
    "${ARA_HEADER}/Machine_IT_E2EMethod_FS1.arxml"
    "${ARA_HEADER}/Machine_IT_E2EMethod_FS2.arxml"
    "${ARA_HEADER}/IT_E2EMethod_app1_VRTE_INT_ExecutionManifest.arxml"
    "${ARA_HEADER}/IT_E2EMethod_app3_FS1_1_main_test_exe_VRTE_INT_ExecutionManifest.arxml"
    "${ARA_HEADER}/IT_E2EMethod_app3_FS1_2_main_test_exe_VRTE_INT_ExecutionManifest.arxml"
    "${ARA_HEADER}/IT_E2EMethod_app3_FS2_1_main_test_exe_VRTE_INT_ExecutionManifest.arxml"
    "${ARA_HEADER}/IT_E2EMethod_app3_FS2_2_main_test_exe_VRTE_INT_ExecutionManifest.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

set(SWCL SWCL_1)

set(PROCS it_e2e_method_app1 it_e2e_method_app3_fs1_1_gtest it_e2e_method_app3_fs1_2_gtest it_e2e_method_app3_fs2_1_gtest it_e2e_method_app3_fs2_2_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()
