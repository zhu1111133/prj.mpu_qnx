add_crypto_ut(
  TARGET
  KeyStorageProviderFactory_UT

  SOURCES
  KeyStorageProviderFactory_UT.cpp
  ${DAEMON_DIR}/ksp/KeyStorageProviderFactory.cpp
  ${MOCKS_DIR}/KeyStorageProviderStub.cpp
  ${STUBS_DIR}/StubConfigFactoryEcucfg.hpp
  ${MOCKS_DIR}/StubRuntimeKeyContainer.cpp
  ${MOCKS_DIR}/StubKeySlotManager.cpp
  ${MOCKS_DIR}/StubDeploymentManager.cpp
  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
  ${UTILITIES_DIR}

  LIBS
  flatcfg-gen-crypto
)
