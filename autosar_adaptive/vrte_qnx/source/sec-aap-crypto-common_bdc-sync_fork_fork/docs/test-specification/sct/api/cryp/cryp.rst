##############################################
Component Tests for SC_CRYPTO_CRYP in Lib Side
##############################################

****
cryp
****

.. test_spec:: CryptoProviderContextCreationAPIs
   :status: accepted
   :id: TS_SCT_CRYPTO_PROVIDER_IMPL
   :links: TS_UT_CryptoProvider, TS_BT_CryptoProviderContextCreationAPIs,TS_BT_CryptoProviderExportAPIs,TS_BT_CryptoProviderImportAPIs,TS_BT_CryptoProviderContextCreationAPIs
   :tests: SC_CRYPTO_CRYP,SC_CRYP_CRYPTOPROVIDERIMPL

   The CryptoProviderImpl component on the API side realizes CryptoProvider interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the CryptoProvider binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The CryptoProviderImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: CryptoPrimitiveId_UT
   :status: accepted
   :id: TS_SCT_CRYPTO_PRIMITIVE_ID_IMPL
   :links: TS_UT_CryptoPrimitiveId, TS_BT_CryptoProviderContextCreationAPIs
   :tests: SC_CRYPTO_CRYP,SC_CRYP_CRYPTOPRIMITIVEIDIMPL

   The CryptoPrimitiveIdImpl component on the API side realizes CryptoPrimitiveId interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the CryptoProvider binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The CryptoPrimitiveIdImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: SignatureImpl_UT
   :status: accepted
   :id: TS_SCT_SIGNATURE_IMPL
   :links: TS_UT_Signature, TS_BT_CryptoProviderContextCreationAPIs
   :tests: SC_CRYPTO_CRYP,SC_CRYP_SIGNATUREIMPL

   The SignatureImpl component on the API side realizes Signature interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the CryptoProvider binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The SignatureImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: DigestServiceImpl
   :status: accepted
   :id: TS_SCT_DIGEST_SERVICE_IMPL
   :links: TS_UT_DigestServiceImpl, TS_BT_AuthCipher
   :tests: SC_CRYPTO_CRYP,SC_CRYP_DIGESTSVCIMPL

   The DigestServiceImpl component on the API side realizes DigestService interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the AuthCipherCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The DigestServiceImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: BlockServiceImpl
   :status: accepted
   :id: TS_SCT_BLOCK_SERVICE_IMPL
   :links: TS_UT_BlockServiceImpl, TS_BT_StreamCipher
   :tests: SC_CRYPTO_CRYP,SC_CRYP_BLOCKSVCIMPL

   The BlockServiceImpl component on the API side realizes BlockService interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the StreamCipherCtx binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The BlockServiceImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: CryptoServiceImpl
   :status: accepted
   :id: TS_SCT_CRYPTO_SERVICE_IMPL
   :links: TS_UT_CryptoServiceImpl, TS_BT_SymmetricBlockCipher
   :tests: SC_CRYPTO_CRYP,SC_CRYP_CRYPTOSVCIMPL

   The CryptoServiceImpl component on the API side realizes CryptoService interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the SymmetricBlockCipherCtx binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The CryptoServiceImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: ExtensionServiceImpl
   :status: accepted
   :id: TS_SCT_EXTENSION_SERVICE_IMPL
   :links: TS_UT_ExtensionServiceImpl, TS_BT_KeyAgreement
   :tests: SC_CRYPTO_CRYP,SC_CRYP_EXTENSIONSVCIMPL

   The ExtensionServiceImpl component on the API side realizes ExtensionService interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the KeyAgreementPrivateCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The ExtensionServiceImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: SignatureServiceImpl
   :status: accepted
   :id: TS_SCT_SIGNATURE_SERVICE_IMPL
   :links: TS_UT_SignatureServiceImpl, TS_BT_Sign
   :tests: SC_CRYPTO_CRYP,SC_CRYP_SIGNATURESVCIMPL

   The SignatureServiceImpl component on the API side realizes SignatureService interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the SignerPrivateCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The SignatureServiceImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: SecretSeedImpl_UT
   :status: accepted
   :id: TS_SCT_SECRET_SEED_IMPL
   :links: TS_UT_SecretSeedImpl, TS_BT_CryptoProviderContextCreationAPIs
   :tests: SC_CRYPTO_CRYP,SC_CRYP_SECRETSEEDIMPL

   The SecretSeedImpl component on the API side realizes SecretSeed interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the CryptoProvider binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The SecretSeedImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: AuthnCipher
   :status: accepted
   :id: TS_SCT_AUTHCIPHER_CTX
   :links: TS_UT_AuthCipherCtx, TS_BT_AuthCipher
   :tests: SC_CRYPTO_CRYP,SC_CRYP_AUTHCIPHERIMPL

   The AuthCipherCtxImpl component on the API side realizes AuthCipherCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the AuthCipherCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The AuthCipherCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: DecryptorPrivate
   :status: accepted
   :id: TS_SCT_DECRYPTOR_PRIVATE_CTX
   :links: TS_UT_DecryptorPrivateCtx, TS_BT_DecryptorPrivate
   :tests: SC_CRYPTO_CRYP,SC_CRYP_DECRYPTPRIVATEIMPL

   The DecryptorPrivateCtxImpl component on the API side realizes DecryptorPrivateCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the DecryptorPrivateCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The DecryptorPrivateCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: EncryptorPublic
   :status: accepted
   :id: TS_SCT_ENCRYPTOR_PUBLIC_CTX
   :links: TS_UT_EncryptorPublicCtx, TS_BT_EncryptorPublic
   :tests: SC_CRYPTO_CRYP,SC_CRYP_ENCRYPTPUBLICIMPL

   The EncryptorPublicCtxImpl component on the API side realizes EncryptorPublicCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the EncryptorPublicCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The EncryptorPublicCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: Hashing
   :status: accepted
   :id: TS_SCT_HASH_FUNC_CTX
   :links: TS_UT_HashFunctionCtx, TS_BT_Hashing
   :tests: SC_CRYPTO_CRYP,SC_CRYP_HASHFCNIMPL

   The HashFunctionCtxImpl component on the API side realizes HashFunctionCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the HashFunctionCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The HashFunctionCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: KeyAgreement
   :status: accepted
   :id: TS_SCT_KEY_AGREEMENT_CTX
   :links: TS_UT_KeyAgreementPrivateCtx, TS_BT_KeyAgreement
   :tests: SC_CRYPTO_CRYP,SC_CRYP_KEYAGREEIMPL

   The KeyAgreementPrivateCtxImpl component on the API side realizes KeyAgreementPrivateCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the KeyAgreementPrivateCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The KeyAgreementPrivateCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: KeyDecapsulator
   :status: accepted
   :id: TS_SCT_KEY_DECAPSULATOR_CTX
   :links: TS_UT_KeyDecapsulatorPrivateCtx, TS_BT_KeyDecapsulator
   :tests: SC_CRYPTO_CRYP,SC_CRYP_KEYDECAPSULATORIMPL

   The KeyDecapsulatorPrivateCtxImpl component on the API side realizes KeyDecapsulatorPrivateCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the KeyDecapsulatorPrivateCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The KeyDecapsulatorPrivateCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: KeyDerivationFunctionHKDF
   :status: accepted
   :id: TS_SCT_KDF_CTX
   :links: TS_UT_KeyDerivationFunctionCtx, TS_BT_KeyDerivationFunctionHKDF
   :tests: SC_CRYPTO_CRYP,SC_CRYP_KEYDERIVEIMPL

   The KeyDerivationFunctionCtxImpl component on the API side realizes KeyDerivationFunctionCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the KeyDerivationFunctionCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The KeyDerivationFunctionCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: KeyDerivationFunctionPBKDF2
   :status: accepted
   :id: TS_SCT_HKDF_CTX
   :links: TS_UT_KeyDerivationFunctionCtx, TS_BT_KeyDerivationFunctionPBKDF2
   :tests: SC_CRYPTO_CRYP,SC_CRYP_KEYDERIVEIMPL

   The KeyDerivationFunctionCtxImpl component on the API side realizes KeyDerivationFunctionCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the KeyDerivationFunctionCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The KeyDerivationFunctionCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: KeyEncapsulator
   :status: accepted
   :id: TS_SCT_KEY_ENCAPSULATOR_CTX
   :links: TS_UT_KeyEncapsulatorPublicCtx, TS_BT_KeyEncapsulator
   :tests: SC_CRYPTO_CRYP,SC_CRYP_KEYENCAPSULATORIMPL

   The KeyEncapsulatorPublicCtxImpl component on the API side realizes KeyEncapsulatorPublicCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the KeyEncapsulatorPublicCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The KeyEncapsulatorPublicCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: MessageAuthenticationCode
   :status: accepted
   :id: TS_SCT_MAC_CTX
   :links: TS_UT_MessageAuthnCodeCtx, TS_BT_MAC
   :tests: SC_CRYPTO_CRYP,SC_CRYP_MSGAUTHIMPL

   The MessageAuthnCodeCtxImpl component on the API side realizes MessageAuthnCodeCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the MessageAuthnCodeCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The MessageAuthnCodeCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: MsgRecoveryPublic
   :status: draft
   :id: TS_SCT_MSG_RECOVERY_CTX
   :links: TS_UT_MsgRecoveryPublicCtx, TS_BT_MsgRecoveryPublic
   :tests: SC_CRYP_MSGRECOVERYIMPL

   The MsgRecoveryPublicCtxImpl component on the API side realizes MsgRecoveryPublicCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the MsgRecoveryPublicCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The MsgRecoveryPublicCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: RandomNumberGenerator
   :status: accepted
   :id: TS_SCT_RNG_CTX
   :links: TS_UT_RandomGeneratorCtx, TS_BT_RNG
   :tests: SC_CRYPTO_CRYP,SC_CRYP_RNGIMPL

   The RandomGeneratorCtxImpl component on the API side realizes RandomGeneratorCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the RandomGeneratorCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The RandomGeneratorCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: SigEncode
   :status: draft
   :id: TS_SCT_SIG_ENCODE_CTX
   :links: TS_UT_SigEncodePrivateCtx, TS_BT_SigEncode
   :tests: SC_CRYP_SIGENCODEIMPL

   The SigEncodePrivateCtxImpl component on the API side realizes SigEncodePrivateCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the SigEncodePrivateCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The SigEncodePrivateCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: SignatureGeneration
   :status: accepted
   :id: TS_SCT_SIGNER_PRIVATE_CTX
   :links: TS_UT_SignerPrivateCtx, TS_BT_Sign, TS_BT_SignPreHashed, TS_BT_SignPreHashedWithHashCtx
   :tests: SC_CRYPTO_CRYP,SC_CRYP_SIGNERPRIVATEIMPL

   The SignerPrivateCtxImpl component on the API side realizes SignerPrivateCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the SignerPrivateCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The SignerPrivateCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: StreamCipher
   :status: accepted
   :id: TS_SCT_STREAM_CIPHER_CTX
   :links: TS_UT_StreamCipherCtx, TS_BT_StreamCipher
   :tests: SC_CRYPTO_CRYP,SC_CRYP_STREAMCIPHERIMPL

   The StreamCipherCtxImpl component on the API side realizes StreamCipherCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the StreamCipherCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The StreamCipherCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: SymmetricBlockCipher
   :status: accepted
   :id: TS_SCT_SYMM_BLOCK_CIPHER_CTX
   :links: TS_UT_SymmetricBlockCipherCtx, TS_BT_SymmetricBlockCipher
   :tests: SC_CRYPTO_CRYP,SC_CRYP_SYMCIPHERIMPL

   The SymmetricBlockCipherCtxImpl component on the API side realizes SymmetricBlockCipherCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the SymmetricBlockCipherCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The SymmetricBlockCipherCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: SymmetricKeyWrapper
   :status: accepted
   :id: TS_SCT_SYMMETRIC_KEY_WRAPPER_CTX
   :links: TS_UT_SymmetricKeyWrapperCtx, TS_BT_SymmetricKeyWrapper
   :tests: SC_CRYPTO_CRYP,SC_CRYP_SYMKEYWRAPIMPL

   The SymmetricKeyWrapperCtxImpl component on the API side realizes SymmetricKeyWrapperCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the SymmetricKeyWrapperCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The SymmetricKeyWrapperCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: VerifierPublic
   :status: accepted
   :id: TS_SCT_VERIFIER_PUBLIC_CTX
   :links: TS_UT_VerifierPublicCtx, TS_BT_Verify
   :tests: SC_CRYPTO_CRYP,SC_CRYP_VERIFIERPUBLICIMPL

   The VerifierPublicCtxImpl component on the API side realizes VerifierPublicCtx interface as defined by AUTOSAR (ara::crypto::cryp).
   These interfaces are already tested as part of the VerifierPublicCtxImpl binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The VerifierPublicCtxImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: PrivateKeyImpl_UT
   :status: accepted
   :id: TS_SCT_PRIVATE_KEY_IMPL
   :links: TS_UT_PrivateKeyImpl, TS_BT_CryptoProviderContextCreationAPIs
   :tests: SC_CRYPTO_CRYP,SC_CRYP_PRIVATEKEYIMPL

   The PrivateKeyImpl component on the API side realizes the PrivateKey interface as defined by AUTOSAR (ara::crypto::cryp).
   This interface is already tested as part of the CryptoProvider binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The PrivateKeyImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: PublicKeyImpl_UT
   :status: accepted
   :id: TS_SCT_PUBLIC_KEY_IMPL
   :links: TS_UT_PublicKeyImpl, TS_BT_CryptoProviderContextCreationAPIs
   :tests: SC_CRYPTO_CRYP,SC_CRYP_PUBLICKEYIMPL

   The PublicKeyImpl component on the API side realizes the PublicKey interface as defined by AUTOSAR (ara::crypto::cryp).
   This interface is already tested as part of the CryptoProvider binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The PublicKeyImpl component links UTs because UTs are testing the negative cases for the required Interface.

.. test_spec:: SymmetricKeyImpl_UT
   :status: accepted
   :id: TS_SCT_SYMMETRIC_KEY_IMPL
   :links: TS_UT_SymmetricKeyImpl, TS_BT_CryptoProviderContextCreationAPIs
   :tests: SC_CRYPTO_CRYP,SC_CRYP_SYMMETRICKEYIMPL

   The SymmetricKeyImpl component on the API side realizes the SymmetricKey interface as defined by AUTOSAR (ara::crypto::cryp).
   This interface is already tested as part of the CryptoProvider binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
   The SymmetricKeyImpl component links UTs because UTs are testing the negative cases for the required Interface.
