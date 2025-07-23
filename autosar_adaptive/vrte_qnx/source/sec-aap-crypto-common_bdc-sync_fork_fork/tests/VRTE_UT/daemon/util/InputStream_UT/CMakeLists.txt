add_crypto_ut(
  TARGET
  InputStream_UT

  SOURCES
  InputStream_UT.cpp
  ${DAEMON_DIR}/util/InputStream.cpp

  INCLUDES
  ${DAEMON_DIR}
)
