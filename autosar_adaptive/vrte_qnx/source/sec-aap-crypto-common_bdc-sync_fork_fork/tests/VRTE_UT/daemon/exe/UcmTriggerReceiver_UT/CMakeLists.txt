if(${USE_UCM})
  find_package(ucms-ipc CONFIG REQUIRED)
  set(UCM_LIB "UCMS::ucm-aap-ipc_cxx")
  set(UCM_SRC_DIR "/source/crypto_daemon/exe/UcmTriggerReceiver.cpp")
endif()

add_crypto_ut(
  TARGET
  DaemonExeUcmTriggerReceiver_UT

  SOURCES
  UcmTriggerReceiver_UT.cpp
  ${UCM_SRC_DIR}
  mocks/Stubipc_client.cpp
  mocks/Stubipc_server.cpp
  mocks/Stubsec_server.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/exe
  mocks

  LIBS
  ${UCM_LIB}
)
