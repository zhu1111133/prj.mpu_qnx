add_crypto_ut(
  TARGET
  DaemonHandlersCertificate_UT

  SOURCES
  Certificate_UT.cpp
  ${DAEMON_DIR}/handlers/x509/Certificate.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${DAEMON_DIR}/handlers
)
