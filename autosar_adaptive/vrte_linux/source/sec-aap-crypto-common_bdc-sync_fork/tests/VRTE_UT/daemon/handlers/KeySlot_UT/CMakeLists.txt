add_crypto_ut(
  TARGET
  DaemonHandlersKeySlot_UT

  SOURCES
  KeySlot_UT.cpp
  ${DAEMON_DIR}/handlers/keys/KeySlot.cpp
  ../../stubs/KeyStorageProviderFactoryStub.cpp
  ../../mocks/KeyStorageProviderStub.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}
  ${DAEMON_DIR}/handlers
)
