# \copyright (c) 2019 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#

add_vrte_ut(dia_ConfigParserVrteJson_UT
    SOURCES_CPP
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_dmconfig/dia_ConfigParserVrteJson.cpp"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_HashCalculatorMock.cpp"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ConfigParserVrteJson_UT/dia_ConfigParserVrteJson_UT.cpp"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ConfigParserVrteJson_UT/mocks/dia_ConfigurationItemData.cpp"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
    INCLUDE_DIRS
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_ConfigParserVrteJson_UT/mocks"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_ukernel"
)

# Create the header(s)
flatbuffers_generate_headers(
    TARGET
        DmConfig_flatbuffer_headers_UT
    SCHEMAS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_dmconfig/DmConfig.fbs"
    OUTPUT_DIR
        "${CMAKE_CURRENT_BINARY_DIR}/flatbuffer"
)

target_link_libraries(dia_ConfigParserVrteJson_UT
    DmConfig_flatbuffer_headers_UT
)
