# \copyright (c) 2024 ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
get_target_property (ucoreFsmPath dia_ukernel_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (engineFsmPath dia_coreplugin_engine_FSMFiles INCLUDE_DIRECTORIES)
get_target_property (routinesFsmPath dia_coreplugin_routines_FSMFiles INCLUDE_DIRECTORIES)

add_vrte_ut(dia_VrtePluginExtendedUdsServices_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_extended_udsservices/src/dia_VrtePluginExtendedUdsServices.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_VrtePluginExtendedUdsServices_UT/dia_VrtePluginExtendedUdsServices_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_ObjectWithUIDMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_HashCalculatorMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_Logger.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_PluginMock.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_VrtePluginExtendedUdsServices_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_ukernel"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_extended_udsservices"
)
