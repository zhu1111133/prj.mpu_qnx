add_crypto_ut(
  TARGET
  HardwareKeyStoreManager_UT

  SOURCES
  HardwareKeyStoreManager_UT.cpp
  ${DAEMON_DIR}/ksp/deployment/HardwareKeyStoreManager.cpp
  ${STUBS_DIR}/StubDeploymentConfigFileManager.cpp
  ${STUBS_DIR}/StubConfigFactoryEcucfg.hpp
  ${STUBS_DIR}/StubCryptoProviderRegistry.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
  ${UTILITIES_DIR}
)
