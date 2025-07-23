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

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    SKELETONS
        "com/testing/ct/e2e/testconfiginterface"
        "com/testing/ct/e2e/testconfiginterface2"
        "com/testing/ct/e2e/testinterface"
    PROXIES
        "com/testing/ct/e2e/testconfiginterface"
        "com/testing/ct/e2e/testconfiginterface2"
        "com/testing/ct/e2e/testinterface"
        "com/testing/ct/e2e/testconfignomethodsinterface"
    ARXMLS
        "${ARA_HEADER}/CT_E2E_ExecutionManifest.arxml"
        "${ARA_HEADER}/CT_E2E_ServiceManifest.hadl"
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/S2SDeployment.arxml"
        "${TEST_COMMON_ARXMLS}"
    GEN_SRC
        ${GEN_FOLDER}
)

add_vrte_com_proc_flatcfg_config(
    ${THIS_TEST_NAME}_client_flatcfg
    SWCL
        "SWCL_1"
    ARXMLS
        "${ARA_HEADER}/AP_SWCL.arxml"
        "${ARA_HEADER}/CT_E2E_ExecutionManifest.arxml"
        "${ARA_HEADER}/CT_E2E_ServiceManifest.hadl"
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/S2SDeployment.arxml"
        "${TEST_COMMON_ARXMLS}"
    PROCS
        "e2e_ct_app1"
        "e2e_ct_app2"
    GEN_DIR
        ${GEN_FOLDER}
)

install_flatbuffers(COM_TEST_CT ${GEN_FOLDER}/ ${INSTALL_FOLDER}/flatcfg)
