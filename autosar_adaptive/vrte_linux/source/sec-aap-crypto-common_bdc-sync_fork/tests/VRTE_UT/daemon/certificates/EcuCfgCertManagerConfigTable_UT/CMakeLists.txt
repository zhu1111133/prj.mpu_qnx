add_crypto_ut(
  TARGET
  EcuCfgCertManagerConfigTable_UT

  SOURCES
  EcuCfgCertManagerConfigTable_UT.cpp
  ${DAEMON_DIR}/certificates/config/EcuCfgCertManagerConfigTable.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${DAEMON_DIR}
)
