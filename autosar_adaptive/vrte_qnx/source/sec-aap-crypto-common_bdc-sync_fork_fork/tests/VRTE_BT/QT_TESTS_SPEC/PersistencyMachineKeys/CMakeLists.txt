
####flatcfg.bin and header generation using vrteb

file(GLOB ARXML_FILES_FLATCFG_PER ${CMAKE_CURRENT_SOURCE_DIR}/arxml/*.arxml)

##generate flatcfg header and bin
vrteb_generate_flatcfg(
  FLATCFG_LIB flatcfg-gen-crypto-per
  OUTDIR ${CMAKE_BINARY_DIR}/flatcfg/per
  ARXML ${ARXML_FILES_FLATCFG_PER}
  DSL ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/CRYPTO.ecucfgdsl
  VERBOSE
  GENERATE_CPP TRUE
  GENERATE_BIN TRUE
)

# add target which is built by default
add_custom_target(flatcfg-gen-crypto-per-all ALL)
add_dependencies(flatcfg-gen-crypto-per-all flatcfg-gen-crypto-per)

install(
  FILES ${CMAKE_BINARY_DIR}/flatcfg/per/flatc/crypto__PerTest_SWCL_flatcfg.bin
  DESTINATION share/test/bin/
)
