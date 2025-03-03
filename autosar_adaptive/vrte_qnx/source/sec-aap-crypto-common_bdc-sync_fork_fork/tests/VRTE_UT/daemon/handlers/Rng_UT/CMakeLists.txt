add_crypto_ut(
  TARGET
  DaemonHandlersRng_UT

  SOURCES
  Rng_UT.cpp
  ${DAEMON_DIR}/handlers/Rng.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
)
