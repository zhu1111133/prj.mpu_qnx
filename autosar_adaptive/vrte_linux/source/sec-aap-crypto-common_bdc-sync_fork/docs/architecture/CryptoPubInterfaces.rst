*****************************
Public Interfaces for Crypto
*****************************

The Crypto Library offers applications a standardized Adaptive AUTOSAR interface to cryptographic operations.

..
       _Public interfaces of crypto

LoadCryptoProvider
``````````````````
.. pub_if:: LoadCryptoProvider
	:id: PUB_LOADCRYPTOPROVIDER
	:status: accepted
	:realized_by: SC_CRYP_CRYPTOPROVIDERIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::CryptoProviderImpl`

CryptoProvider
``````````````
.. pub_if:: CryptoProvider
	:id: PUB_CRYPTOPROVIDER
	:status: accepted
	:realized_by: SC_CRYP_CRYPTOPROVIDERIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::CryptoProviderImpl`

CryptoPrimitiveId
``````````````````
.. pub_if:: CryptoPrimitiveId
	:id: PUB_CRYPTOPRIMITIVEID
	:status: accepted
	:realized_by: SC_CRYP_CRYPTOPRIMITIVEIDIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::CryptoPrimitiveIdImpl`

CryptoObjectUid
````````````````
.. pub_if:: CryptoObjectUid
	:id: PUB_CRYPTOOBJECTUID
	:status: accepted
	:realized_by: SC_CRYP_CRYPTOOBJECTUID

**Detailed Design**: :cpp:class:`ara::crypto::CryptoObjectUid`

Signature
``````````
.. pub_if:: Signature
	:id: PUB_SIGNATURE
	:status: accepted
	:realized_by: SC_CRYP_SIGNATUREIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::SignatureImpl`

DigestService
``````````````
.. pub_if:: DigestService
	:id: PUB_DIGESTSERVICE
	:status: accepted
	:realized_by: SC_CRYP_DIGESTSVCIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::DigestServiceImpl`

BlockService
`````````````
.. pub_if:: BlockService
	:id: PUB_BLOCKSERVICE
	:status: accepted
	:realized_by: SC_CRYP_BLOCKSVCIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::BlockServiceImpl`

CryptoService
``````````````
.. pub_if:: CryptoService
	:id: PUB_CRYPTOSERVICE
	:status: accepted
	:realized_by: SC_CRYP_CRYPTOSVCIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::CryptoServiceImpl`

ExtensionService
`````````````````
.. pub_if:: ExtensionService
	:id: PUB_EXTENSIONSERVICE
	:status: accepted
	:realized_by: SC_CRYP_EXTENSIONSVCIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::ExtensionServiceImpl`

SignatureService
````````````````
.. pub_if:: SignatureService
	:id: PUB_SIGNATURESERVICE
	:status: accepted
	:realized_by: SC_CRYP_SIGNATURESVCIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::SignatureServiceImpl`

SecretSeed
``````````
.. pub_if:: SecretSeed
	:id: PUB_SECRETSEED
	:status: accepted
	:realized_by: SC_CRYP_SECRETSEEDIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::SecretSeedImpl`

AuthCipherCtx
``````````````
.. pub_if:: AuthCipherCtx
	:id: PUB_AUTHCIPHERCTX
	:status: accepted
	:realized_by: SC_CRYP_AUTHCIPHERIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::AuthCipherCtxImpl`

DecryptorPrivateCtx
````````````````````
.. pub_if:: DecryptorPrivateCtx
	:id: PUB_DECRYPTORPRIVATECTX
	:status: accepted
	:realized_by: SC_CRYP_DECRYPTPRIVATEIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::DecryptorPrivateCtxImpl`

EncryptorPublicCtx
```````````````````
.. pub_if:: EncryptorPublicCtx
	:id: PUB_ENCRYPTORPUBLIC
	:status: accepted
	:realized_by: SC_CRYP_ENCRYPTPUBLICIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::EncryptorPublicCtxImpl`

HashFunctionCtx
````````````````
.. pub_if:: HashFunctionCtx
	:id: PUB_HASHFUNCTIONCTX
	:status: accepted
	:realized_by: SC_CRYP_HASHFCNIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::HashFunctionCtxImpl`

KeyAgreementPrivateCtx
``````````````````````
.. pub_if:: KeyAgreementPrivateCtx
	:id: PUB_KEYAGREEMENTPRIVATECTX
	:status: accepted
	:realized_by: SC_CRYP_KEYAGREEIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::KeyAgreementPrivateCtxImpl`

KeyDecapsulatorPrivateCtx
`````````````````````````
.. pub_if:: KeyDecapsulatorPrivateCtx
	:id: PUB_KEYDECAPSULATORPRIVATECTX
	:status: accepted
	:realized_by: SC_CRYP_KEYDECAPSULATORIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::KeyDecapsulatorPrivateCtxImpl`

KeyDerivationFunctionCtx
`````````````````````````
.. pub_if:: KeyDerivationFunctionCtx
	:id: PUB_KEYDERIVATIONFUNCTIONCTX
	:status: accepted
	:realized_by: SC_CRYP_KEYDERIVEIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::KeyDerivationFunctionCtxImpl`

KeyEncapsulatorPublicCtx
`````````````````````````
.. pub_if:: KeyEncapsulatorPublicCtx
	:id: PUB_KEYENCAPSULATORPUBLICCTX
	:status: accepted
	:realized_by: SC_CRYP_KEYENCAPSULATORIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::KeyEncapsulatorPublicCtxImpl`

MessageAuthnCodeCtx
````````````````````
.. pub_if:: MessageAuthnCodeCtx
	:id: PUB_MESSAGEAUTHNCODECTX
	:status: accepted
	:realized_by: SC_CRYP_MSGAUTHIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::MessageAuthnCodeCtxImpl`

MsgRecoveryPublicCtx
`````````````````````
.. pub_if:: MsgRecoveryPublicCtx
	:id: PUB_MSGRECOVERYPUBLICCTX
	:status: draft
	:realized_by: SC_CRYP_MSGRECOVERYIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::MsgRecoveryPublicCtxImpl`

RandomGeneratorCtx
```````````````````
.. pub_if:: RandomGeneratorCtx
	:id: PUB_RANDOMGENERATORCTX
	:status: accepted
	:realized_by: SC_CRYP_RNGIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::RandomGeneratorCtxImpl`

SigEncodePrivateCtx
```````````````````
.. pub_if:: SigEncodePrivateCtx
	:id: PUB_SIGENCODEPRIVATECTX
	:status: draft
	:realized_by: SC_CRYP_SIGENCODEIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::SigEncodePrivateCtxImpl`

SignerPrivateCtx
````````````````
.. pub_if:: SignerPrivateCtx
	:id: PUB_SIGNERPRIVATECTX
	:status: accepted
	:realized_by: SC_CRYP_SIGNERPRIVATEIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::SignerPrivateCtxImpl`

StreamCipherCtx
```````````````
.. pub_if:: StreamCipherCtx
	:id: PUB_STREAMCIPHERCTX
	:status: accepted
	:realized_by: SC_CRYP_STREAMCIPHERIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::StreamCipherCtxImpl`

SymmetricBlockCipherCtx
```````````````````````
.. pub_if:: SymmetricBlockCipherCtx
	:id: PUB_SYMMETRICBLOCKCIPHERCTX
	:status: accepted
	:realized_by: SC_CRYP_SYMCIPHERIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::SymmetricBlockCipherCtxImpl`

SymmetricKeyWrapperCtx
``````````````````````
.. pub_if:: SymmetricKeyWrapperCtx
	:id: PUB_SYMMETRICKEYWRAPPERCTX
	:status: accepted
	:realized_by: SC_CRYP_SYMKEYWRAPIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::SymmetricKeyWrapperCtxImpl`

VerifierPublicCtx
`````````````````
.. pub_if:: VerifierPublicCtx
	:id: PUB_VERIFIERPUBLICCTX
	:status: accepted
	:realized_by: SC_CRYP_VERIFIERPUBLICIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::VerifierPublicCtxImpl`

PrivateKey
``````````
.. pub_if:: PrivateKey
	:id: PUB_PRIVATEKEY
	:status: accepted
	:realized_by: SC_CRYP_KEYIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::KeyImplImpl`

PublicKey
`````````
.. pub_if:: PublicKey
	:id: PUB_PUBLICKEY
	:status: accepted
	:realized_by: SC_CRYP_KEYIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::KeyImplImpl`

SymmetricKey
````````````
.. pub_if:: SymmetricKey
	:id: PUB_SYMMETRICKEY
	:status: accepted
	:realized_by: SC_CRYP_KEYIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::KeyImplImpl`
