add_crypto_ut(
  TARGET
  HardwareEphemeralObject_UT

  SOURCES
  HardwareEphemeralObject_UT.cpp
  ${DAEMON_DIR}/ksp/deployment/HardwareEphemeralObject.cpp
  ${STUBS_DIR}/StubHardwareEphemeralObjectManager.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}
)