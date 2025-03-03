#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017-22 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required (VERSION 3.3)

project(dia_vrte_flatcfg)

set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_FLATCFG rb-dm-flatcfg CACHE INTERNAL "")

add_library(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_FLATCFG}
    SHARED
        "src/dia/vrte/flatcfg/dia_ConfigParserVrteFlatCfg.cpp"
        "src/dia/vrte/flatcfg/VersionInfo_LibrbDmFlatCfg.cpp")

# Our own headers
target_include_directories(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_FLATCFG}
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

# Treat warnings as errors
target_compile_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_FLATCFG}
    PRIVATE
        "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

# Dependencies
###############

target_link_libraries(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_FLATCFG}
    PRIVATE
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
)

# Generate flatbuffer header
############################

find_package(Flatbuffers REQUIRED)
find_package(flatcfg-lib REQUIRED)
find_package(VrteFsProcessorCli REQUIRED)

set(flatcfg_gen_outdir   "${CMAKE_CURRENT_BINARY_DIR}/_gen_flatcfg")
set(aradiagd_dsl       "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/etc/${ARA_VERSION}/ARADIAGD.ecucfgdsl")
set(flatcfg_output_files "${flatcfg_gen_outdir}/aradiagd_flatcfg.fbs")

add_custom_command(
    VERBATIM
    OUTPUT  ${flatcfg_output_files}
    COMMAND "${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}"
            flatbuffers
            -o   "${flatcfg_gen_outdir}"
            -dsl "${aradiagd_dsl}"
    COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${flatcfg_output_files}
    DEPENDS "${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}" "${aradiagd_dsl}"
    COMMENT "Generating flatcfg structure ${flatcfg_output_files}"
)

set(flatcfg_flatc_outdir "${CMAKE_CURRENT_BINARY_DIR}/_gen_flatcfg")

# Create the header(s)
flatbuffers_generate_headers(
    TARGET
        aradiagd_flatcfg_headers
    SCHEMAS
        ${flatcfg_output_files}
    OUTPUT_DIR
        "${flatcfg_flatc_outdir}"
    FLAGS
        "--vrte-extension"
)

target_link_libraries(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_FLATCFG}
    PUBLIC
        aradiagd_flatcfg_headers
        "$<BUILD_INTERFACE:${flatcfg-lib_LIBRARIES}>"
)

# Install
##########

install(
    TARGETS ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_FLATCFG}
    LIBRARY DESTINATION ${REPONAME}/lib
    COMPONENT plugin.runtime
)

install(
    FILES "${flatcfg_gen_outdir}/aradiagd_flatcfg.fbs"
    DESTINATION ${REPONAME}/etc
    COMPONENT daemon.runtime
)
