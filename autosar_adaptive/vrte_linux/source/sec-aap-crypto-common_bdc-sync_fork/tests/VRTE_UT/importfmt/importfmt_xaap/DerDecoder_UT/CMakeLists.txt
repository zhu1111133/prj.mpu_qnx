add_crypto_ut(
  TARGET
  ImportfmtDerDecoder_UT

  SOURCES
  DerDecoder_UT.cpp
  ${IMPORTFMT_DIR}/importfmt_xaap/der/Decoder.cpp

  INCLUDES
  ${IMPORTFMT_DIR}
  ${API_DIR}/inc
)
