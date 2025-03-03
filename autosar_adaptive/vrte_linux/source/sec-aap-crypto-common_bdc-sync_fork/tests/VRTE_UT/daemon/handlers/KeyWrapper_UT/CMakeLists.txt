add_crypto_ut(
  TARGET
  DaemonHandlersKeyWrapper_UT

  SOURCES
  KeyWrapper_UT.cpp
  ${DAEMON_DIR}/handlers/KeyWrapper.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
