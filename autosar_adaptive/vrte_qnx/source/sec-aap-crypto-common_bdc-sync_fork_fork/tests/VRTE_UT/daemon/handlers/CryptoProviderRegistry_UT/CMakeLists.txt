add_crypto_ut(
  TARGET
  DaemonHandlersCryptoProviderRegistry_UT

  SOURCES
  CryptoProviderRegistry_UT.cpp
  ${DAEMON_DIR}/handlers/CryptoProviderRegistry.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
