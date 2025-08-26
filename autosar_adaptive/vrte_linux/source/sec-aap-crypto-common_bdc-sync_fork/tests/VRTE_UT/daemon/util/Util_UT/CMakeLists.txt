add_crypto_ut(
  TARGET
  DaemonUtil_UT

  SOURCES
  Util_UT.cpp
  ${DAEMON_DIR}/util/UUID.cpp
  ${DAEMON_DIR}/util/ksp/Helpers.cpp
  ${DAEMON_DIR}/util/ksp/CryptoObjectCleanup.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}

  LIBS
  daemon_ksp_mock
)
