add_crypto_sct(
  TARGET
  sct_DecryptorPrivate

  SOURCES
  DecryptorPrivate_SCT.cpp
  ${DAEMON_UT_MOCKS_DIR}/MockKeyStorageProvider.cpp
  ${DAEMON_DIR}/handlers/DecryptorPrivate.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/DecryptorPrivateImpl.cpp
  ${DAEMON_DIR}/util/ksp/Helpers.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_UT_MOCKS_DIR}

  LIBS
  ${wolfssl_LIBRARIES}
)
