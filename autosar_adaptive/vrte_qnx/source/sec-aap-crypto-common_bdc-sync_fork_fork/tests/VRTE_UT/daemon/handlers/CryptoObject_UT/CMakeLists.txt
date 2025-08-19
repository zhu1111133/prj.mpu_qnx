add_crypto_ut(
  TARGET
  DaemonHandlersCryptoObject_UT

  SOURCES
  CryptoObject_UT.cpp
  ${DAEMON_DIR}/handlers/CryptoObject.cpp

  INCLUDES
  ${DAEMON_DIR}

  LIBS
  daemon_ksp_mock
)
