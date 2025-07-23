add_crypto_ut(
  TARGET
  ImportfmtDerEncoder_UT

  SOURCES
  DerEncoder_UT.cpp
  ${IMPORTFMT_DIR}/importfmt_xaap/der/Encoder.cpp

  INCLUDES
  ${IMPORTFMT_DIR}
  ${API_DIR}/inc
)
