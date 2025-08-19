# @copyright 2019-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

add_vrte_ut(AraComConversationManager_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraComConversationManager_UT/AraComConversationManager_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComConversationManager.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraComConversationManager_UT/mocks/ara/diag/conversation.cpp"

    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraComConversationManager_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraComConversationManager_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
)
