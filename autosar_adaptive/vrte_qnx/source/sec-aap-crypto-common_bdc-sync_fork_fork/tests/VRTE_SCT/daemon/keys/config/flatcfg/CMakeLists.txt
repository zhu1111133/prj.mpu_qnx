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
  flatcfg-gen-crypto
  ${flatcfg-lib_LIBRARIES}
  ${CORE_TYPES_LIBRARIES}

  NO_CTEST
)

add_crypto_sct(
  TARGET
  sct_EcuCfgKeyManagerConfig

  SOURCES
  EcuCfgKeyManagerConfig_SCT.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/InputStream.cpp
  ${DAEMON_DIR}/config/flatcfg/EcuCfgKeyManagerConfig.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgFactory.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgParser.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/OutputStream.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/InputStream.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${flatcfg-lib_INCLUDE_DIRS}

  LIBS
  flatcfg-gen-crypto
  ${flatcfg-lib_LIBRARIES}
  ${CORE_TYPES_LIBRARIES}

  NO_CTEST
)

install(
  DIRECTORY testObject
  DESTINATION share/test/bin/sct/
)
