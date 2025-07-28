add_crypto_ut(
  TARGET
  DaemonHandlersMsgRecovery_UT

  SOURCES
  MsgRecovery_UT.cpp
  ${DAEMON_DIR}/handlers/MsgRecovery.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
