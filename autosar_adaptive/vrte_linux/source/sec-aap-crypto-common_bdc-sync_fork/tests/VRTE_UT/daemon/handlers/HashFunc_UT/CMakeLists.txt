add_crypto_ut(
  TARGET
  DaemonHandlersHashFunc_UT

  SOURCES
  HashFunc_UT.cpp
  ${DAEMON_DIR}/handlers/HashFunc.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
