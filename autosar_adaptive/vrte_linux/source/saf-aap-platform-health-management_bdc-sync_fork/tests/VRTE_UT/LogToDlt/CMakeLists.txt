#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

phm_ut(NAME LogToDlt_UT
    SRC_FILE LogToDlt_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/logging/Logging_LogToDlt.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/logging/Logging_ISafetyLogger.cpp
    INCLUDES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/logging
        ${log-framework-if_MOCK_INCLUDE_DIRS}
    )

# Logging to DLT is enabled
target_compile_definitions(LogToDlt_UT PRIVATE -DLOG_TYPE=2)
