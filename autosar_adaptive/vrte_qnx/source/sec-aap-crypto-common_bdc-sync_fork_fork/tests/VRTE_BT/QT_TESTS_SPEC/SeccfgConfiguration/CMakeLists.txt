add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_AraCom

  SOURCES
  AraCom.cpp

  PROCESS_IDENTIFIER
  CryptoQTProcess
)

add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_KeyManager

  SOURCES
  KeyManager.cpp

  PROCESS_IDENTIFIER
  KeyManagerProcess
)

add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_ExampleAppProcess1

  SOURCES
  ExampleAppProcess1.cpp

  PROCESS_IDENTIFIER
  ExampleAppProcess1
)

add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_ExampleAppProcess2

  SOURCES
  ExampleAppProcess2.cpp

  PROCESS_IDENTIFIER
  ExampleAppProcess2
)

set(CONFIG_DIR ${CMAKE_CURRENT_BINARY_DIR}/config)
set(CONFIG_GEN_DIR ${CONFIG_DIR}/gen)
set(CONFIG_GEN_CP_DIR ${CONFIG_GEN_DIR}/crypto_provider)
set(CONFIG_GEN_KS_DIR ${CONFIG_GEN_DIR}/keystore)
set(CONFIG_DEST_DIR ${CONFIG_DIR}/dest)

add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_DefaultCryptoProvider

  SOURCES
  DefaultCryptoProvider.cpp

  # provide a dummy path to config dir
  DAEMON_ARGS
  "-c /tmp/foo/bar"
)

add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_MissingCryptoProviderMappings

  SOURCES
  MissingCryptoProviderMappings.cpp

  DAEMON_ARGS
  "-c ${CONFIG_DEST_DIR}/MissingCryptoProviderMappings"
)

add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_CorruptCryptoProviderMappings

  SOURCES
  CorruptCryptoProviderMappings.cpp

  DAEMON_ARGS
  "-c ${CONFIG_DEST_DIR}/CorruptCryptoProviderMappings"
)

add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_MissingKeystore

  SOURCES
  MissingKeystore.cpp

  DAEMON_ARGS
  "-c ${CONFIG_DEST_DIR}/MissingKeystore"
)

add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_MissingKeyslot

  SOURCES
  MissingKeyslot.cpp

  DAEMON_ARGS
  "-c ${CONFIG_DEST_DIR}/MissingKeyslot"
)

add_crypto_qt(
  TARGET
  qt_SeccfgConfiguration_CorruptKeyslot

  SOURCES
  CorruptKeyslot.cpp

  DAEMON_ARGS
  "-c ${CONFIG_DEST_DIR}/CorruptKeyslot"
)

# generate configuration: keystore
execute_process(
  COMMAND
  ${CMAKE_SOURCE_DIR}/tools/bin/dn-keystore
  encode
  -o=${CONFIG_GEN_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/keystore.json

  RESULTS_VARIABLE GEN_KEYSTORE_RESULT
)
if(NOT GEN_KEYSTORE_RESULT EQUAL "0")
  message(FATAL_ERROR "Failed to generate keystore")
endif()

# generate configuration: crypto provider
execute_process(
  COMMAND
  ${CMAKE_SOURCE_DIR}/tools/bin/dn-keystore
  gen-cp-map
  -o=${CONFIG_GEN_DIR}
  ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/CryptoQtManifest/Manifest

  RESULTS_VARIABLE GEN_CP_MAP_RESULT
)
if(NOT GEN_CP_MAP_RESULT EQUAL "0")
  message(FATAL_ERROR "Failed to generate crypto provider config")
endif()

# create config files needed by tests

# missing crypto provider mappings(empty directory)
file(MAKE_DIRECTORY ${CONFIG_DEST_DIR}/MissingCryptoProviderMappings)
file(TOUCH ${CONFIG_DEST_DIR}/MissingCryptoProviderMappings/empty.txt)

# corrupt crypto provider mappings(truncate file)
file(
  READ
  ${CONFIG_GEN_CP_DIR}/crypto_provider_mappings.bin
  CP_MAP_CONTENT
  LIMIT 10
)
file(
  MAKE_DIRECTORY
  ${CONFIG_DEST_DIR}/CorruptCryptoProviderMappings/crypto_provider/
)
file(
  WRITE
  ${CONFIG_DEST_DIR}/CorruptCryptoProviderMappings/crypto_provider/crypto_provider_mappings.bin
  ${CP_MAP_CONTENT}
)

# filename for KeySlot with ispec=CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_keyslot
set(KEYSLOT_FILENAME "ro/db65d4caecf80eb1212c0c1b5ca54263e594efcfa7b518ffce949f36837e7128")

# missing keystore(empty directory)
file(MAKE_DIRECTORY ${CONFIG_DEST_DIR}/MissingKeystore)
file(TOUCH ${CONFIG_DEST_DIR}/MissingKeystore/empty.txt)

# missing keyslot(delete keyslot file)
FILE(
  COPY ${CONFIG_GEN_KS_DIR}
  DESTINATION ${CONFIG_DEST_DIR}/MissingKeyslot/
)
FILE(
  REMOVE
  ${CONFIG_DEST_DIR}/MissingKeyslot/keystore/${KEYSLOT_FILENAME}
)

# currupt keyslot(truncate keyslot file)
FILE(
  COPY ${CONFIG_GEN_KS_DIR}
  DESTINATION ${CONFIG_DEST_DIR}/CorruptKeyslot/
)
file(
  READ
  ${CONFIG_DEST_DIR}/CorruptKeyslot/keystore/${KEYSLOT_FILENAME}
  KS_CONTENT
  LIMIT 10
)
file(
  WRITE
  ${CONFIG_DEST_DIR}/CorruptKeyslot/keystore/${KEYSLOT_FILENAME}
  ${KS_CONTENT}
)

# install config files
install(
  DIRECTORY ${CONFIG_DEST_DIR}/
  DESTINATION share/test/bin/qt/SeccfgConfiguration
)
