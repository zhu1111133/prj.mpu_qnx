set(IMPORTFMT_DIR ${CMAKE_SOURCE_DIR}/source/importfmt)
set(API_DIR ${CMAKE_SOURCE_DIR}/source/crypto_api)
set(MOCKS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/mocks)
set(STUBS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/stubs)

list(APPEND UT_IMPORTFMT_SUBDIRS
  Decoder_UT
  Encoder_UT
  DerEncoder_UT
  DerDecoder_UT
)

set(UT_IMPORTFMT_BINS "")

foreach(UT_SUBDIR IN LISTS UT_IMPORTFMT_SUBDIRS)
  add_subdirectory(${UT_SUBDIR})
  set(BINARY "Importfmt${UT_SUBDIR}")
  list(APPEND UT_IMPORTFMT_BINS ${BINARY})
endforeach()

#if(${DO_COVERAGE} MATCHES "True")
#find_package(Coverage)
  #codecoverage("${UT_IMPORTFMT_BINS}")
#endif()
