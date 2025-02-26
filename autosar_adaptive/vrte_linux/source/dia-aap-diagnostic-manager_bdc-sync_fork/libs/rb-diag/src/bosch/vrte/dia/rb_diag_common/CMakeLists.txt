#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(RB_DIAG_COMMON_OBJ_LIB "rb-diag-common-obj" CACHE INTERNAL "")

# rb_diag_common object library
add_library(${RB_DIAG_COMMON_OBJ_LIB} OBJECT
    "FlatCfgFactory.cpp"
    "FlatCfgFactory.h"
    "Logger.cpp"
    "Logger.h"
)

find_package(Flatbuffers REQUIRED)
find_package(flatcfg-lib REQUIRED)
find_package(VrteFsProcessorCli REQUIRED)

# generate flatbuffer header file
set(flatcfg_vrtefs_outdir "${CMAKE_CURRENT_BINARY_DIR}/flatcfg_vrtefs")
set(libaradiag_dsl "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/etc/${ARA_VERSION}/LIBARADIAG.ecucfgdsl")
set(flatcfg_vrtefs_outputfiles "${flatcfg_vrtefs_outdir}/libaradiag_flatcfg.fbs")
add_custom_command(
    VERBATIM
    OUTPUT ${flatcfg_vrtefs_outputfiles}
    COMMAND "${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}"
            flatbuffers
            -o   "${flatcfg_vrtefs_outdir}"
            -dsl "${libaradiag_dsl}"
    COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${flatcfg_vrtefs_outputfiles}
    DEPENDS "${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}" "${libaradiag_dsl}"
    COMMENT "Generating flatcfg structure ${flatcfg_vrtefs_outputfiles}"
)

set(flatcfg_flatc_outdir "${CMAKE_CURRENT_BINARY_DIR}/flatcfg_flatc")

# Create the header(s)
flatbuffers_generate_headers(
    TARGET
        libaradiag_flatcfg_headers
    SCHEMAS
        ${flatcfg_vrtefs_outputfiles}
    OUTPUT_DIR
        "${flatcfg_flatc_outdir}"
    FLAGS
        "--vrte-extension"
)

target_link_libraries(${RB_DIAG_COMMON_OBJ_LIB}
    PUBLIC
        libaradiag_flatcfg_headers
        "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_LIBRARIES}>"
        "$<BUILD_INTERFACE:${flatcfg-lib_LIBRARIES}>"
)

target_include_directories(${RB_DIAG_COMMON_OBJ_LIB}
    PUBLIC
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>"
        "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_INCLUDE_DIRS}>"
)

# Make code relocatable so it can be used in shared library
set_target_properties(${RB_DIAG_COMMON_OBJ_LIB} PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
