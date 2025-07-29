add_crypto_ut(
  TARGET
  EcuCfgCertManagerConfig_UT

  SOURCES
  EcuCfgCertManagerConfig_UT.cpp
  ${STUBS_DIR}/StubInputStream.cpp
  ${STUBS_DIR}/StubOutputStream.cpp
  ${DAEMON_DIR}/certificates/config/CertQuery.cpp
  ${DAEMON_DIR}/certificates/config/EcuCfgCertManagerConfig.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${DAEMON_DIR}
)
