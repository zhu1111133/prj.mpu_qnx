find_package(wolfssl REQUIRED)
message(wolfssl_INCLUDE_DIRS="${wolfssl_INCLUDE_DIRS}")

add_crypto_ut(
  TARGET
  WolfsslCertLib_UT

  SOURCES
  WolfsslCertLib_UT.cpp
  MockWolfsslCertCalls.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/certificates/config/CertQuery.cpp
  ${DAEMON_DIR}/certificates/certlib/wolfssl/wolfsslCertLib.cpp

  INCLUDES
  ${wolfssl_INCLUDE_DIRS}
  ${MOCKS_DIR}
  ${DAEMON_DIR}
)
