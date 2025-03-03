#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

phm_ut(NAME LogToConsole_UT
    SRC_FILE LogToConsole_UT.cpp
    TESTED_FILES 
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/logging/Logging_LogToConsole.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/logging/Logging_ISafetyLogger.cpp
    INCLUDES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/logging
    )

# Logging to Console is enabled.
target_compile_definitions(LogToConsole_UT PRIVATE -DLOG_TYPE=1)
