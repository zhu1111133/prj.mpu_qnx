add_crypto_sct(
  TARGET
  sct_MessageAuthnCode

  SOURCES
  MessageAuthnCode_SCT.cpp
  ${DAEMON_UT_MOCKS_DIR}/MockKeyStorageProvider.cpp
  ${DAEMON_DIR}/handlers/Mac.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/MacImpl.cpp
  ${DAEMON_DIR}/util/ksp/Helpers.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/Globals.cpp
  ${DAEMON_DIR}/util/UUID.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_UT_MOCKS_DIR}

  LIBS
  ${wolfssl_LIBRARIES}
)
