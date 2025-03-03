add_crypto_ut(
  TARGET
  X509PublicKeyInfoImplPart2_UT

  SOURCES
  X509PublicKeyInfoImplPart2_UT.cpp
  ${API_DIR}/src/x509/X509PublicKeyInfoImpl.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp
  ${MOCKS_DIR}/StubCryptoProviderImpl.cpp
  ${MOCKS_DIR}/StubErrorHandlerCryptoProvider.cpp
  StubEncoder.cpp

  LIBS
  api_hash_function_ctx
  api_digest_service
  api_crypto_handler_common
  api_error_handler_common
  api_ipc_connection_mock
  api_crypto_primitive_id
  api_io_interface
  api_crypto_object_handler
)
