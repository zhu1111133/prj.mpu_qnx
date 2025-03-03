add_crypto_ut(
  TARGET
  CertConfigFactory_UT

  SOURCES
  CertConfigFactory_UT.cpp
  ${DAEMON_DIR}/certificates/config/CertConfigFactory.cpp
  ${DAEMON_DIR}/certificates/config/EcuCfgCertManagerConfig.cpp
  ${DAEMON_DIR}/certificates/config/EcuCfgCertManagerConfigTable.cpp
  ${DAEMON_DIR}/util/InputStream.cpp
  ${DAEMON_DIR}/util/OutputStream.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${DAEMON_DIR}
)
