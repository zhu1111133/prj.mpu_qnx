add_crypto_ut(
  TARGET
  X509DnImpl_UT

  SOURCES
  X509DnImpl_UT.cpp
  ${API_DIR}/src/x509/X509DNImpl.cpp
  ${API_DIR}/src/x509/X509ProviderImpl.cpp
  ${API_DIR}/src/x509/X509ProviderHandler.cpp

  LIBS
  api_ipc_connection_mock
  api_certificates
  #api_x509_dn
  api_x509_public_key_info
  api_crypto_primitive_id
  ut_importfmt_xaap
)
