#=================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------
# Copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=================================================================================

phm_ut(NAME Global_UT
    SRC_FILE 
        Global_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ISupervision.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/phm/recoverynotification/recovery_action.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api/xaap/vrte/saf/recovery/supervision/recoveryaction_skeleton.cpp
    TESTED_FILES 
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/Global.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    INCLUDES
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    )
