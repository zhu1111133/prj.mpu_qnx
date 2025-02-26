add_crypto_sct(
  TARGET
  sct_Signer

  SOURCES
  Signer_SCT.cpp
  ${DAEMON_UT_MOCKS_DIR}/MockKeyStorageProvider.cpp
  ${DAEMON_DIR}/handlers/Signer.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/SignerImpl.cpp
  ${DAEMON_DIR}/util/ksp/Helpers.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/util/Conversions.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/Globals.cpp
  ${DAEMON_DIR}/util/UUID.cpp
  ${DAEMON_DIR}/datastore/HashFunc.cpp
  ${DAEMON_DIR}/datastore/DataStore.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_UT_MOCKS_DIR}

  LIBS
  ${wolfssl_LIBRARIES}
)
