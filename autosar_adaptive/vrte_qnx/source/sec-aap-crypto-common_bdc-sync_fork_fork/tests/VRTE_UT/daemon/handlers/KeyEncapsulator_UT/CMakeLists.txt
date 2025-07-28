add_crypto_ut(
  TARGET
  DaemonHandlersKeyEncapsulator_UT

  SOURCES
  KeyEncapsulator_UT.cpp
  ${DAEMON_DIR}/handlers/KeyEncapsulator.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
