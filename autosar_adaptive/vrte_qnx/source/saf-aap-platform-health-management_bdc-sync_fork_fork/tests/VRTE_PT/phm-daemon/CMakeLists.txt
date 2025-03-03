# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  \copyright (c) 2024 ETAS GmbH. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

cmake_minimum_required(VERSION 3.8.2)
project(phm-daemon-test_PT)

set(CMAKE_BUILD_TYPE "RelWithDebInfo" CACHE STRING "Build type: RelWithDebInfo" FORCE)

find_package(ara-phm-daemon CONFIG REQUIRED)

# Copy static arxml files from phm-daemon package and project ARXMLs to the input folder
set(arxml_dir ${CMAKE_CURRENT_BINARY_DIR}/arxml)
file(COPY ${ARA_PHM_ARXML_DIR}/ DESTINATION ${arxml_dir})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/config/ DESTINATION ${arxml_dir})

set(out_dir "${arxml_dir}/m2m_gen")
file(GLOB_RECURSE arxml_files "${arxml_dir}/*.arxml")
add_custom_command(
    OUTPUT
        ${out_dir}/Cfgara-phm-design.arxml
        ${out_dir}/Cfgara-phm-deployment-PlatformSwcl-Machine.arxml
    COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs
        -d -b ${arxml_dir}
        -fp **.arxml 
        modelupdate
        -j ${ARA_PHM_COMMUNICATION_DEPLOYMENT_GENERATOR}
        -o ${out_dir}
    DEPENDS ${arxml_dir}
    COMMENT "Executing PHM M2M"
    VERBATIM
)

add_custom_target(
    phm_m2m_gen_arxml ALL
    DEPENDS 
        ${out_dir}/Cfgara-phm-design.arxml
        ${out_dir}/Cfgara-phm-deployment-PlatformSwcl-Machine.arxml
)

install(
    FILES
        ${out_dir}/Cfgara-phm-design.arxml
        ${out_dir}/Cfgara-phm-deployment-PlatformSwcl-Machine.arxml
    DESTINATION .
)
