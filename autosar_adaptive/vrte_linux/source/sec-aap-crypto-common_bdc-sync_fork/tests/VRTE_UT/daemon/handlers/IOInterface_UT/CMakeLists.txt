add_crypto_ut(
  TARGET
  DaemonHandlersIOInterface_UT

  SOURCES
  IOInterface_UT.cpp
  ${DAEMON_DIR}/handlers/IOInterface.cpp
  ../../stubs/KeyStorageProviderFactoryStub.cpp
  ../../mocks/KeyStorageProviderStub.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}
)
