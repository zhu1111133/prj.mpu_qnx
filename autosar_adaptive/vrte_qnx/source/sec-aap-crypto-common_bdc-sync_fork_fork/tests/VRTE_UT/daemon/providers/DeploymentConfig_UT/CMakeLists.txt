set(TARGET_NAME DeploymentConfigTest_UT)

add_crypto_ut(
  TARGET
  ${TARGET_NAME}

  SOURCES
  DeploymentConfig_UT.cpp
  ${DAEMON_DIR}/providers/DeploymentConfig.cpp
  ${STUBS_DIR}/SecCfgFactoryStub.cpp
  ${STUBS_DIR}/StubDeploymentConfigFileManager.cpp
  ${STUBS_DIR}/StubFileSystemKeyStoreManager.cpp
  ${STUBS_DIR}/StubHardwareEphemeralObject.cpp
  ${STUBS_DIR}/StubHardwareEphemeralObjectManager.cpp
  ${STUBS_DIR}/StubHardwareKeyStoreManager.cpp
  ${STUBS_DIR}/StubHardwareRuntimeObject.cpp
  ${STUBS_DIR}/StubHeapRuntimeObject.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${STUBS_DIR}
  ${MOCKS_DIR}

  LIBS
  seccfg_generate_schema_header
)

if(${DO_COVERAGE} MATCHES "True")
  codecoverage(${TARGET_NAME})
endif()

