add_crypto_sct(
  TARGET
  sct_Rng

  SOURCES
  Rng_SCT.cpp
  ${DAEMON_DIR}/handlers/Rng.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/RngImpl.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_UT_MOCKS_DIR}

  LIBS
  ${wolfssl_LIBRARIES}
)
