add_crypto_ut(
  TARGET
  DaemonHandlersDecryptorPrivate_UT

  SOURCES
  DecryptorPrivate_UT.cpp
  ${DAEMON_DIR}/handlers/DecryptorPrivate.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
