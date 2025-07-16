add_crypto_ut(
  TARGET
  DaemonConfigSeccfgKeyStoreManager_UT

  SOURCES
  KeyStoreManager_UT.cpp
  ${DAEMON_DIR}/config/seccfg/KeyStoreManager.cpp
  stubs/KeyStorageProviderFactory.cpp
  stubs/ConfigFactory.cpp
  stubs/WolfsslFactory.cpp
  stubs/DummyCpFactory.cpp
  stubs/DummyLcpFactory.cpp
  stubs/CryptoProviderConfigParser.cpp
  mocks/MockWolfsslLib.cpp
  mocks/MockCryptoProviderConfigParser.cpp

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
  DaemonConfigSeccfgFs_UT

  SOURCES
  Fs_UT.cpp
  ${DAEMON_DIR}/config/seccfg/fs/impl/Dir.cpp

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
  stubs/WolfsslFactory.cpp
  stubs/DummyCpFactory.cpp
  stubs/DummyLcpFactory.cpp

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
  stubs/CipherImpl.cpp
  stubs/KeyStoreManager.cpp
  stubs/CryptoProviderConfigParser.cpp
  stubs/FsDir.cpp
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
    DaemonConfigSeccfgFs_UT
    DaemonConfigSeccfgCipher_UT
    DaemonConfigSeccfgFactory_UT
    DaemonConfigSeccfgCryptoProviderConfigParser_UT
  )
  codecoverage("${BINS}")
endif()
