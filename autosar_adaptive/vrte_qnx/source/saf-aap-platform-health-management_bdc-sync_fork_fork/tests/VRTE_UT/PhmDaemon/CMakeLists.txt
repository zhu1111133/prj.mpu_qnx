# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =============================================================================

phm_ut(NAME PhmDaemon_UT
    SRC_FILE PhmDaemon_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/daemon/PhmDaemon.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/daemon/VersionInfo_RbPhmd.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks_flatcfg
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/ipc
    INCLUDES
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api
)
