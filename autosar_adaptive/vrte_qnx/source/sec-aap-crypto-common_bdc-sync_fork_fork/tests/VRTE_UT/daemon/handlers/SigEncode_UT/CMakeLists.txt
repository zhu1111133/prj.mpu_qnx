add_crypto_ut(
  TARGET
  DaemonHandlersSigEncode_UT

  SOURCES
  SigEncode_UT.cpp
  ${DAEMON_DIR}/handlers/SigEncode.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
