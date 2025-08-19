add_crypto_ut(
  TARGET
  ImportfmtEncoder_UT

  SOURCES
  Encoder_UT.cpp
  ${IMPORTFMT_DIR}/importfmt_xaap/Encoder.cpp
  ${STUBS_DIR}/StubDerEncoder.cpp

  INCLUDES
  ${IMPORTFMT_DIR}
  ${MOCKS_DIR}
  ${STUBS_DIR}
)
