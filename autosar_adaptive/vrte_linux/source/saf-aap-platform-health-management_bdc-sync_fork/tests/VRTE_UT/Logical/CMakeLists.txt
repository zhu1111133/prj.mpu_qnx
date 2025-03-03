#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

phm_ut(NAME Logical_UT
    SRC_FILE Logical_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/Logical.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ICheckpointSupervision.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ISupervision.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    )
