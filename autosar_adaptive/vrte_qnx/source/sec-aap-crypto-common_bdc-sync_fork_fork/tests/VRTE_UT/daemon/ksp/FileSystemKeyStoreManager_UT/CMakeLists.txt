add_crypto_ut(
  TARGET
  FileSystemKeyStoreManager_UT

  SOURCES
  FileSystemKeyStoreManager_UT.cpp
  ${STUBS_DIR}/StubDeploymentConfigFileManager.cpp
  ${STUBS_DIR}/StubConfigFactoryEcucfg.hpp
  ${DAEMON_DIR}/ksp/deployment/FileSystemKeyStoreManager.cpp


  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
  ${UTILITIES_DIR}
)
