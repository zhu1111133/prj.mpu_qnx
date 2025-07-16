add_crypto_ut(
  TARGET
  DaemonWolfsslUtil_UT

  SOURCES
  Util_UT.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/Globals.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/util/Conversions.cpp
  ${DAEMON_DIR}/util/UUID.cpp

  INCLUDES
  ${DAEMON_DIR}
)
