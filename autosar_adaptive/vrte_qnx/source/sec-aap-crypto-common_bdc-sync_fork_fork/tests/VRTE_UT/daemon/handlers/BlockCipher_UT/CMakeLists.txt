add_crypto_ut(
  TARGET
  DaemonHandlersBlockCipher_UT

  SOURCES
  BlockCipher_UT.cpp
  ${DAEMON_DIR}/handlers/BlockCipher.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
