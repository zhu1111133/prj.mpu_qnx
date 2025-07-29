add_crypto_ut(
  TARGET
  DaemonHandlersKeyDecapsulator_UT

  SOURCES
  KeyDecapsulator_UT.cpp
  ${DAEMON_DIR}/handlers/KeyDecapsulator.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
