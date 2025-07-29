# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================
set(UT_NAME Daemon_ConfigParser_UT)

# @NOTE: For the case that return nullptr when calling GetTSYNCEcuCfg(), 
# test source "ConfigLoader.cpp" must be included directly in "Daemon_ConfigParser_UT.cpp".
# So, no need to add "ConfigLoader.cpp" to "SRC" list. Will be reverted if found another way.
tsync_ut(NAME ${UT_NAME}
    SRC
        ${UT_NAME}.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/daemon/TimeBaseConfiguration.cpp
    INCLUDES
        ${CMAKE_SOURCE_DIR}/src/ara/tsync
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/include
    )
