add_crypto_ut(
  TARGET
  DaemonWolfsslMsgRecovery_UT

  SOURCES
  MsgRecovery_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/MsgRecoveryImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_util
)
