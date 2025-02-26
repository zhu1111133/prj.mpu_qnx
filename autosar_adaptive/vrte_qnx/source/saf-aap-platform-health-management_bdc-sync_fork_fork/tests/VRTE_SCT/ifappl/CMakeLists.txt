#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================


phm_sct(NAME InterfaceApplication_SCT
    SRC_FILES InterfaceApplication_SCT.cpp
    INCLUDES
        ${log-framework-if_MOCK_INCLUDE_DIRS}
    LINKS
        vrte::log-framework-if
        ifappl
        ifexm
        ipc
        timers
        logging
        recovery_action_api
        supervision
)
if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    phm_sct(NAME InterfaceApplication_ACL_SCT
    SRC_FILES InterfaceApplication_ACL_SCT.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log/ara/log
    LINKS
        vrte::log-framework-if
        vrte::pipc_sa
        acl # Linux only
        ifappl
        ifexm
        ipc
        timers
        recovery_action_api
        supervision
    )
else()
    phm_sct(NAME InterfaceApplication_ACL_SCT
    SRC_FILES InterfaceApplication_ACL_SCT.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log/ara/log
    LINKS
        vrte::log-framework-if
        vrte::pipc_sa
        ifappl
        ifexm
        ipc
        timers
        recovery_action_api
        supervision
    )
endif()


