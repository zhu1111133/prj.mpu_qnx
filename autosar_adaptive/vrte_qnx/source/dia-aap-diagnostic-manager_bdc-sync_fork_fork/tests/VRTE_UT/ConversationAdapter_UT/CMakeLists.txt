# @copyright 2019-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

get_target_property (ucoreFsmPath dia_ukernel_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (engineFsmPath dia_coreplugin_engine_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (routinesFsmPath dia_coreplugin_routines_FSMFiles INCLUDE_DIRECTORIES)

add_vrte_ut(ConversationAdapter_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ConversationAdapter_UT/ConversationAdapter_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src/dia/vrteplugin/rbdiag/udsservices/ConversationAdapter.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_HashCalculatorMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_Logger.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_setContextForNamespaces.cpp"
    INCLUDE_DIRS
        "${ucoreFsmPath}"
        "${engineFsmPath}"
        "${routinesFsmPath}"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Engine/Conversation"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Engine/Security"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Engine/Session"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_ukernel"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)

# add deps to FSMFiles --> will generate header and source files
add_dependencies (ConversationAdapter_UT dia_ukernel_FSMFiles)
add_dependencies (ConversationAdapter_UT dia_coreplugin_engine_FSMFiles)
add_dependencies (ConversationAdapter_UT dia_coreplugin_routines_FSMFiles)