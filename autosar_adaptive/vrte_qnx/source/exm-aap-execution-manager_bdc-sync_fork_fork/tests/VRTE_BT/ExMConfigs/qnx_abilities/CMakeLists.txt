
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# FIRST TEMPORARY CHECK (29.06.2023). Forcing to use the manual ExMConfig.so in order
# to use the SecurityPolicy. Using the EcuCfg will not work, since it is deprecated. This binary test
# should first be migrated to Flatbuffers in order to use again the ExMConfig_ecucfg.cpp

# if(${CONFIG_TYPE} STREQUAL "ECUCFG")
    set(EXM_CONFIG_SOURCE_FILE src/ExMConfig_ecucfg.cpp)
# endif()

add_library (ExMConfig_qnx_abilities SHARED
                src/ExMConfig.cpp
                ${EXM_CONFIG_SOURCE_FILE}
                src/ErrorHook.cpp
            )

add_dependencies(
    VRTE_BT ExMConfig_qnx_abilities
)

set_target_properties(ExMConfig_qnx_abilities PROPERTIES OUTPUT_NAME "ExMConfig")
target_link_libraries(ExMConfig_qnx_abilities
                      EXM::TEST_SECPOL_IMPL
                      EXM::UTILS)

target_include_directories(ExMConfig_qnx_abilities PRIVATE ./src/)
target_include_directories(ExMConfig_qnx_abilities PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_qnx_abilities PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_qnx_abilities PRIVATE ${EM_APPL}/deliverables/src/utils/inc)

install (TARGETS ExMConfig_qnx_abilities DESTINATION exm-aap-execution-manager/lib/qnx_abilities/ COMPONENT VRTE_BT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

add_subdirectory(secpol)
