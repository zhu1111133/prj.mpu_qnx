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
    ARXMLS
        "${ARA_HEADER}/CT_E2E_ExecutionManifest.arxml"
        "${ARA_HEADER}/CT_E2E_ServiceManifest.hadl"
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/S2SDeployment.arxml"
    GEN_SRC
        ${GEN_FOLDER}
)
