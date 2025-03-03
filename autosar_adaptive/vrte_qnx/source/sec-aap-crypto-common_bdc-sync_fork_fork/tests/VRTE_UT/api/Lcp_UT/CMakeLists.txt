# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  Lcp_UT

  SOURCES
  lcp_Factory_UT.cpp
  lcp_Dummy_UT.cpp
  ${API_DIR}/src/lcp/Factory.cpp
  ${API_DIR}/src/lcp/Base.cpp
  ${API_DIR}/src/lcp/Dummy.cpp

  INCLUDES
  ${API_DIR}/inc
  ${API_DIR}/src
)
