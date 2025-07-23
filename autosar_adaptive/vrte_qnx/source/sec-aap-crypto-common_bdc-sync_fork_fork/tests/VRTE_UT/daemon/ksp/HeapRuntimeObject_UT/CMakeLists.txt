add_crypto_ut(
  TARGET
  HeapRuntimeObject_UT

  SOURCES
  HeapRuntimeObject_UT.cpp
  ${DAEMON_DIR}/ksp/deployment/HeapRuntimeObject.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}
)
