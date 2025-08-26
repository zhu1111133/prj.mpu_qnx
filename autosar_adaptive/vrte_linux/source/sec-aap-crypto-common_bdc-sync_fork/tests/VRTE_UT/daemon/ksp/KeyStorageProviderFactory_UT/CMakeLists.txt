add_crypto_ut(
  TARGET
  KeyStorageProviderFactory_UT

  SOURCES
  KeyStorageProviderFactory_UT.cpp
  ${DAEMON_DIR}/ksp/KeyStorageProviderFactory.cpp
  ${MOCKS_DIR}/KeyStorageProviderStub.cpp
  StubConfigFactory.cpp
  ${MOCKS_DIR}/StubMemoryManagerHeap.cpp
  ${MOCKS_DIR}/StubRamKeyContainer.cpp
  ${MOCKS_DIR}/StubKeySlotManager.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}

  LIBS
  flatcfg_generate_schema_header
)
