#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

phm_ut(NAME Local_UT
    SRC_FILE Local_UT.cpp
    TESTED_FILES 
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/Local.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ISupervision.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ICheckpointSupervision.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    )
