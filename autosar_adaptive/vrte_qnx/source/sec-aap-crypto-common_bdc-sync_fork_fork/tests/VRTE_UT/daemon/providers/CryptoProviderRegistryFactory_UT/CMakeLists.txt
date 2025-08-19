set(TARGET_NAME DaemonCryptoProviderRegistryFactory_UT)

add_crypto_ut(
  TARGET
  ${TARGET_NAME}

  SOURCES
  CryptoProviderRegistryFactory_UT.cpp
  MockDl.cpp
  MockDir.cpp
  provider-sample/provider-sample.cpp
  ${DAEMON_DIR}/providers/CryptoProviderRegistryFactory.cpp
  ${STUBS_DIR}/DummyCpProviderFactory.cpp
  ${STUBS_DIR}/DummyLcpProviderFactory.cpp
  ${STUBS_DIR}/WolfsslProviderFactory.cpp


  INCLUDES
  provider-sample/
  ${DAEMON_DIR}
  ${STUBS_DIR}
  ${MOCKS_DIR}
)

if(${DO_COVERAGE} MATCHES "True")
  codecoverage(${TARGET_NAME})
endif()
