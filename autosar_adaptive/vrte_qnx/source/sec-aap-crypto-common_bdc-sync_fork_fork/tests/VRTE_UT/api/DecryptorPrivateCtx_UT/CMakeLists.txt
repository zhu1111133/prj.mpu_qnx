# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  DecryptorPrivateCtx_UT

  SOURCES
  DecryptorPrivateCtx_UT.cpp
  ${API_DIR}/src/DecryptorPrivateCtxImpl.cpp
  ${API_DIR}/src/ErrorHandlerDecryptorPrivateCtx.cpp
  ${API_DIR}/src/EncryptorDecryptorCtxHandler.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp


  LIBS
  api_ipc_connection_mock
  api_crypto_primitive_id
  api_crypto_handler_common
  api_error_handler_common
  api_extension_service
  api_crypto_service
)
