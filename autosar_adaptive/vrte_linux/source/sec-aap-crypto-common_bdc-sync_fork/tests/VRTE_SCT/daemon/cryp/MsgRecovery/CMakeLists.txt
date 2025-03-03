add_crypto_sct(
  TARGET
  sct_MsgRecovery

  SOURCES
  MsgRecovery_SCT.cpp
  ${DAEMON_UT_MOCKS_DIR}/MockKeyStorageProvider.cpp
  ${DAEMON_DIR}/handlers/MsgRecovery.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/MsgRecoveryImpl.cpp
  ${DAEMON_DIR}/util/ksp/Helpers.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_UT_MOCKS_DIR}

  LIBS
  ${wolfssl_LIBRARIES}
)
