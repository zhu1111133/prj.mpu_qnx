add_crypto_sct(
  TARGET
  sct_FlatCfg

  SOURCES
  FlatCfg_SCT.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgFactory.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgParser.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${flatcfg-lib_INCLUDE_DIRS}

  LIBS
  flatcfg_generate_schema_header
  ${flatcfg-lib_LIBRARIES}
  ${CORE_TYPES_LIBRARIES}

  NO_CTEST
)


install(
  DIRECTORY testObject
  DESTINATION share/test/bin/sct/
)
