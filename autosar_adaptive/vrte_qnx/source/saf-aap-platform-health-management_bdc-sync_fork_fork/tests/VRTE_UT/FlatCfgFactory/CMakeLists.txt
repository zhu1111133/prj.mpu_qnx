# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

phm_ut(NAME FlatCfgFactory_UT
    SRC_FILE FlatCfgFactory_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/factory/FlatCfgFactory.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks_flatcfg
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/ipc
    INCLUDES
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api
)
