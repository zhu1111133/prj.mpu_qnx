find_package(log-cfg-adaptor CONFIG REQUIRED)

# generate LOG configuration
vrteb_generate_flatcfg(
  FLATCFG_LIB
  flatcfg-gen-log

  OUTDIR
  ${CMAKE_BINARY_DIR}/flatcfg/log

  DSL
  ${LOG_CFG_ADAPTOR_SWCL_DSL}

  ARXML
  ${CMAKE_CURRENT_SOURCE_DIR}/Example_SWCL.arxml
  ${CMAKE_CURRENT_SOURCE_DIR}/generic_process_ExecutionManifest.arxml
  ${CMAKE_CURRENT_SOURCE_DIR}/Machine_FS1.arxml

  VERBOSE
  GENERATE_CPP TRUE
)

# add target which is built by default
add_custom_target(flatcfg-gen-log_all ALL)
add_dependencies(flatcfg-gen-log_all flatcfg-gen-log)

# install only the app's flatcfg bin
install(
  FILES ${CMAKE_BINARY_DIR}/flatcfg/log/flatc/log_generic_process__SWCL_flatcfg.bin
  DESTINATION share/test/bin/flatcfgdata/
)
