add_crypto_ut(
  TARGET
  RamCertContainer_UT

  SOURCES
  RamCertContainer_UT.cpp
  ${DAEMON_DIR}/certificates/config/CertQuery.cpp
  ${DAEMON_DIR}/certificates/certstore/RamCertContainer.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${DAEMON_DIR}

  NO_SANITIZERS
)
