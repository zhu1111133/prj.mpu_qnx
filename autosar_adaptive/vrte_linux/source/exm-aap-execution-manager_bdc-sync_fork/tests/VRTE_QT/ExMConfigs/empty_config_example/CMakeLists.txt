# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by DENSO Corporation. All rights reserved.
# 
#  This file is property of DENSO Corporation. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  
#  The dummy configuration has:
#   - no AUTOSAR configuration
#   - no schedule policy nor priority to EXM
#   - no QNX security policy configuration
#   - no error hooks implementation
#
# =============================================================================

add_library (ExMConfig_empty_config SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

set_target_properties(ExMConfig_empty_config PROPERTIES OUTPUT_NAME "ExMConfig")

target_link_libraries(ExMConfig_empty_config EXM::LOG)

target_include_directories(ExMConfig_empty_config PRIVATE ./src/)
target_include_directories(ExMConfig_empty_config PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_empty_config PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_empty_config PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(ExMConfig_empty_config PRIVATE ${EM_APPL}/deliverables/src/log/inc)

install (TARGETS ExMConfig_empty_config DESTINATION exm-aap-execution-manager/lib/empty_config/ COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

add_dependencies(
    VRTE_QT ExMConfig_empty_config
)

