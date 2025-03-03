add_crypto_sct(
  TARGET
  sct_Ipc

  SOURCES
  Ipc_SCT.cpp

  INCLUDES
  ${CMAKE_SOURCE_DIR}/source/crypto_ipc/inc/

  LIBS
  crypto_client_ipc
  crypto_server_ipc
)
