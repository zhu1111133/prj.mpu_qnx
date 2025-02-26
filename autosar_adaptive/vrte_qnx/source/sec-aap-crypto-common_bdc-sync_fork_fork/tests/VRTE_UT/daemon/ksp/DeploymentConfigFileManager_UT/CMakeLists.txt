add_crypto_ut(
  TARGET
  DeploymentConfigFileManager_UT

  SOURCES
  DeploymentConfigFileManager_UT.cpp
  ${DAEMON_DIR}/config/flatcfg/DeploymentConfigFileManager.cpp
  ${STUBS_DIR}/StubFlatCfgParser.cpp
  ${STUBS_DIR}/SecCfgFactoryStub.cpp
  ${STUBS_DIR}/StubInputStream.cpp
  ${STUBS_DIR}/StubOutputStream.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
  ${UTILITIES_DIR}
)