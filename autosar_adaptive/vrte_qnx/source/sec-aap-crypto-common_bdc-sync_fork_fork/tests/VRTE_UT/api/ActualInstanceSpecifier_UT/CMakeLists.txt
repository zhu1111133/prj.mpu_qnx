# @copyright 2024 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  ActualInstanceSpecifier_UT

  SOURCES
  ActualInstanceSpecifier_UT.cpp
  stubs/ExecutionClientExt.cpp
  ${API_DIR}/src/ActualInstanceSpecifier.cpp
)

if(${DO_COVERAGE} MATCHES "True")
  set(BINS
    ActualInstanceSpecifier_UT
  )
  codecoverage("${BINS}")
endif()
