
set(STM_PROJECT_DSLS ${CMAKE_CURRENT_SOURCE_DIR}/${ECU_CFG_DSL_ARA_VERSION}/STM.ecucfgdsl)

set(flatcfg_vrtefs_outdir ${STM_GEN_DIR}/flatcfg_vrtefs)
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
   OUTPUT_DIR  "${STM_GEN_DIR}/flatcfg_flatc"
   FLAGS       "--vrte-extension"
)
