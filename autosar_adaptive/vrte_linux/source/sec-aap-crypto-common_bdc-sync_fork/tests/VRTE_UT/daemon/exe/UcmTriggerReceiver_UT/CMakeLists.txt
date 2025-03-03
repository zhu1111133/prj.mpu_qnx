find_package(ucms-ipc CONFIG REQUIRED)
message(STATUS "ucm-ipc was found")

add_crypto_ut(
  TARGET
  DaemonExeUcmTriggerReceiver_UT

  SOURCES
  UcmTriggerReceiver_UT.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/exe/UcmTriggerReceiver.cpp
  mocks/Stubipc_client.cpp
  mocks/Stubipc_server.cpp
  mocks/Stubsec_server.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/exe
  mocks

  LIBS
  UCMS::ucm-aap-ipc_cxx
)
