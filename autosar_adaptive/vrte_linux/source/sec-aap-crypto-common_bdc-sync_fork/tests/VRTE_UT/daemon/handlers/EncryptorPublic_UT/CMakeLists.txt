add_crypto_ut(
  TARGET
  DaemonHandlersEncryptorPublic_UT

  SOURCES
  EncryptorPublic_UT.cpp
  ${DAEMON_DIR}/handlers/EncryptorPublic.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
