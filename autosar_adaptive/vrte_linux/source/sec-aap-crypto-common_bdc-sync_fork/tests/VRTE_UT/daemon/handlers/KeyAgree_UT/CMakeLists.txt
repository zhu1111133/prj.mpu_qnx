add_crypto_ut(
  TARGET
  DaemonHandlersKeyAgree_UT

  SOURCES
  KeyAgree_UT.cpp
  ${DAEMON_DIR}/handlers/KeyAgree.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
