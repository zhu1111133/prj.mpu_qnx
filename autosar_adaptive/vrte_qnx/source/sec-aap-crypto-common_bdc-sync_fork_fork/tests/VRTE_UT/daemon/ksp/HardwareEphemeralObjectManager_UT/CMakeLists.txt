add_crypto_ut(
  TARGET
  HardwareEphemeralObjectManager_UT

  SOURCES
  HardwareEphemeralObjectManager_UT.cpp
  ${DAEMON_DIR}/ksp/deployment/HardwareEphemeralObjectManager.cpp
  ${STUBS_DIR}/StubCryptoProviderRegistry.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
  ${UTILITIES_DIR}

  NO_REPEAT
)
