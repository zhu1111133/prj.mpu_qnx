add_crypto_ut(
  TARGET
  OutputStream_UT

  SOURCES
  OutputStream_UT.cpp
  ${DAEMON_DIR}/util/OutputStream.cpp

  INCLUDES
  ${DAEMON_DIR}
)
