add_crypto_ut(
  TARGET
  EcuCfgKeyManagerConfig_UT

  SOURCES
  EcuCfgKeyManagerConfig_UT.cpp
  ${STUBS_DIR}/StubFlatCfgParser.cpp
  ${DAEMON_DIR}/config/flatcfg/EcuCfgKeyManagerConfig.cpp
  ${STUBS_DIR}/StubInputStream.cpp
  ${STUBS_DIR}/StubOutputStream.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
  ${UTILITIES_DIR}

  LIBS
  flatcfg_generate_schema_header
  ${flatcfg-lib_LIBRARIES}
)

install(
  FILES
  ${flatcfg-lib_LIBRARIES}
  ${CORE_TYPES_LIBRARIES}
  DESTINATION lib
)

install(
  FILES ${CMAKE_BINARY_DIR}/svc/config/flatcfg/flatc/crypto__prp_class1_SWCL_flatcfg.bin
  DESTINATION share/test/VRTE_UT
)
