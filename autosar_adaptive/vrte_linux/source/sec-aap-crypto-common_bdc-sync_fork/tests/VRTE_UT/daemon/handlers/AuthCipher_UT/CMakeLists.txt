add_crypto_ut(
  TARGET
  DaemonHandlersAuthCipher_UT

  SOURCES
  AuthCipher_UT.cpp
  ${DAEMON_DIR}/handlers/AuthCipher.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
