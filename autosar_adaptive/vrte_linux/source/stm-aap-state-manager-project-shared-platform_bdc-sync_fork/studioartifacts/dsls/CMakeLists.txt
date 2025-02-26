#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Set the variable where to find the DSLs for subdirectory builds
# Where to install DSL files
set(DSL_INSTALL_DIR src/stm-project/studioartifacts/dsls/${ARA_VERSION})

# Set in the parent scope as well to be passed to config file later.
set(DSL_INSTALL_DIR ${DSL_INSTALL_DIR} PARENT_SCOPE)

set(STM_PROJECT_DSLS ${CMAKE_CURRENT_SOURCE_DIR}/${ARA_VERSION}/STM.ecucfgdsl)

install(
   FILES ${STM_PROJECT_DSLS}
   DESTINATION ${DSL_INSTALL_DIR})

set(flatcfg_vrtefs_outdir ${CMAKE_CURRENT_BINARY_DIR}/flatcfg_vrtefs)
set(flatcfg_vrtefs_outputfiles ${flatcfg_vrtefs_outdir}/stm_flatcfg.fbs)

add_custom_command(VERBATIM
   OUTPUT ${flatcfg_vrtefs_outputfiles}
   COMMAND "${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}"
           flatbuffers
           -o   ${flatcfg_vrtefs_outdir}
           -dsl ${STM_PROJECT_DSLS}
   COMMAND ${CMAKE_COMMAND} -E touch_nocreate ${flatcfg_vrtefs_outputfiles}
   DEPENDS ${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}
   COMMENT "Generating flatcfg structure ${flatcfg_vrtefs_outputfiles}")

# Create the header(s)
flatbuffers_generate_headers(
   TARGET      stm_cfg_flatcfg_headers
   SCHEMAS     ${flatcfg_vrtefs_outputfiles}
   OUTPUT_DIR  "${CMAKE_CURRENT_BINARY_DIR}/flatcfg_flatc"
   FLAGS       "--vrte-extension"
)
