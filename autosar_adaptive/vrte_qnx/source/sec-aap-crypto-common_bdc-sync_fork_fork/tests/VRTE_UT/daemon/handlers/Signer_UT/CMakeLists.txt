add_crypto_ut(
  TARGET
  DaemonHandlersSigner_UT

  SOURCES
  Signer_UT.cpp
  ${DAEMON_DIR}/handlers/Signer.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
