
# =================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2024, by ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================

set(arxml_templates "${CMAKE_CURRENT_SOURCE_DIR}/test_configuration_templates")
file(GLOB_RECURSE arxml_templates_files "${arxml_templates}/*.arxml")

set(phm_static_arxml "${PROJECT_SOURCE_DIR}/studioartifacts/ar-21-11/arxml")
file(GLOB_RECURSE phm_static_arxml_files "${phm_static_arxml}/*.arxml")

set(gen_test_config_script "${CMAKE_CURRENT_SOURCE_DIR}/gen_test_configs.py")

list(APPEND all_dependent_files ${arxml_templates_files})
list(APPEND all_dependent_files ${phm_static_arxml_files})
list(APPEND all_dependent_files ${gen_test_config_script})

add_custom_command(
    COMMAND python3 ${gen_test_config_script} -i ${arxml_templates} --phm-arxmls-dir ${phm_static_arxml} -o ${CMAKE_CURRENT_SOURCE_DIR}/test_configuration
    COMMAND ${CMAKE_COMMAND} -E touch ${CMAKE_CURRENT_BINARY_DIR}/phm_m2m_testconfig_generation.stamp
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/phm_m2m_testconfig_generation.stamp
    DEPENDS ${all_dependent_files}
    COMMENT "Generating phm m2m test configurations"
    VERBATIM
)

add_custom_target(phm_m2m_testconfig_generation ALL
    DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/phm_m2m_testconfig_generation.stamp
)