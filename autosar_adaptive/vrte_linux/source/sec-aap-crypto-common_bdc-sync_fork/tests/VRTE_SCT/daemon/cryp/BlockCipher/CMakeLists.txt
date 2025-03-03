add_crypto_sct(
  TARGET
  sct_BlockCipher

  SOURCES
  BlockCipher_SCT.cpp
  ${DAEMON_UT_MOCKS_DIR}/MockKeyStorageProvider.cpp
  ${DAEMON_DIR}/handlers/BlockCipher.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/BlockCipherImpl.cpp
  ${DAEMON_DIR}/util/ksp/Helpers.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_UT_MOCKS_DIR}

  LIBS
  ${wolfssl_LIBRARIES}
)
