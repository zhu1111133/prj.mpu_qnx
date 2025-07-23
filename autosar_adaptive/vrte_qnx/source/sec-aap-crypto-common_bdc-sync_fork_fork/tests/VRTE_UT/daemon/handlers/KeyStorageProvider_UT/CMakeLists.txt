add_crypto_ut(
  TARGET
  DaemonHandlersKeyStorageProvider_UT

  SOURCES
  KeyStorageProvider_UT.cpp
  ${DAEMON_DIR}/handlers/keys/KeyStorageProvider.cpp
  ../../stubs/KeyStorageProviderFactoryStub.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}
  ${STUBS_DIR}
  ${DAEMON_DIR}/handlers
)
