# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2024 by ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================

add_library(tsync-cfg-model_AUTOSAR_config_4 INTERFACE)
add_dependencies(tsync-cfg-model_AUTOSAR_config_4 INTERFACE generate-tsync-flatcfg-hdr)
set_target_properties(tsync-cfg-model_AUTOSAR_config_4 PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(tsync-cfg-model_AUTOSAR_config_4 INTERFACE ${CMAKE_CURRENT_BINARY_DIR})

cfgs_generator(
    NAME
        ${E2E_TEST_APP_NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}
    MACHINE_NAME
        MachineAUTOSARconfig4
)
