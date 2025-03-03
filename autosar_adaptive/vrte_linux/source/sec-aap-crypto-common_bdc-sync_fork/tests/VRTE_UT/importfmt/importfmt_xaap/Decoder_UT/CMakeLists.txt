add_crypto_ut(
  TARGET
  ImportfmtDecoder_UT

  SOURCES
  Decoder_UT.cpp
  ${IMPORTFMT_DIR}/importfmt_xaap/Decoder.cpp
  ${STUBS_DIR}/StubDerDecoder.cpp

  INCLUDES
  ${IMPORTFMT_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
)
