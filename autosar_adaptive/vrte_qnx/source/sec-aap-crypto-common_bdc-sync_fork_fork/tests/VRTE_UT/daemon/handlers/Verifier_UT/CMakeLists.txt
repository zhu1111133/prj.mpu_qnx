add_crypto_ut(
  TARGET
  DaemonHandlersVerifier_UT

  SOURCES
  Verifier_UT.cpp
  ${DAEMON_DIR}/handlers/Verifier.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
