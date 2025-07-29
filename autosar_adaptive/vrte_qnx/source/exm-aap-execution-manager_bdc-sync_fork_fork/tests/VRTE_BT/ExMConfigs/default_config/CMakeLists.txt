
# ====================================================================================
#  C O P Y R I G H T
# ------------------------------------------------------------------------------------
#  © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# ====================================================================================
#  
#  The dummy configuration has:
#   - no AUTOSAR configuration
#   - no schedule policy nor priority to EXM
#   - no QNX security policy configuration
#   - no error hooks implementation
#
# =============================================================================

add_library (ExMConfig_default_config SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

set_target_properties(ExMConfig_default_config PROPERTIES OUTPUT_NAME "ExMConfig")

target_link_libraries(ExMConfig_default_config EXM::LOG)

target_include_directories(ExMConfig_default_config PRIVATE ./src/)
target_include_directories(ExMConfig_default_config PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_default_config PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_default_config PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(ExMConfig_default_config PRIVATE ${EM_APPL}/deliverables/src/log/inc)

install (TARGETS ExMConfig_default_config DESTINATION exm-aap-execution-manager/lib/default_config/ COMPONENT VRTE_BT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

add_dependencies(
    VRTE_BT ExMConfig_default_config
)

