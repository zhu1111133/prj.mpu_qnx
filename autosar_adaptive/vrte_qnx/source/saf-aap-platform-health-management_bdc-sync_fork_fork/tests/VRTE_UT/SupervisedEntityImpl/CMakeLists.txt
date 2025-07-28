#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

phm_ut(NAME SupervisedEntityImpl_UT
    SRC_FILE SupervisedEntityImpl_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/ara/phm/phmlib/SupervisedEntityImpl.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks_flatcfg
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/ipc
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    INCLUDES
        ${PROJECT_SOURCE_DIR}/_build/_gen
    )
