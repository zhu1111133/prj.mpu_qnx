#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=============================================================================

phm_ut(NAME PhmDaemonCmdLineParser_UT
    SRC_FILE PhmDaemonCmdLineParser_UT.cpp
    TESTED_FILES 
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/daemon/PhmDaemonCmdLineParser.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/daemon/VersionInfo_RbPhmd.cpp
    )
