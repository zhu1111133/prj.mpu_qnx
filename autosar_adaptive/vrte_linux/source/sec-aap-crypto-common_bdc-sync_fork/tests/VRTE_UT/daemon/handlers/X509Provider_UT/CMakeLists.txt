add_crypto_ut(
  TARGET
  DaemonHandlersX509Provider_UT

  SOURCES
  X509Provider_UT.cpp
  ${DAEMON_DIR}/handlers/x509/X509Provider.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${DAEMON_DIR}/handlers/
)
