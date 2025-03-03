add_crypto_ut(
  TARGET
  DaemonHandlersKeyDerivFunc_UT

  SOURCES
  KeyDerivFunc_UT.cpp
  ${DAEMON_DIR}/handlers/KeyDerivFunc.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
