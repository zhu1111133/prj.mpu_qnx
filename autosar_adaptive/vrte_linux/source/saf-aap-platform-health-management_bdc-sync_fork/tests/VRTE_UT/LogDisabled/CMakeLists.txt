#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

phm_ut(NAME LogDisabled_UT
    SRC_FILE LogDisabled_UT.cpp
    TESTED_FILES 
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/logging/Logging_ISafetyLogger.cpp
    INCLUDES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/logging
    )

# Logging is disabled.
target_compile_definitions(LogDisabled_UT PRIVATE -DLOG_TYPE=0)
