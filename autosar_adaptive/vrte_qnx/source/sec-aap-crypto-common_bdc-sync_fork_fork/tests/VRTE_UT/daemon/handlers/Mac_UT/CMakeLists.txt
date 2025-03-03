add_crypto_ut(
  TARGET
  DaemonHandlersMac_UT

  SOURCES
  Mac_UT.cpp
  ${DAEMON_DIR}/handlers/Mac.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
