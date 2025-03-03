add_crypto_ut(
  TARGET
  DaemonHandlersCryptoProvider_UT

  SOURCES
  CryptoProvider_UT.cpp
  ${DAEMON_DIR}/handlers/CryptoProvider.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
