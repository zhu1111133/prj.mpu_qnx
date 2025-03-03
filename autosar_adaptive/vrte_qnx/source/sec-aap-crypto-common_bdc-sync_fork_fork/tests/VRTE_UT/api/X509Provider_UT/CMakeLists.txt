add_crypto_ut(
  TARGET
  X509Provider_UT

  SOURCES
  X509Provider_UT.cpp
  ${API_DIR}/src/x509/X509ProviderImpl.cpp
  ${API_DIR}/src/x509/X509ProviderHandler.cpp
  ${MOCKS_DIR}/StubX509CustomExtensionParserTestImpl.cpp
  ${MOCKS_DIR}/StubActualInstanceSpecifier.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp
  ${MOCKS_DIR}/StubCryptoProviderImpl.cpp
  ${MOCKS_DIR}/StubErrorHandlerCryptoProvider.cpp
  
  LIBS
  api_ipc_connection_mock
  api_certificates
  api_x509_dn
  api_x509_public_key_info
  api_crypto_primitive_id
  ut_importfmt_xaap
  api_crypto_handler_common
  api_error_handler_common
)
