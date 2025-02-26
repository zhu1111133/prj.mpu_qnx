add_crypto_ut(
  TARGET
  DaemonHandlersStreamCipher_UT

  SOURCES
  StreamCipher_UT.cpp
  ${DAEMON_DIR}/handlers/StreamCipher.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
