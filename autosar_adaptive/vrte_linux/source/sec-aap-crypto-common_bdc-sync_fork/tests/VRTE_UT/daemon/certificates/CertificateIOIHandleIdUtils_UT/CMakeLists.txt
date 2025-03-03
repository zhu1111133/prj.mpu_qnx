add_crypto_ut(
  TARGET
  CertificateIOIHandleIdUtils_UT

  SOURCES
  CertificateIOIHandleIdUtils_UT.cpp
  ${DAEMON_DIR}/certificates/certstore/CertificateIOIHandleIdUtils.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${DAEMON_DIR}
)
