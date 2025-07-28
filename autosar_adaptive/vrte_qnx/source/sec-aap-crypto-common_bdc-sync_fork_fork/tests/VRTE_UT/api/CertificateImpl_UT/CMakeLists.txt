add_crypto_ut(
  TARGET
  CertificateImpl_UT

  SOURCES
  CertificateImpl_UT.cpp
  ${API_DIR}/src/x509/CertificateImpl.cpp
  ${API_DIR}/src/x509/CertificateHandler.cpp
  ${API_DIR}/src/ObjectAllocator.cpp
  ${API_DIR}/src/entrypoint/entry_point.cpp
  ${MOCKS_DIR}/StubRandomGeneratorCtxImpl.cpp
  ${MOCKS_DIR}/StubKeyStorageProviderImpl.cpp
  ${MOCKS_DIR}/StubX509ProviderImpl.cpp
  ${MOCKS_DIR}/StubCertificateCreator.cpp
  ${MOCKS_DIR}/StubActualInstanceSpecifier.cpp
  ${MOCKS_DIR}/StubCryptoProviderImpl.cpp
  ${MOCKS_DIR}/StubErrorHandlerCryptoProvider.cpp
  ${MOCKS_DIR}/StubExtensionServiceImpl.cpp
  ${MOCKS_DIR}/StubKeyStorageProviderHandler.cpp
  ${MOCKS_DIR}/StubX509ProviderHandler.cpp
  

  INCLUDES
  ${MOCKS_DIR}

  LIBS
  api_x509_dn
  api_x509_public_key_info
  api_hash_function_ctx
  api_digest_service
  api_crypto_handler_common
  api_error_handler_common
  api_ipc_connection_mock
  api_crypto_primitive_id
  ut_importfmt_xaap

  WITH_OBJECT_ALLOCATOR
)
