add_crypto_ut(
  TARGET
  Entrypoint_UT

  SOURCES
  Entrypoint_UT.cpp
  stubs/CryptoProviderImpl.cpp
  stubs/RandomGeneratorCtxImpl.cpp
  stubs/KeyStorageProviderImpl.cpp
  stubs/X509ProviderImpl.cpp
  stubs/CertificateCreator.cpp
  ${API_DIR}/src/entrypoint/entry_point.cpp

  LIBS
  api_ipc_connection_mock
)

add_crypto_ut(
  TARGET
  EntrypointCryptoProviderMappingInfoEncoder_UT

  SOURCES
  CryptoProviderMappingInfoEncoder_UT.cpp
)

add_crypto_ut(
  TARGET
  EntrypointCryptoProviderRegistry_UT

  SOURCES
  CryptoProviderRegistry_UT.cpp
  ${API_DIR}/src/entrypoint/CryptoProviderRegistry.cpp
  ${API_DIR}/src/entrypoint/CryptoProviderRegistryFactory.cpp
  ${API_DIR}/src/entrypoint/CryptoProviderRegistryHandler.cpp

  LIBS
  api_ipc_connection_mock
  api_crypto_handler_common
)

if(${DO_COVERAGE} MATCHES "True")
  set(BINS
    Entrypoint_UT
    EntrypointCryptoProviderMappingInfoEncoder_UT
    EntrypointCryptoProviderRegistry_UT
  )
  codecoverage("${BINS}")
endif()
