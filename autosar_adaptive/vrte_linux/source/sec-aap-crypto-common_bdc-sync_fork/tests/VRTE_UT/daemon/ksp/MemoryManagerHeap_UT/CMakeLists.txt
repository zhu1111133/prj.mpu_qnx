add_crypto_ut(
  TARGET
  MemoryManagerHeap_UT

  SOURCES
  MemoryManagerHeap_UT.cpp
  cstdlib.cpp
  ${DAEMON_DIR}/ksp/MemoryManagerHeap.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}
)
