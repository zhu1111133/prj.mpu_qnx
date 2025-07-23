add_crypto_ut(
  TARGET
  CertSlotManager_UT

  SOURCES
  CertSlotManager_UT.cpp
  ${DAEMON_DIR}/certificates/certstore/CertSlotManager.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${DAEMON_DIR}

  NO_SANITIZERS
)
