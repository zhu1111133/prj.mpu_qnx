# @copyright 2017-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)

project(dia_vrte_flatcfg)

add_library(rb-dm-flatcfg
    "src/dia/vrte/flatcfg/dia_ConfigParserVrteFlatCfg.cpp"
    "src/dia/vrte/flatcfg/VersionInfo_LibrbDmFlatCfg.cpp"
)

# Our own headers
target_include_directories(rb-dm-flatcfg
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

# Treat warnings as errors
#target_compile_options(rb-dm-flatcfg
#    PRIVATE
#        "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
#)

# Dependencies
###############

target_link_libraries(rb-dm-flatcfg
    PRIVATE
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
        rb-dm-dem-vrte
)

target_include_directories(rb-dm-flatcfg
    PUBLIC
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src"
)

coverage_ctc_instrument_target(rb-dm-flatcfg)

# Generate flatbuffer header
############################
include(vrteb_fs_cli)

vrteb_generate_flatcfg(
    FLATCFG_LIB
        aradiagd_flatcfg_headers
    OUTDIR
        ${CMAKE_CURRENT_BINARY_DIR}/_gen_flatcfg
    DSL
        ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/etc/${ARA_VERSION}/ARADIAGD.ecucfgdsl
    TOOL_CMD_OPTIONS
        "--scoped-enums"
    VERBOSE
    GENERATE_CPP
        TRUE
)

target_link_libraries(rb-dm-flatcfg
    PUBLIC
        aradiagd_flatcfg_headers
        "$<BUILD_INTERFACE:${flatcfg-lib_LIBRARIES}>"
)

# Install
##########

install(
    TARGETS rb-dm-flatcfg
    LIBRARY DESTINATION ${REPONAME}/lib
    COMPONENT plugin.runtime
)
