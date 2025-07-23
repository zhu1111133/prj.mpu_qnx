add_crypto_ut(
  TARGET
  HardwareRuntimeObject_UT

  SOURCES
  HardwareRuntimeObject_UT.cpp
  ${STUBS_DIR}/StubCryptoProviderRegistry.cpp
  ${DAEMON_DIR}/ksp/deployment/HardwareRuntimeObject.cpp
  ${DAEMON_DIR}/ksp/deployment/HeapRuntimeObject.cpp


  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
  ${UTILITIES_DIR}
  ${DAEMON_DIR}/providers
)
