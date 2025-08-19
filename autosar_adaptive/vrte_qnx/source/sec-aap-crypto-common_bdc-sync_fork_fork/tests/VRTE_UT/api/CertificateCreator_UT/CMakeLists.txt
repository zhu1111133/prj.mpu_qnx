add_crypto_ut(
  TARGET
  CertificateCreator_UT

  SOURCES
  CertificateCreator_UT.cpp
  ${API_DIR}/src/x509/CertificateCreator.cpp
  ${API_DIR}/src/ObjectAllocator.cpp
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

  WITH_OBJECT_ALLOCATOR
)
