# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  IpcConnectionHelper_UT

  SOURCES
  IpcConnectionHelper_UT.cpp
  stubs/IpcConnectionFactory.cpp
  stubs/LcpFactory.cpp
  ${MOCKS_DIR}/MockConnection.cpp
  ${API_DIR}/src/IpcConnectionHelper.cpp
  ${API_DIR}/src/lcp/Base.cpp

  INCLUDES
  ${API_DIR}/inc
  ${API_DIR}/src
  ${MOCKS_DIR}
)
