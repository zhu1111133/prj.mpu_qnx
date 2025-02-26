add_crypto_ut(
  TARGET
  FlatCfgParser_UT

  SOURCES
  FlatCfgParser_UT.cpp
  ${STUBS_DIR}/flatcfg/flatcfgStub.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgFactory.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgParser.cpp
  
  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}

  ${UTILITIES_DIR}


)
