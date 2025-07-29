add_crypto_ut(
  TARGET
  RuntimeKeyContainer_UT

  SOURCES
  RuntimeKeyContainer_UT.cpp
  ${DAEMON_DIR}/ksp/RuntimeKeyContainer.cpp
  ${MOCKS_DIR}/StubICertManagerConfig.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}

  LIBS
  flatcfg-gen-crypto

  NO_REPEAT
)
