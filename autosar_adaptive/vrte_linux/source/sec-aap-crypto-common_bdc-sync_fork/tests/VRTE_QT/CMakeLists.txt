# generate seccfg keystore
execute_process(
  COMMAND
  ${CMAKE_SOURCE_DIR}/tools/bin/dn-keystore
  encode
  -o ${CMAKE_BINARY_DIR}/source/crypto_daemon/exe/keystore
  ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/config/seccfg/keystore.json
  RESULTS_VARIABLE KEYSTORE_GEN_RESULT
)
if (KEYSTORE_GEN_RESULT EQUAL "0")
  message(STATUS "Keystore generated succesfully")
else()
  message(FATAL_ERROR "Failed to generate keystore: ${KEYSTORE_GEN_RESULT}")
endif()

# generate the .bin file for crypto provider configuration from handwritten JSON file
# this is temporary workaround until the one generated from ARXML can be used
flatbuffers_generate_binary_files(
  TARGET gen_cp_mapping_for_qt
  SCHEMA ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/seccfg/seccfg_config_schema.fbs
  JSON_FILES ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/config/seccfg/crypto_provider_mappings.json
  OUTPUT_DIR ${CMAKE_BINARY_DIR}/source/crypto_daemon/exe/crypto_provider
  FLAGS --strict-json --root-type ara.crypto.daemon.config.seccfg.CryptoProviderMappings
)

# generate the .bin file for crypto provider configuration from ARXML
# this is used for now for a simple smoketest since "wolfssl" ispec needs to be supported for now for existing BTs
execute_process(
  COMMAND
  ${CMAKE_SOURCE_DIR}/tools/bin/dn-keystore
  gen-cp-map
  -o ${CMAKE_BINARY_DIR}/source/crypto_daemon/exe/cp_map_arxml/crypto_provider/crypto_provider_mappings.bin
  ${CMAKE_SOURCE_DIR}/tools/dn-keystore/internal/cmd/genCpMap/testdata
  RESULTS_VARIABLE CP_MAP_GEN_RESULT
)
if (CP_MAP_GEN_RESULT EQUAL "0")
  message(STATUS "CryptoProvider mapping generated succesfully")
else()
  message(FATAL_ERROR "Failed to generate CryptoProvider mapping: ${CP_MAP_GEN_RESULT}")
endif()

install(
  FILES ${CMAKE_BINARY_DIR}/source/crypto_daemon/exe/crypto_provider/crypto_provider_mappings.bin
  DESTINATION share/test/bin/crypto_provider
)

install(
  FILES ${CMAKE_BINARY_DIR}/source/crypto_daemon/exe/cp_map_arxml/crypto_provider/crypto_provider_mappings.bin
  DESTINATION share/test/bin/cp_map_arxml/crypto_provider
)

# install config files
install(
  DIRECTORY "${CMAKE_SOURCE_DIR}/tools/GenCertMaterialBin_RB/_gen/"
  DESTINATION share/test/bin/certstore
  FILES_MATCHING
  PATTERN "*.bin"
)

install(
  DIRECTORY ${CMAKE_BINARY_DIR}/source/crypto_daemon/exe/keystore
  DESTINATION share/test/bin/
)

add_subdirectory(QT_APP)
add_subdirectory(QT_TESTS_SPEC)
