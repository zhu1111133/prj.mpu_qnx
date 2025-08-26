add_crypto_ut(
  TARGET
  X509PublicKeyInfoImpl_UT

  SOURCES
  X509PublicKeyInfoImpl_UT.cpp
  ${API_DIR}/src/x509/X509PublicKeyInfoImpl.cpp

  LIBS
  api_hash_function_ctx
  api_digest_service
  api_crypto_handler_common
  api_error_handler_common
  api_ipc_connection_mock
  api_crypto_primitive_id
  api_io_interface
  api_key
  ut_importfmt_xaap
  api_crypto_object_handler
)
