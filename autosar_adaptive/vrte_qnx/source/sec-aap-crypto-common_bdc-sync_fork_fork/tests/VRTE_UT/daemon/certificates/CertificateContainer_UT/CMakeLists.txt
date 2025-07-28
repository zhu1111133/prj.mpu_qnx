add_crypto_ut(
  TARGET
  CertificateContainer_UT

  SOURCES
  CertificateContainer_UT.cpp
  ${DAEMON_DIR}/certificates/config/CertQuery.cpp
  ${DAEMON_DIR}/certificates/CertificateContainer.cpp
  ${DAEMON_DIR}/certificates/certstore/CertificateIOIHandleIdUtils.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${DAEMON_DIR}

  NO_SANITIZERS
)
