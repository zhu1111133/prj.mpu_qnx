add_crypto_ut(
  TARGET
  CertificateCreator_UT

  SOURCES
  CertificateCreator_UT.cpp
  ${API_DIR}/src/x509/CertificateCreator.cpp

  LIBS
  api_ipc_connection_mock
  api_certificates
  api_x509_dn
  api_x509_public_key_info
  api_crypto_primitive_id
  ut_importfmt_xaap
)
