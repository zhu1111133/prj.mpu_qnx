add_crypto_ut(
  TARGET
  KeySlotManager_UT

  SOURCES
    KeySlotManager_UT.cpp
  ${DAEMON_DIR}/ksp/KeySlotManager.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
  ${UTILITIES_DIR}
)
