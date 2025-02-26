add_crypto_ut(
  TARGET
  RamKeyContainer_UT

  SOURCES
  RamKeyContainer_UT.cpp
  ${DAEMON_DIR}/ksp/RamKeyContainer.cpp
  ${MOCKS_DIR}/StubICertManagerConfig.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}

  LIBS
  flatcfg_generate_schema_header

  NO_REPEAT
)
