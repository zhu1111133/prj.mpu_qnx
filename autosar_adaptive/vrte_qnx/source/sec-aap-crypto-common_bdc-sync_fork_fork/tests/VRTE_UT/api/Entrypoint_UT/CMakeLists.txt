# @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  Entrypoint_UT

  SOURCES
  Entrypoint_UT.cpp
  ${API_DIR}/src/entrypoint/entry_point.cpp
  ${MOCKS_DIR}/StubRandomGeneratorCtxImpl.cpp
  ${MOCKS_DIR}/StubKeyStorageProviderImpl.cpp
  ${MOCKS_DIR}/StubX509ProviderImpl.cpp
  ${MOCKS_DIR}/StubCertificateCreator.cpp
  ${MOCKS_DIR}/StubActualInstanceSpecifier.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp
  ${MOCKS_DIR}/StubCryptoProviderImpl.cpp
  ${MOCKS_DIR}/StubErrorHandlerCryptoProvider.cpp
  ${MOCKS_DIR}/StubExtensionServiceImpl.cpp
  ${MOCKS_DIR}/StubCryptoPrimitiveIdImpl.cpp
  ${MOCKS_DIR}/StubKeyStorageProviderHandler.cpp
  ${MOCKS_DIR}/StubX509ProviderHandler.cpp
  ${MOCKS_DIR}/StubCertificateHandler.cpp

  LIBS
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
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
    EntrypointCryptoProviderRegistry_UT
  )
  codecoverage("${BINS}")
endif()
