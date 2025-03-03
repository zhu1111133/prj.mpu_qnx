add_crypto_ut(
  TARGET
  DaemonConfigSeccfgKeyStoreManager_UT

  SOURCES
  KeyStoreManager_UT.cpp
  ${DAEMON_DIR}/config/seccfg/KeyStoreManager.cpp
  mocks/KeyStorageProviderFactoryStub.cpp
  mocks/ConfigFactoryStub.cpp
  mocks/ProvidersFactoryStub.cpp
  mocks/DummyCpFactoryStub.cpp
  mocks/DummyLcpFactoryStub.cpp
  mocks/MockWolfsslLib.cpp
  stubs/StubCryptoProviderConfigParser.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}
  mocks

  LIBS
  seccfg_generate_schema_header
  daemon_util
  daemon_ksp_mock
)

add_crypto_ut(
  TARGET
  DaemonConfigSeccfgFsUtil_UT

  SOURCES
  FsUtil_UT.cpp
  ${DAEMON_DIR}/config/seccfg/FsUtilImpl.cpp

  INCLUDES
  ${DAEMON_DIR}
  mocks
)

add_crypto_ut(
  TARGET
  DaemonConfigSeccfgCipher_UT

  SOURCES
  Cipher_UT.cpp
  ${DAEMON_DIR}/config/seccfg/CipherImpl.cpp
  mocks/ProvidersFactoryStub.cpp
  mocks/DummyCpFactoryStub.cpp
  mocks/DummyLcpFactoryStub.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  mocks

  LIBS
  daemon_ksp_mock
)

add_crypto_ut(
  TARGET
  DaemonConfigSeccfgFactory_UT

  SOURCES
  Factory_UT.cpp
  stubs/StubCipherImpl.cpp
  stubs/StubFsUtilImpl.cpp
  stubs/StubKeyStoreManager.cpp
  stubs/StubCryptoProviderConfigParser.cpp
  ${DAEMON_DIR}/config/seccfg/Factory.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  mocks

  LIBS
  seccfg_generate_schema_header
)

add_crypto_ut(
  TARGET
  DaemonConfigSeccfgCryptoProviderConfigParser_UT

  SOURCES
  CryptoProviderConfigParser_UT.cpp
  ${DAEMON_DIR}/config/seccfg/CryptoProviderConfigParser.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  mocks

  LIBS
  seccfg_generate_schema_header
)

if(${DO_COVERAGE} MATCHES "True")
  set(BINS
    DaemonConfigSeccfgKeyStoreManager_UT
    DaemonConfigSeccfgFsUtil_UT
    DaemonConfigSeccfgCipher_UT
    DaemonConfigSeccfgFactory_UT
    DaemonConfigSeccfgCryptoProviderConfigParser_UT
  )
  codecoverage("${BINS}")
endif()
