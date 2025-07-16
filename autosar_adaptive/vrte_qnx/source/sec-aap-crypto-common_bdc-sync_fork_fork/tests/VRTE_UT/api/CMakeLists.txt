# @copyright 2023 Robert Bosch GmbH, ETAS GmbH and DENSO CORPORATION. All rights reserved.

set(API_DIR ${CMAKE_SOURCE_DIR}/source/crypto_api)
set(MOCKS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/gtest_mocks)

remove_definitions(-DUSE_LOCAL_PROVIDER)

function(compile_api_object NAME SOURCES)
  compile_object(${NAME} "${SOURCES}" ${API_DIR} ${SHARED_DIR})
endfunction()

set(
  ut_importfmt_xaap_sources
  ${CMAKE_SOURCE_DIR}/source/importfmt/importfmt_xaap/Decoder.cpp
  ${CMAKE_SOURCE_DIR}/source/importfmt/importfmt_xaap/Encoder.cpp
  ${CMAKE_SOURCE_DIR}/source/importfmt/importfmt_xaap/der/Decoder.cpp
  ${CMAKE_SOURCE_DIR}/source/importfmt/importfmt_xaap/der/Encoder.cpp
)
compile_object(ut_importfmt_xaap "${ut_importfmt_xaap_sources}" "")

set(
  api_ipc_connection_mock_sources
  ${CMAKE_CURRENT_SOURCE_DIR}/gtest_mocks/MockConnectionFactory.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/gtest_mocks/MockConnection.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/gtest_mocks/IpcHelper.cpp
)
set(
  api_ipc_connection_mock_includes
  ${CMAKE_CURRENT_SOURCE_DIR}/gtest_mocks
  ${API_DIR}/src
)
compile_object(
  api_ipc_connection_mock
  "${api_ipc_connection_mock_sources}"
  "${api_ipc_connection_mock_includes}"
)

set(
  auth_cipher_ctx_sources
  ${API_DIR}/src/AuthCipherCtxImpl.cpp
  ${API_DIR}/src/AuthCipherCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerAuthCipher.cpp
)
compile_api_object(api_auth_cipher_ctx "${auth_cipher_ctx_sources}")

set(
  key_agreement_private_ctx_sources
  ${API_DIR}/src/KeyAgreementPrivateCtxImpl.cpp
  ${API_DIR}/src/KeyAgreementPrivateCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerKeyAgreementPrivateCtx.cpp
)
compile_api_object(api_key_agreement_private_ctx "${key_agreement_private_ctx_sources}")

set(
  key_decapsulator_private_ctx_sources
  ${API_DIR}/src/KeyDecapsulatorPrivateCtxImpl.cpp
  ${API_DIR}/src/KeyDecapsulatorPrivateCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerKeyDecapsulatorPrivateCtx.cpp
)
compile_api_object(api_key_decapsulator_private_ctx "${key_decapsulator_private_ctx_sources}")

set(
  key_encapsulator_public_ctx_sources
  ${API_DIR}/src/KeyEncapsulatorPublicCtxImpl.cpp
  ${API_DIR}/src/KeyEncapsulatorPublicCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerKeyEncapsulatorPublicCtx.cpp
)
compile_api_object(api_key_encapsulator_public_ctx "${key_encapsulator_public_ctx_sources}")

set(
  key_derivation_function_ctx_sources
  ${API_DIR}/src/KeyDerivationFunctionCtxImpl.cpp
  ${API_DIR}/src/KeyDerivationFunctionCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerKeyDerivationFunctionCtx.cpp
)
compile_api_object(api_key_derivation_function_ctx "${key_derivation_function_ctx_sources}")

set(
  hash_function_ctx_sources
  ${API_DIR}/src/HashFunctionCtxImpl.cpp
  ${API_DIR}/src/HashFunctionCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerHashFunctionCtx.cpp
)
compile_api_object(api_hash_function_ctx "${hash_function_ctx_sources}")

set(
  verifier_public_ctx_sources
  ${API_DIR}/src/VerifierPublicCtxImpl.cpp
  ${API_DIR}/src/VerifierPublicCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerVerifierPublicCtx.cpp
)
compile_api_object(api_verifier_public_ctx "${verifier_public_ctx_sources}")

set(
  symmetric_key_wrapper_ctx_sources
  ${API_DIR}/src/SymmetricKeyWrapperCtxImpl.cpp
  ${API_DIR}/src/SymmetricKeyWrapperCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerSymmetricKeyWrapperCtx.cpp
)
compile_api_object(api_symmetric_key_wrapper_ctx "${symmetric_key_wrapper_ctx_sources}")

set(
  symmetric_block_cipher_ctx_sources
  ${API_DIR}/src/SymmetricBlockCipherCtxImpl.cpp
  ${API_DIR}/src/SymmetricBlockCipherCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerBlockCipherCtx.cpp
)
compile_api_object(api_symmetric_block_cipher_ctx "${symmetric_block_cipher_ctx_sources}")

set(
  stream_cipher_ctx_sources
  ${API_DIR}/src/StreamCipherCtxImpl.cpp
  ${API_DIR}/src/StreamCipherCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerStreamCipherCtx.cpp
)
compile_api_object(api_stream_cipher_ctx "${stream_cipher_ctx_sources}")

set(
  signer_private_ctx_sources
  ${API_DIR}/src/SignerPrivateCtxImpl.cpp
  ${API_DIR}/src/SignerPrivateCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerSignerPrivateCtx.cpp
)
compile_api_object(api_signer_private_ctx "${signer_private_ctx_sources}")

set(
  sig_encode_private_ctx_sources
  ${API_DIR}/src/SigEncodePrivateCtxImpl.cpp
  ${API_DIR}/src/SigEncodePrivateCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerSigEncodePrivateCtx.cpp
)
compile_api_object(api_sig_encode_private_ctx "${sig_encode_private_ctx_sources}")

set(
  random_generator_ctx_sources
  ${API_DIR}/src/RandomGeneratorCtxImpl.cpp
  ${API_DIR}/src/RandomGeneratorCtxHandler.cpp
)
compile_api_object(api_random_generator_ctx "${random_generator_ctx_sources}")

set(
  msg_recovery_public_ctx_sources
  ${API_DIR}/src/MsgRecoveryPublicCtxImpl.cpp
  ${API_DIR}/src/MsgRecoveryPublicCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerMsgRecoveryPublicCtx.cpp
)
compile_api_object(api_msg_recovery_public_ctx "${msg_recovery_public_ctx_sources}")

set(
  message_authn_code_ctx_sources
  ${API_DIR}/src/MessageAuthnCodeCtxImpl.cpp
  ${API_DIR}/src/MessageAuthnCodeCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerMessageAuthnCodeCtx.cpp
)
compile_api_object(api_message_authn_code_ctx "${message_authn_code_ctx_sources}")

compile_api_object(api_encryptor_decryptor_handler ${API_DIR}/src/EncryptorDecryptorCtxHandler.cpp)

set(
  decryptor_private_ctx_sources
  ${API_DIR}/src/DecryptorPrivateCtxImpl.cpp
  ${API_DIR}/src/ErrorHandlerDecryptorPrivateCtx.cpp
)
compile_api_object(api_decryptor_private_ctx "${decryptor_private_ctx_sources}")

set(
  encryptor_public_ctx_sources
  ${API_DIR}/src/EncryptorPublicCtxImpl.cpp
  ${API_DIR}/src/ErrorHandlerEncryptorPublicCtx.cpp
)
compile_api_object(api_encryptor_public_ctx "${encryptor_public_ctx_sources}")

set(
  keyStorageProvider_sources
  ${API_DIR}/src/keys/KeyStorageProviderImpl.cpp
)
compile_api_object(api_keyStorageProvider "${keyStorageProvider_sources}")

set(
  io_interface_sources
  ${API_DIR}/src/IOInterfaceImpl.cpp
  ${API_DIR}/src/IOInterfaceHandler.cpp
)
compile_api_object(api_io_interface "${io_interface_sources}")

set(
  key_sources
  ${API_DIR}/src/SymmetricKeyImpl.cpp
  ${API_DIR}/src/PrivateKeyImpl.cpp
  ${API_DIR}/src/PublicKeyImpl.cpp
  ${API_DIR}/src/RestrictedUseObjectImpl.cpp
  ${API_DIR}/src/CryptoObjectHandler.cpp
)
set(
  key_slot_sources
  ${API_DIR}/src/keys/KeySlotImpl.cpp
  ${API_DIR}/src/keys/KeySlotHandler.cpp
)
compile_api_object(api_key_slot "${key_slot_sources}")
compile_api_object(api_crypto_object_handler ${API_DIR}/src/CryptoObjectHandler.cpp)
compile_api_object(api_symmetric_key ${API_DIR}/src/SymmetricKeyImpl.cpp)
compile_api_object(api_private_key ${API_DIR}/src/PrivateKeyImpl.cpp)
compile_api_object(api_public_key ${API_DIR}/src/PublicKeyImpl.cpp)
compile_api_object(api_restrictedUseObject ${API_DIR}/src/RestrictedUseObjectImpl.cpp)
compile_api_object(api_signature ${API_DIR}/src/SignatureImpl.cpp)
compile_api_object(api_secret_seed ${API_DIR}/src/SecretSeedImpl.cpp)

set(
  certificate_sources
  ${API_DIR}/src/x509/CertificateHandler.cpp
  ${API_DIR}/src/x509/CertificateImpl.cpp
)
compile_api_object(api_certificates "${certificate_sources}")

set(
  crypto_primitive_id_sources
  ${API_DIR}/src/CryptoPrimitiveIdImpl.cpp
  ${API_DIR}/src/AlgIdMapping.cpp
)
compile_api_object(api_crypto_primitive_id "${crypto_primitive_id_sources}")

compile_api_object(api_volatile_trusted_container ${API_DIR}/src/VolatileTrustedContainerImpl.cpp)
compile_api_object(api_crypto_handler_common ${API_DIR}/src/CryptoHandlerCommon.cpp)
compile_api_object(api_error_handler_common ${API_DIR}/src/ErrorHandlerCommon.cpp)
compile_api_object(api_block_service ${API_DIR}/src/BlockServiceImpl.cpp)
compile_api_object(api_digest_service ${API_DIR}/src/DigestServiceImpl.cpp)
compile_api_object(api_signature_service ${API_DIR}/src/SignatureServiceImpl.cpp)
compile_api_object(api_crypto_service ${API_DIR}/src/CryptoServiceImpl.cpp)
compile_api_object(api_extension_service ${API_DIR}/src/ExtensionServiceImpl.cpp)
compile_api_object(api_x509_dn ${API_DIR}/src/x509/X509DNImpl.cpp)
compile_api_object(api_x509_public_key_info ${API_DIR}/src/x509/X509PublicKeyInfoImpl.cpp)

list(
  APPEND UT_API_SUBDIRS
  AuthCipherCtx_UT
  CryptoProvider_UT
  DecryptorPrivateCtx_UT
  EncryptorPublicCtx_UT
  RandomGeneratorCtx_UT
  SymmetricBlockCipherCtx_UT
  SignerPrivateCtx_UT
  HashFunctionCtx_UT
  KeyDecapsulatorPrivateCtx_UT
  VerifierPublicCtx_UT
  KeyEncapsulatorPublicCtx_UT
  KeyDerivationFunctionCtx_UT
  StreamCipherCtx_UT
  KeyAgreementPrivateCtx_UT
  #MsgRecoveryPublicCtx_UT
  MessageAuthnCodeCtx_UT
  #SigEncodePrivateCtx_UT
  SymmetricKeyImpl_UT
  PrivateKeyImpl_UT
  PublicKeyImpl_UT
  BlockServiceImpl_UT
  X509DnImpl_UT
  SymmetricKeyWrapperCtx_UT
  SignatureServiceImpl_UT
  ExtensionServiceImpl_UT
  CryptoServiceImpl_UT
  DigestServiceImpl_UT
  SecretSeedImpl_UT
  X509Provider_UT
  X509ProviderPart2_UT
  CertificateImpl_UT
  X509PublicKeyInfoImpl_UT
  X509PublicKeyInfoImplPart2_UT
  Signature_UT
  KeySlot_UT
  IOInterface_UT
  CryptoHandlerCommon_UT
  ErrorHandlerCommon_UT
  CryptoPrimitiveId_UT
  KeyStorageProviderImpl_UT
  CertificateCreator_UT
  AlgIdFuncs_UT
  VolatileTrustedContainer_UT
  Lcp_UT
  Pkcs7Padding_UT
  IpcConnectionHelper_UT
  CryptoErrorDomain_UT
  FcInit_UT
)

foreach(UT_SUBDIR IN LISTS UT_API_SUBDIRS)
  add_subdirectory(${UT_SUBDIR})
endforeach()

if(${DO_COVERAGE} MATCHES "True")
  codecoverage("${UT_API_SUBDIRS}")
endif()

add_subdirectory(Entrypoint_UT)
add_subdirectory(Util_UT)
add_subdirectory(ActualInstanceSpecifier_UT)
add_subdirectory(ObjectAllocator_UT)
