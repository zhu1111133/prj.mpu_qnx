add_crypto_ut(
  TARGET
  EcuCfgKeyManagerConfig_UT

  SOURCES
  EcuCfgKeyManagerConfig_UT.cpp
  ${STUBS_DIR}/StubFlatCfgParser.cpp
  ${DAEMON_DIR}/config/flatcfg/EcuCfgKeyManagerConfig.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}

  LIBS
  flatcfg-gen-crypto
  ${flatcfg-lib_LIBRARIES}
)


install(
  FILES ${CMAKE_BINARY_DIR}/svc/config/flatcfg/flatc/crypto__prp_class1_SWCL_flatcfg.bin
  DESTINATION share/test/VRTE_UT
)
