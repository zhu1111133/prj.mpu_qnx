add_crypto_ut(
  TARGET
  DaemonExeIpcConnectionHandler_UT

  SOURCES
  IpcConnectionHandler_UT.cpp
  stubs/WolfsslFactory.cpp
  ${STUBS_DIR}/DummyCpProviderFactory.cpp
  ${STUBS_DIR}/DummyLcpProviderFactory.cpp
  stubs/KeyStorageProviderFactory.cpp
  stubs/ConfigFactory.cpp
  stubs/CertificateContainerFactory.cpp
  stubs/Handlers.cpp
  stubs/CryptoProviderRegistryFactory.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/exe/IpcConnectionHandler.cpp
  ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/MockConnection.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_DIR}/handlers
  ${DAEMON_DIR}/providers
  ${DAEMON_DIR}/../exe
  ${CMAKE_SOURCE_DIR}/tests/VRTE_UT

  LIBS
  daemon_ksp_mock

  NO_SANITIZERS
)
