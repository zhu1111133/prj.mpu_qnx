add_crypto_ut(
  TARGET
  CertificateImpl_UT

  SOURCES
  CertificateImpl_UT.cpp
  ${API_DIR}/src/x509/CertificateImpl.cpp
  ${API_DIR}/src/x509/CertificateHandler.cpp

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
)
