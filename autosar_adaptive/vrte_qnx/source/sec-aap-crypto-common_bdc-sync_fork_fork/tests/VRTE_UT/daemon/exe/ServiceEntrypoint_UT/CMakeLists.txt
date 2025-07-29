if(${USE_UCM})
  find_package(ucms-ipc CONFIG REQUIRED)
  set(UCM_LIB "UCMS::ucm-aap-ipc_cxx")
  set(UCM_SRC_FILE "stubs/UcmTriggerReceiver.cpp")
endif()

add_crypto_ut(
  TARGET
  DaemonExeServiceEntrypoint_UT

  SOURCES
  ServiceEntrypoint_UT.cpp
  stubs/FlagParser.cpp
  ${UCM_SRC_FILE}
  stubs/ExecutionClient.cpp
  stubs/ConfigFactory.cpp
  stubs/IpcConnectionHandler.cpp
  stubs/ListenerFactory.cpp
  stubs/KeyStorageProviderFactory.cpp
  stubs/CertificateContainerFactory.cpp
  stubs/CryptoProviderRegistryFactory.cpp
  stubs/CertConfigFactory.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/exe/ServiceEntrypoint.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_DIR}/../exe
  ${DAEMON_DIR}/providers

  LIBS
  daemon_ksp_mock
  ${UCM_LIB}

  NO_SANITIZERS
)
