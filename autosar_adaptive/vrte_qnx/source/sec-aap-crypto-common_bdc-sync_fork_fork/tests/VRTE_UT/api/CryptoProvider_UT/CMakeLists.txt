# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  CryptoProvider_UT

  SOURCES
  CryptoProvider_UT.cpp
  ${API_DIR}/src/CryptoProviderImpl.cpp
  ${API_DIR}/src/CryptoProviderHandler.cpp
  ${API_DIR}/src/ErrorHandlerCryptoProvider.cpp
  ${API_DIR}/src/ObjectAllocator.cpp
  

  LIBS
  api_auth_cipher_ctx
  api_stream_cipher_ctx
  api_symmetric_block_cipher_ctx
  api_symmetric_key_wrapper_ctx
  api_hash_function_ctx
  api_msg_recovery_public_ctx
  api_random_generator_ctx
  api_key_agreement_private_ctx
  api_key_decapsulator_private_ctx
  api_key_encapsulator_public_ctx
  api_verifier_public_ctx
  api_sig_encode_private_ctx
  api_signer_private_ctx
  api_message_authn_code_ctx
  api_key_derivation_function_ctx
  api_encryptor_decryptor_handler
  api_decryptor_private_ctx
  api_encryptor_public_ctx
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_signature
  api_signature_service
  api_block_service
  api_digest_service
  api_crypto_service
  api_extension_service
  api_crypto_object_handler
  api_io_interface
  api_private_key
  api_symmetric_key
  api_public_key
  api_restrictedUseObject
  api_volatile_trusted_container
  api_secret_seed

  WITH_OBJECT_ALLOCATOR
)
