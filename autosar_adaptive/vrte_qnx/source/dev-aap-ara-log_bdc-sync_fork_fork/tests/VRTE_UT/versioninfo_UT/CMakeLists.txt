#============================================================================
# C O P Y R I G H T
#----------------------------------------------------------------------------
# (c) [2024] by ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#============================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})

log_ut(NAME ${NAME}
       SRC
           ${NAME}.cpp
           ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/VersionInfo_LibrbAralog.cpp
       INCLUDES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
       TEST_FILES
           ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/VersionInfo_LibrbAralog.cpp
)

# NOTE: If this value is changed, then the test expectation in versioninfo_UT also needs to be updated
target_compile_definitions(${NAME}
    PRIVATE
        LOG_SEMANTIC_VERSION=5.2.11
)
