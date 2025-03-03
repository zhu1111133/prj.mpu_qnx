add_crypto_ut(
  TARGET
  ConfigFactory_UT

  SOURCES
  ConfigFactory_UT.cpp
  ${DAEMON_DIR}/config/ConfigFactory.cpp
  ${STUBS_DIR}/SecCfgFactoryStub.cpp
  ${STUBS_DIR}/EcuCfgKeyManagerConfigStub.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
  ${UTILITIES_DIR}

  LIBS
  flatcfg_generate_schema_header
  seccfg_generate_schema_header
  ${flatcfg-lib_LIBRARIES}
  ${seccfg-lib_LIBRARIE}
  ${CORE_TYPES_LIBRARIES}
)
