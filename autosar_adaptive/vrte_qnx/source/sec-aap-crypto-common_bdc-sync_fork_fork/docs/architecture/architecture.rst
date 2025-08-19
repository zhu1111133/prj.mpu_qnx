************
Architecture
************

The Crypto Library offers applications a standardized Adaptive AUTOSAR interface to cryptographic operations.

.. uml:: /docs/architecture/architecture.plantuml


Build Packages
==============
.. package:: crypto-udsshm
    :id: BP_CRYPTO_UDSSHM
    :status: accepted
    :includes: SB_LIB_ARA_CRYPTO,SB_EXE_CRYPTO_DAEMON

        ``crypto-udsshm`` Conan Package.

        Here are the provided binaries:

.. needflow::
     :link_types: includes
     :types: package, sw_bin
     :show_link_names:
     :scale: 70%

Crypto Binaries
===============

.. uml:: /docs/architecture/binaries.plantuml

Adaptive AUTOSAR Crypto Binaries
---------------------------------

.. sw_bin:: libcrypto_api
    :id: SB_LIB_ARA_CRYPTO
    :status: accepted
    :bin_type: shared_lib
    :safety_level: QM
    :includes: SC_CRYPTO_CRYP, SC_CRYPTO_KEYS, SC_KEYS_KEYSLOTIMPL, SC_KEYS_KEYSTORAGEPROVIDERIMPL, SC_CRYPTO_X509, SC_X509_CERTIFICATEIMPL, SC_X509_CERTIFICATES, SC_X509_X509DNIMPL, SC_X509_X509PROVIDERIMPL, SC_X509_X509PUBLICKEYINFOIMPL, SC_IPC, SC_CRYPTO, PUB_BASICCERTINFO, PUB_CERTIFICATE, PUB_KEYSLOT, PUB_KEYSTORAGEPROVIDER, PUB_LOADKEYSTORAGEPROVIDER, PUB_LOADX509PROVIDER, PUB_X509DN, PUB_X509OBJECT, PUB_X509PROVIDER, PUB_X509PUBLICKEYINFO, PUB_AUTHCIPHERCTX, PUB_BLOCKSERVICE, PUB_CRYPTOOBJECTUID, PUB_CRYPTOPRIMITIVEID, PUB_CRYPTOPROVIDER, PUB_CRYPTOSERVICE, PUB_DECRYPTORPRIVATECTX, PUB_DIGESTSERVICE, PUB_ENCRYPTORPUBLIC, PUB_EXTENSIONSERVICE, PUB_HASHFUNCTIONCTX, PUB_KEYAGREEMENTPRIVATECTX, PUB_KEYDECAPSULATORPRIVATECTX, PUB_KEYDERIVATIONFUNCTIONCTX, PUB_KEYENCAPSULATORPUBLICCTX, PUB_LOADCRYPTOPROVIDER, PUB_MESSAGEAUTHNCODECTX, PUB_PRIVATEKEY, PUB_PUBLICKEY, PUB_RANDOMGENERATORCTX, PUB_SECRETSEED, PUB_SIGNATURE, PUB_SIGNATURESERVICE, PUB_SIGNERPRIVATECTX, PUB_STREAMCIPHERCTX, PUB_SYMMETRICBLOCKCIPHERCTX, PUB_SYMMETRICKEY, PUB_SYMMETRICKEYWRAPPERCTX, PUB_VERIFIERPUBLICCTX, SC_CRYP_AUTHCIPHERIMPL, SC_CRYP_DECRYPTPRIVATEIMPL, SC_CRYP_ENCRYPTPUBLICIMPL, SC_CRYP_HASHFCNIMPL, SC_CRYP_KEYAGREEIMPL, SC_CRYP_KEYDECAPSULATORIMPL, SC_CRYP_KEYDERIVEIMPL, SC_CRYP_KEYENCAPSULATORIMPL, SC_CRYP_MSGAUTHIMPL, SC_CRYP_RNGIMPL, SC_CRYP_SIGNERPRIVATEIMPL, SC_CRYP_STREAMCIPHERIMPL, SC_CRYP_SYMCIPHERIMPL, SC_CRYP_SYMKEYWRAPIMPL, SC_CRYP_VERIFIERPUBLICIMPL, SC_CRYP_PRIVATEKEYIMPL, SC_CRYP_PUBLICKEYIMPL, SC_CRYP_SYMMETRICKEYIMPL, SC_CRYP_CRYPTOPROVIDERIMPL, SC_CRYP_CRYPTOPRIMITIVEIDIMPL, SC_CRYP_SECRETSEEDIMPL, SC_CRYP_BLOCKSVCIMPL, SC_CRYP_CRYPTOSVCIMPL, SC_CRYP_DIGESTSVCIMPL, SC_CRYP_EXTENSIONSVCIMPL, SC_CRYP_SIGNATURESVCIMPL, SC_CRYP_SIGNATUREIMPL, SC_CRYP_CRYPTOOBJECTUID

    .. uml:: /docs/architecture/binaries/SB_LIB_ARA_CRYPTO.plantuml

    Ara Crypto Library with 21-11 AUTOSAR interfaces for Cryptographic operations.

.. sw_bin:: crypto_daemon
    :id: SB_EXE_CRYPTO_DAEMON
    :status: accepted
    :bin_type: executable
    :safety_level: QM
    :includes: SC_SVC_CONFIG, SC_SVC_KEYS, SC_SVC_X509, SC_SVC_SERVICE, SC_SVC_CRYPTO, SC_SVC_CRYP_WOLF, SC_IPC

    .. uml:: /docs/architecture/binaries/SB_EXE_CRYPTO_DAEMON.plantuml

    A daemon executing the crypto-service.

Configuration
=============

.. config:: Crypto configuration
    :id: CFG_CRYPTO
    :status: draft
    :cfg_type: file, env, argument

    See :ref:`RST Integration`.


Crypto API Components
=====================

.. sw_comp:: ara::crypto
       :id: SC_CRYPTO
       :status: accepted
       :includes: SC_CRYP_CRYPTOOBJECTUID

       This component represents the CryptoAPI common interfaces/classes.

       **IOInterface**
       Detailed Design: :cpp:class:`ara::crypto::IOInterfaceImpl`
       Provided Interface: :cpp:class:`ara::crypto::IOInterface`

       **VolatileTrustedContainer**
       Detailed Design: :cpp:class:`ara::crypto::VolatileTrustedContainerImpl`
       Provided Interface: :cpp:class:`ara::crypto::VolatileTrustedContainer`

       **Detailed Design**:
            - :cpp:func:`ara::crypto::LoadCryptoProvider`
            - :cpp:func:`ara::crypto::LoadKeyStorageProvider`
            - :cpp:func:`ara::crypto::LoadX509Provider`


.. sw_comp:: ara::crypto::CryptoObjectUid
       :id: SC_CRYP_CRYPTOOBJECTUID
       :status: accepted

       Structure class CryptoObjectUid implements unique identification of crypto-objects.

       Detailed Design: :cpp:class:`ara::crypto::CryptoObjectUid`


Namespace ara::crypto::cryp
---------------------------

.. sw_comp:: ara::crypto::cryp
       :id: SC_CRYPTO_CRYP
       :status: accepted
       :includes: SC_CRYP_AUTHCIPHERIMPL, SC_CRYP_DECRYPTPRIVATEIMPL, SC_CRYP_ENCRYPTPUBLICIMPL, SC_CRYP_HASHFCNIMPL,
                  SC_CRYP_KEYAGREEIMPL, SC_CRYP_KEYDECAPSULATORIMPL, SC_CRYP_KEYDERIVEIMPL, SC_CRYP_KEYENCAPSULATORIMPL,
                  SC_CRYP_MSGAUTHIMPL, SC_CRYP_RNGIMPL, SC_CRYP_SIGNERPRIVATEIMPL,
                  SC_CRYP_STREAMCIPHERIMPL, SC_CRYP_SYMCIPHERIMPL, SC_CRYP_SYMKEYWRAPIMPL, SC_CRYP_VERIFIERPUBLICIMPL,
				  SC_CRYP_PRIVATEKEYIMPL, SC_CRYP_PUBLICKEYIMPL, SC_CRYP_SYMMETRICKEYIMPL, SC_CRYP_CRYPTOPROVIDERIMPL,
                  SC_CRYP_CRYPTOPRIMITIVEIDIMPL, SC_CRYP_SECRETSEEDIMPL, SC_CRYP_BLOCKSVCIMPL, SC_CRYP_CRYPTOSVCIMPL,
                  SC_CRYP_DIGESTSVCIMPL, SC_CRYP_EXTENSIONSVCIMPL, SC_CRYP_SIGNATURESVCIMPL, SC_CRYP_SIGNATUREIMPL

       This component is responsible handling for Cryptographic interfaces

       .. uml:: /docs/architecture/api/svc_crypto_cryp.plantuml

CryptoProviderImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::CryptoProviderImpl
       :id: SC_CRYP_CRYPTOPROVIDERIMPL
       :status: accepted

       This component implements the CryptoProvider interface, which is the factory for all other cryptographic transformation contexts.

       .. uml::

           component CryptoProviderImpl
           component CryptoProviderHandler
           interface CryptoProvider
           CryptoProvider <|-[dashed]- CryptoProviderImpl : implements
           CryptoProviderHandler --* CryptoProviderImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::CryptoProviderImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::CryptoProvider`

CryptoPrimitiveIdImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::CryptoPrimitiveIdImpl
       :id: SC_CRYP_CRYPTOPRIMITIVEIDIMPL
       :status: accepted

       This component implements the CryptoPrimitiveId interface.

       .. uml::

           component CryptoPrimitiveIdImpl
           interface CryptoPrimitiveId
           CryptoPrimitiveId <|-[dashed]- CryptoPrimitiveIdImpl : implements

       Detailed Design: :cpp:class:`ara::crypto::cryp::CryptoPrimitiveIdImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::CryptoPrimitiveId`



SignatureImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::SignatureImpl
       :id: SC_CRYP_SIGNATUREIMPL
       :status: accepted

       This component implements the Signature interface.

       .. uml::

           component SignatureImpl
           interface Signature
           Signature <|-[dashed]- SignatureImpl : implements

       Detailed Design: :cpp:class:`ara::crypto::cryp::SignatureImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::Signature`


DigestServiceImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::DigestServiceImpl
       :id: SC_CRYP_DIGESTSVCIMPL
       :status: accepted

       This component implements the DigestService interface.

       .. uml::

           component DigestServiceImpl
           interface DigestService
           DigestService <|-[dashed]- DigestServiceImpl : implements

       Detailed Design: :cpp:class:`ara::crypto::cryp::DigestServiceImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::DigestService`



BlockServiceImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::BlockServiceImpl
       :id: SC_CRYP_BLOCKSVCIMPL
       :status: accepted

       This component implements the BlockService interface.

       .. uml::

           component BlockServiceImpl
           interface BlockService
           BlockService <|-[dashed]- BlockServiceImpl : implements

       Detailed Design: :cpp:class:`ara::crypto::cryp::BlockServiceImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::BlockService`

CryptoServiceImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::CryptoServiceImpl
       :id: SC_CRYP_CRYPTOSVCIMPL
       :status: accepted

       This component implements the CryptoService interface.

       .. uml::

           component CryptoServiceImpl
           interface CryptoService
           CryptoService <|-[dashed]- CryptoServiceImpl : implements

       Detailed Design: :cpp:class:`ara::crypto::cryp::CryptoServiceImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::CryptoService`


ExtensionServiceImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::ExtensionServiceImpl
       :id: SC_CRYP_EXTENSIONSVCIMPL
       :status: accepted

       This component implements the ExtensionService interface.

       .. uml::

           component ExtensionServiceImpl
           interface ExtensionService
           ExtensionService <|-[dashed]- ExtensionServiceImpl : implements

       Detailed Design: :cpp:class:`ara::crypto::cryp::ExtensionServiceImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::ExtensionService`


SignatureServiceImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::SignatureServiceImpl
       :id: SC_CRYP_SIGNATURESVCIMPL
       :status: accepted

       This component implements the SignatureService interface.

       .. uml::

           component SignatureServiceImpl
           interface SignatureService
           SignatureService <|-[dashed]- SignatureServiceImpl : implements

       Detailed Design: :cpp:class:`ara::crypto::cryp::SignatureServiceImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::SignatureService`


SecretSeedImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::SecretSeedImpl
       :id: SC_CRYP_SECRETSEEDIMPL
       :status: accepted

       This component implements the SecretSeed interface.

       .. uml::

           component SecretSeedImpl
           interface SecretSeed
           SecretSeed <|-[dashed]- SecretSeedImpl : implements

       Detailed Design: :cpp:class:`ara::crypto::cryp::SecretSeedImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::SecretSeed`


AuthCipherCtxImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::AuthCipherCtxImpl
       :id: SC_CRYP_AUTHCIPHERIMPL
       :status: accepted

       This component implements authenticated encryption primitives.

       .. uml::

           component AuthCipherCtxImpl
           component AuthCipherCtxHandler
           interface AuthCipherCtx
           AuthCipherCtx <|-[dashed]- AuthCipherCtxImpl : implements
           AuthCipherCtxHandler --* AuthCipherCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::AuthCipherCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::AuthCipherCtx`

DecryptorPrivateCtxImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::DecryptorPrivateCtxImpl
       :id: SC_CRYP_DECRYPTPRIVATEIMPL
       :status: accepted

       This component implements authenticated encryption primitives.

       .. uml::

           component DecryptorPrivateCtxImpl
           component EncryptorDecryptorCtxHandler
           interface DecryptorPrivateCtx
           DecryptorPrivateCtx <|-[dashed]- DecryptorPrivateCtxImpl : implements
           EncryptorDecryptorCtxHandler --* DecryptorPrivateCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::DecryptorPrivateCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::DecryptorPrivateCtx`


EncryptorPublicCtxImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::DecryptorPrivateCtxImpl
       :id: SC_CRYP_ENCRYPTPUBLICIMPL
       :status: accepted

       This component implements authenticated encryption primitives.

       .. uml::

           component EncryptorPublicCtxImpl
           component EncryptorDecryptorCtxHandler
           interface EncryptorPublicCtx
           EncryptorPublicCtx <|-[dashed]- EncryptorPublicCtxImpl : implements
           EncryptorDecryptorCtxHandler --* EncryptorPublicCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::EncryptorPublicCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::EncryptorPublicCtx`


HashFunctionCtxImpl
````````````````````````
.. sw_comp:: ara::crypto::cryp::HashFunctionCtxImpl
       :id: SC_CRYP_HASHFCNIMPL
       :status: accepted

       This component implements hashing primitives.

       .. uml::

           component HashFunctionCtxImpl
           component HashFunctionCtxHandler
           interface HashFunctionCtx
           HashFunctionCtx <|-[dashed]- HashFunctionCtxImpl : implements
           HashFunctionCtxHandler --* HashFunctionCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::HashFunctionCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::HashFunctionCtx`


KeyAgreementPrivateCtxImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::KeyAgreementPrivateCtxImpl
       :id: SC_CRYP_KEYAGREEIMPL
       :status: accepted

       This component implements key agreement protocols.

       .. uml::

           component KeyAgreementPrivateCtxImpl
           component KeyAgreementPrivateCtxHandler
           interface KeyAgreementPrivateCtx
           KeyAgreementPrivateCtx <|-[dashed]- KeyAgreementPrivateCtxImpl : implements
           KeyAgreementPrivateCtxHandler --* KeyAgreementPrivateCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::KeyAgreementPrivateCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::KeyAgreementPrivateCtx`


KeyDecapsulatorPrivateCtxImpl
``````````````````````````````
.. sw_comp:: ara::crypto::cryp::KeyDecapsulatorPrivateCtxImpl
       :id: SC_CRYP_KEYDECAPSULATORIMPL
       :status: accepted

       This component implements key derivation primitives.

       .. uml::

           component KeyDecapsulatorPrivateCtxImpl
           component KeyDecapsulatorPrivateCtxHandler
           interface KeyDecapsulatorPrivateCtx
           KeyDecapsulatorPrivateCtx <|-[dashed]- KeyDecapsulatorPrivateCtxImpl : implements
           KeyDecapsulatorPrivateCtxHandler --* KeyDecapsulatorPrivateCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::KeyDecapsulatorPrivateCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::KeyDecapsulatorPrivateCtx`


KeyDerivationFunctionCtxImpl
``````````````````````````````
.. sw_comp:: ara::crypto::cryp::KeyDerivationFunctionCtxImpl
       :id: SC_CRYP_KEYDERIVEIMPL
       :status: accepted

       This component implements key derivation primitives.

       .. uml::

           component KeyDerivationFunctionCtxImpl
           component KeyDerivationFunctionCtxHandler
           interface KeyDerivationFunctionCtx
           KeyDerivationFunctionCtx <|-[dashed]- KeyDerivationFunctionCtxImpl : implements
           KeyDerivationFunctionCtxHandler --* KeyDerivationFunctionCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::KeyDerivationFunctionCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::KeyDerivationFunctionCtx`


KeyEncapsulatorPublicCtxImpl
``````````````````````````````
.. sw_comp:: ara::crypto::cryp::KeyEncapsulatorPublicCtxImpl
       :id: SC_CRYP_KEYENCAPSULATORIMPL
       :status: accepted

       This component implements key derivation primitives.

       .. uml::

           component KeyEncapsulatorPublicCtxImpl
           component KeyEncapsulatorPublicCtxHandler
           interface KeyEncapsulatorPublicCtx
           KeyEncapsulatorPublicCtx <|-[dashed]- KeyEncapsulatorPublicCtxImpl : implements
           KeyEncapsulatorPublicCtxHandler --* KeyEncapsulatorPublicCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::KeyEncapsulatorPublicCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::KeyEncapsulatorPublicCtx`


MessageAuthnCodeCtxImpl
````````````````````````
.. sw_comp:: ara::crypto::cryp::MessageAuthnCodeCtxImpl
       :id: SC_CRYP_MSGAUTHIMPL
       :status: accepted

       This component implements symmetric message authentication code generation and verification.

       .. uml::

           component MessageAuthnCodeCtxImpl
           component MessageAuthnCodeCtxHandler
           interface MessageAuthnCodeCtx
           MessageAuthnCodeCtx <|-[dashed]- MessageAuthnCodeCtxImpl : implements
           MessageAuthnCodeCtxHandler --* MessageAuthnCodeCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::MessageAuthnCodeCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::MessageAuthnCodeCtx`


MsgRecoveryPublicCtxImpl
````````````````````````
.. sw_comp:: ara::crypto::cryp::MsgRecoveryPublicCtxImpl
       :id: SC_CRYP_MSGRECOVERYIMPL
       :status: draft

       This component implements asymmetric signature verification with message recovery.

       .. uml::

           component MsgRecoveryPublicCtxImpl
           component MsgRecoveryPublicCtxHandler
           interface MsgRecoveryPublicCtx
           MsgRecoveryPublicCtx <|-[dashed]- MsgRecoveryPublicCtxImpl : implements
           MsgRecoveryPublicCtxHandler --* MsgRecoveryPublicCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::MsgRecoveryPublicCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::MsgRecoveryPublicCtx`

RandomGeneratorCtxImpl
````````````````````````
.. sw_comp:: ara::crypto::cryp::RandomGeneratorCtxImpl
    :id: SC_CRYP_RNGIMPL
    :status: accepted

    This component generates secure random numbers.

    .. uml::

           component RandomGeneratorCtxImpl
           component RandomGeneratorCtxHandler
           interface RandomGeneratorCtx
           RandomGeneratorCtx <|-[dashed]- RandomGeneratorCtxImpl : implements
           RandomGeneratorCtxHandler --* RandomGeneratorCtxImpl : aggregates

    Detailed Design: :cpp:class:`ara::crypto::cryp::RandomGeneratorCtxImpl`

    Provided Interface: :cpp:class:`ara::crypto::cryp::RandomGeneratorCtx`


SigEncodePrivateCtxImpl
````````````````````````
.. sw_comp:: ara::crypto::cryp::SigEncodePrivateCtxImpl
       :id: SC_CRYP_SIGENCODEIMPL
       :status: draft

       This component implements signature generation with message encoding.

       .. uml::

           component SigEncodePrivateCtxImpl
           component SigEncodePrivateCtxHandler
           interface SigEncodePrivateCtx
           SigEncodePrivateCtx <|-[dashed]- SigEncodePrivateCtxImpl : implements
           SigEncodePrivateCtxHandler --* SigEncodePrivateCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::SigEncodePrivateCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::SigEncodePrivateCtx`


SignerPrivateCtxImpl
````````````````````````
.. sw_comp:: ara::crypto::cryp::SignerPrivateCtxImpl
       :id: SC_CRYP_SIGNERPRIVATEIMPL
       :status: accepted

       This component implements asymmetric signature generation (signing).

       .. uml::

           component SignerPrivateCtxImpl
           component SignerPrivateCtxHandler
           interface SignerPrivateCtx
           SignerPrivateCtx <|-[dashed]- SignerPrivateCtxImpl : implements
           SignerPrivateCtxHandler --* SignerPrivateCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::SignerPrivateCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::SignerPrivateCtx`

StreamCipherCtxImpl
````````````````````````
.. sw_comp:: ara::crypto::cryp::StreamCipherCtxImpl
       :id: SC_CRYP_STREAMCIPHERIMPL
       :status: accepted

       This component implements symmetric stream cipher transformations.

       .. uml::

           component StreamCipherCtxImpl
           component StreamCipherCtxHandler
           interface StreamCipherCtx
           StreamCipherCtx <|-[dashed]- StreamCipherCtxImpl : implements
           StreamCipherCtxHandler --* StreamCipherCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::StreamCipherCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::StreamCipherCtx`


SymmetricBlockCipherCtxImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::SymmetricBlockCipherCtxImpl
       :id: SC_CRYP_SYMCIPHERIMPL
       :status: accepted

       This component implements symmetric block cipher transformations.

       .. uml::

           component SymmetricBlockCipherCtxImpl
           component SymmetricBlockCipherCtxHandler
           interface SymmetricBlockCipherCtx
           SymmetricBlockCipherCtx <|-[dashed]- SymmetricBlockCipherCtxImpl : implements
           SymmetricBlockCipherCtxHandler --* SymmetricBlockCipherCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::SymmetricBlockCipherCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::SymmetricBlockCipherCtx`


SymmetricKeyWrapperCtxImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::SymmetricKeyWrapperCtxImpl
       :id: SC_CRYP_SYMKEYWRAPIMPL
       :status: accepted

       This component implements symmetric key wrapping protocols.

       .. uml::

           component SymmetricKeyWrapperCtxImpl
           component SymmetricKeyWrapperCtxHandler
           interface SymmetricKeyWrapperCtx
           SymmetricKeyWrapperCtx <|-[dashed]- SymmetricKeyWrapperCtxImpl : implements
           SymmetricKeyWrapperCtxHandler --* SymmetricKeyWrapperCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::SymmetricKeyWrapperCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::SymmetricKeyWrapperCtx`


VerifierPublicCtxImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::VerifyPublicCtxImpl
       :id: SC_CRYP_VERIFIERPUBLICIMPL
       :status: accepted

       This component implements asymmetric signature verification.

       .. uml::

           component VerifierPublicCtxImpl
           component VerifierPublicCtxHandler
           interface VerifierPublicCtx
           VerifierPublicCtx <|-[dashed]- VerifierPublicCtxImpl : implements
           VerifierPublicCtxHandler --* VerifierPublicCtxImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::VerifierPublicCtxImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::VerifierPublicCtx`

PrivateKeyImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::PrivateKeyImpl
       :id: SC_CRYP_PRIVATEKEYIMPL
       :status: accepted

       This component enables access to loaded key.
       This component aggregates the CryptoObjectHandler which is used for the further IPC communication.
       This component aggregates the RestrictedUseObjectImpl which is a implementation of the RestrictedUseObject interface.
       This component implements the PrivateKey as an interface which is Autosar defined.

       .. uml::

           component PrivateKeyImpl
           component RestrictedUseObjectImpl
           component CryptoObjectHandler
           interface PrivateKey
           PrivateKey <|-[dashed]- PrivateKeyImpl : implements
           CryptoObjectHandler --* PrivateKeyImpl : aggregates
           RestrictedUseObjectImpl --* PrivateKeyImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::PrivateKeyImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::PrivateKey`

PublicKeyImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::PrivateKeyImpl
       :id: SC_CRYP_PUBLICKEYIMPL
       :status: accepted

       This component enables access to loaded key.
       This component aggregates the CryptoObjectHandler which is used for the further IPC communication.
       This component aggregates the RestrictedUseObjectImpl which is a implementation of the RestrictedUseObject interface.
       This component implements the PublicKey as an interface which is Autosar defined.

       .. uml::

           component PublicKeyImpl
           component RestrictedUseObjectImpl
           component CryptoObjectHandler
           interface PublicKey
           PublicKey <|-[dashed]- PublicKeyImpl : implements
           CryptoObjectHandler --* PublicKeyImpl : aggregates
           RestrictedUseObjectImpl --* PublicKeyImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::PublicKeyImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::PublicKey`

SymmetricKeyImpl
```````````````````````````
.. sw_comp:: ara::crypto::cryp::SymmetricKeyImpl
       :id: SC_CRYP_SYMMETRICKEYIMPL
       :status: accepted

       This component enables access to loaded key.
       This component aggregates the CryptoObjectHandler which is used for the further IPC communication.
       This component aggregates the RestrictedUseObjectImpl which is a implementation of the RestrictedUseObject interface.
       This component implements the SymmetricKey as an interface which is Autosar defined.

       .. uml::

           component SymmetricKeyImpl
           component RestrictedUseObjectImpl
           component CryptoObjectHandler
           interface PrivateKey
           PublicKey <|-[dashed]- SymmetricKeyImpl : implements
           CryptoObjectHandler --* SymmetricKeyImpl : aggregates
           RestrictedUseObjectImpl --* SymmetricKeyImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::cryp::SymmetricKeyImpl`

       Provided Interface: :cpp:class:`ara::crypto::cryp::SymmetricKey`

Namespace ara::crypto::keys
---------------------------

.. sw_comp:: ara::crypto::keys
              :id: SC_CRYPTO_KEYS
              :status: accepted
              :includes: SC_KEYS_KEYSLOTIMPL, SC_KEYS_KEYSTORAGEPROVIDERIMPL

              This component is responsible for handling KeyManagement interfaces in crypto library

              .. uml:: /docs/architecture/api/sc_crypto_keys/Component.plantuml

              **Provided Interface**
              - :cpp:class:`ara::crypto::keys::KeySlot`
              - :cpp:class:`ara::crypto::keys::KeyStorageProvider`

              - or ``.. uml::``

              .. uml:: /docs/architecture/api/sc_crypto_keys/Interfaces.plantuml

              - Types
              - :cpp:class:`ara::crypto::keys::KeySlotContentProps`
              - :cpp:class:`ara::crypto::keys::KeySlotPrototypeProps`

              **Detailed Design**
              - :cpp:class:`ara::crypto::keys::KeySlotImpl`
              - :cpp:class:`ara::crypto::keys::KeyStorageProviderImpl`

              **Sequence Diagram**

              .. uml:: /docs/architecture/api/sc_crypto_keys/Sequence.plantuml

KeySlotImpl
```````````````````````````
.. sw_comp:: ara::crypto::keys::KeySlotImpl
       :id: SC_KEYS_KEYSLOTIMPL
       :status: accepted

       This component enables access to a physical key-slot.
       This component aggregates the KeySlotHandler which is used for the further IPC communication.
       This component implements the KeySlot as an interface which is Autosar defined.

       .. uml::

           component KeySlotImpl
           component KeySlotHandler
           interface KeySlot
           KeySlot <|-[dashed]- KeySlotImpl : implements
           KeySlotHandler --* KeySlotImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::keys::KeySlotImpl`

       Provided Interface: :cpp:class:`ara::crypto::keys::KeySlot`

KeyStorageProviderImpl
```````````````````````````
.. sw_comp:: ara::crypto::keys::KeyStorageProviderImpl
       :id: SC_KEYS_KEYSTORAGEPROVIDERIMPL
       :status: accepted

       This component enables access to a physical key-slot.
       This component aggregates the KeyStorageProviderHandler which is used for the further IPC communication.
       This component implements the KeyStorageProvider as an interface which is Autosar defined.

       .. uml::

           component KeyStorageProviderImpl
           component KeyStorageProviderHandler
           interface KeyStorageProvider
           KeyStorageProvider <|-[dashed]- KeyStorageProviderImpl : implements
           KeyStorageProviderHandler --* KeyStorageProviderImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::keys::KeyStorageProviderImpl`

       Provided Interface: :cpp:class:`ara::crypto::keys::KeyStorageProvider`


namespace ara::crypto::x509
---------------------------

.. sw_comp:: ara::crypto::x509
              :id: SC_CRYPTO_X509
              :status: accepted
              :includes: SC_X509_X509PROVIDERIMPL, SC_X509_CERTIFICATEIMPL, SC_X509_X509DNIMPL, SC_X509_X509PUBLICKEYINFOIMPL

              This component is responsible for X509 Certificate handling interfaces

              .. uml:: /docs/architecture/api/sc_crypto_x509/Component.plantuml

              **Provided Interface**
              ``.. uml::``

              .. uml:: /docs/architecture/api/sc_crypto_x509/Interfaces.plantuml

              - Types

              **Detailed Design**
              - :cpp:class:`ara::crypto::x509::X509ProviderImpl`
              - :cpp:class:`ara::crypto::x509::CertificateImpl`
              - :cpp:class:`ara::crypto::x509::X509DNImpl`
              - :cpp:class:`ara::crypto::x509::X509PublicKeyInfoImpl`


              **Sequence Diagram**

              .. uml:: /docs/architecture/api/sc_crypto_x509/Sequence.plantuml


X509ProviderImpl
```````````````````````````
.. sw_comp:: ara::crypto::x509::X509ProviderImpl
       :id: SC_X509_X509PROVIDERIMPL
       :status: accepted

       This component implements the X509ProviderImpl interface

       .. uml::

           component X509ProviderImpl
           component X509ProviderHandler
           interface X509Provider
           X509Provider <|-[dashed]- X509ProviderImpl : implements
           X509ProviderHandler --* X509ProviderImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::x509::X509ProviderImpl`

       Provided Interface: :cpp:class:`ara::crypto::x509::X509Provider`

CertificateImpl
```````````````````````````
.. sw_comp:: ara::crypto::x509::CertificateImpl
       :id: SC_X509_CERTIFICATEIMPL
       :status: accepted

       This component implements the CertificateImpl interface

       .. uml::

           component CertificateImpl
           component CertificateHandler
           interface Certificate
           Certificate <|-[dashed]- CertificateImpl : implements
           CertificateHandler --* CertificateImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::x509::CertificateImpl`

       Provided Interface: :cpp:class:`ara::crypto::x509::Certificate`


X509DNImpl
```````````````````````````
.. sw_comp:: ara::crypto::x509::X509DNImpl
       :id: SC_X509_X509DNIMPL
       :status: accepted

       This component implements the X509DNImpl interface

       .. uml::

           component X509DNImpl
           ' component X509DNHandler
           interface X509DN
           X509DN <|-[dashed]- X509DNImpl : implements
           ' X509DNHandler --* X509DNImpl : aggregates

       Detailed Design: :cpp:class:`ara::crypto::x509::X509DNImpl`

       Provided Interface: :cpp:class:`ara::crypto::x509::X509DN`


X509PublicKeyInfoImpl
```````````````````````````
.. sw_comp:: ara::crypto::x509::X509PublicKeyInfoImpl
       :id: SC_X509_X509PUBLICKEYINFOIMPL
       :status: accepted

       This component implements the X509PublicKeyInfoImpl interface

       .. uml::

           component X509PublicKeyInfoImpl
           interface X509PUBLICKEYINFO
           X509PUBLICKEYINFO <|-[dashed]- X509PublicKeyInfoImpl : implements

       Detailed Design: :cpp:class:`ara::crypto::x509::X509PublicKeyInfoImpl`

       Provided Interface: :cpp:class:`ara::crypto::x509::X509PublicKeyInfo`


Crypto Daemon Components
========================

sc_svc_keys
---------------
.. sw_comp:: svc::crypto::ksp
       :id:  SC_SVC_KEYS
       :status: accepted

        This component manages all the keys related functionality.

       .. uml:: /docs/architecture/daemon/sc_svc_keys/CompKeys.plantuml


       **Provided Interface**:
            - :cpp:class:`svc::crypto::ksp::IKeyStorageProvider`
            - :cpp:class:`svc::crypto::handlers::Handler`

       **Detailed Design**:
            - :cpp:class:`svc::crypto::ksp::KeyStorageProvider`
            - :cpp:class:`svc::crypto::handlers::KeySlot`
            - :cpp:class:`svc::crypto::handlers::KeyStorageProvider`

       .. uml:: /docs/architecture/daemon/sc_svc_keys/Interface.plantuml


sc_svc_x509
---------------
.. sw_comp:: svc::crypto::X509Provider
       :id: SC_SVC_X509
       :status: accepted

       This component within crypto daemon provides x509 certificate related functionality

       .. uml:: /docs/architecture/daemon/sc_svc_x509/x509-Component.plantuml

       The interface diagram of the handler of x509 provider as following

       .. uml:: /docs/architecture/daemon/sc_svc_x509/x509-Interfaces.plantuml

       **Sequence Diagram**


       .. uml:: /docs/architecture/daemon/sc_svc_x509/x509-SequenceX509Provider-1.plantuml

       .. uml:: /docs/architecture/daemon/sc_svc_x509/x509-SequenceX509Provider-2.plantuml

       .. uml:: /docs/architecture/daemon/sc_svc_x509/x509-SequenceX509Provider-3.plantuml

       .. uml:: /docs/architecture/daemon/sc_svc_x509/x509-SequenceX509Provider-4.plantuml

       .. uml:: /docs/architecture/daemon/sc_svc_x509/x509-SequenceX509Provider-5.plantuml

       .. uml:: /docs/architecture/daemon/sc_svc_x509/x509-SequenceX509Provider-6.plantuml

       .. uml:: /docs/architecture/daemon/sc_svc_x509/x509-SequenceCertificate.plantuml

sc_svc_config
----------------
.. sw_comp:: svc::crypto::config
       :id: SC_SVC_CONFIG
       :status: accepted

       This component is responsible handling the configuration of cryptographic services.

       .. uml:: /docs/architecture/config/CompConfig.plantuml

       Config sequence diagram for ConfigParser

       .. uml:: /docs/architecture/config/SC_SequenceFlatCfg.plantuml

       **Provided Interface**:
            - :cpp:class:`svc::crypto::config::IKeyManagerConfig`

       **Detailed Design**:
            - :cpp:class:`svc::crypto::config::FlatCfgParser`
            - :cpp:class:`svc::crypto::config::EcuCfgKeyManagerConfig`
            - :cpp:class:`svc::crypto::config::IKeyManagerConfig`

sc_svc_service
----------------
.. sw_comp:: svc::crypto::service
       :id: SC_SVC_SERVICE
       :status: accepted

       This component implements the startup routine of the crypto-service daemon and handles incoming connections.

       .. uml:: /docs/architecture/daemon/sc_svc_service.plantuml

sc_svc_crypto
----------------
.. sw_comp:: svc::crypto::handlers
       :id: SC_SVC_CRYPTO
       :status: accepted

       This component implements the handling of the loading Crypto Provider Instance

       .. uml:: /docs/architecture/daemon/sc_svc_crypto/crypto_provider_registry.plantuml

       The interface diagram of the handler of Crypto provider registry as following

       .. uml:: /docs/architecture/daemon/sc_svc_crypto/crypto_provider_registry_interfaces.plantuml

       **Provided Interface**:
            - :cpp:class:`svc::crypto::handlers::Handler`
            - :cpp:class:`svc::crypto::providers::CryptoProviderRegistry`

       **Detailed Design**:
            - :cpp:class:`svc::crypto::handlers::CryptoProviderRegistry`
            - :cpp:class:`svc::crypto::providers::CryptoProviderRegistry`

sc_svc_cryp_wolf
----------------
.. sw_comp:: svc::crypto::providers::wolfssl
       :id: SC_SVC_CRYP_WOLF
       :status: accepted

       This component implements all cryptoraphic transformations using WolfSSL library.

        .. uml:: /docs/architecture/daemon/sc_svc_cryp_wolf.plantuml

       Sequence diagram for KeyWrap/Unwrap usecase

       .. uml:: /docs/architecture/daemon/sc_svc_cryp_wolf_sequence.plantuml

       **Provided Interface**:
            - :cpp:class:`svc::crypto::providers::AuthCipher`
            - :cpp:class:`svc::crypto::providers::BlockCipher`
            - :cpp:class:`svc::crypto::providers::CryptoProvider`
            - :cpp:class:`svc::crypto::providers::DecryptorPrivate`
            - :cpp:class:`svc::crypto::providers::EncryptorPublic`
            - :cpp:class:`svc::crypto::providers::Factory`
            - :cpp:class:`svc::crypto::providers::HashFunc`
            - :cpp:class:`svc::crypto::providers::KeyAgree`
            - :cpp:class:`svc::crypto::providers::KeyDecapsulator`
            - :cpp:class:`svc::crypto::providers::KeyDerivFunc`
            - :cpp:class:`svc::crypto::providers::KeyEncapsulator`
            - :cpp:class:`svc::crypto::providers::KeyWrapper`
            - :cpp:class:`svc::crypto::providers::Mac`
            - :cpp:class:`svc::crypto::providers::MsgRecovery`
            - :cpp:class:`svc::crypto::providers::Rng`
            - :cpp:class:`svc::crypto::providers::SigEncode`
            - :cpp:class:`svc::crypto::providers::Signer`
            - :cpp:class:`svc::crypto::providers::StreamCipher`
            - :cpp:class:`svc::crypto::providers::Verifier`

       **Detailed Design**:
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::AuthCipherImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::BlockCipherImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::CryptoProviderImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::DecryptorPrivateImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::EncryptorPublicImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::Factory`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::HashFuncImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::KeyAgreeImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::KeyDecapsulatorImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::KeyDerivFuncImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::KeyEncapsulatorImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::KeyWrapperImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::MacImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::MsgRecoveryImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::RngImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::SigEncodeImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::SignerImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::StreamCipherImpl`
            - :cpp:class:`svc::crypto::providers::wolfcrypt_provider::VerifierImpl`


Crypto IPC Components
=====================

Crypto IPC is currently realized using UDS-SHM.
UDS-SHM stands for Unix Domain Sockets with Shared Memory.
However, this is a misnomer since it is true only on Linux.
On QNX, message passing is used instead of unix domain sockets.
We keep the name and it will be used to refer to the IPC variant which provides
inter-process communication.

Typically UDS-SHM is compiled in case the crypto-service daemon is executed in the same adaptive machine (protection domain).

.. sw_comp:: Crypto-IPC
       :id: SC_IPC
       :status: accepted

       The IPC component facilitates a cross-process communication between the crypto library and the crypto daemon.

       It provides the following communication approaches:

       - unix domain socket(Linux)/message passing(QNX) based communication for connection establishment and synchronization
       - Shared memory based communication for efficient transfer of data

       The connections are created as following:

       - Creation of a unix domain socket(Linux)/channel(QNX) as server-side endpoint listening for incoming connection requests
       - Handling of incoming connections and creation of connection-exclusive unix domain sockets(Linux)/channels(QNX) and shared memory regions
       - Client-side connection establishment utilizing unix domain sockets(Linux)/channels(QNX) and shared memory

       .. uml:: /docs/architecture/ipc_arc.plantuml

       **Provided Interface**:
              - :cpp:func:`ara::crypto::ipc::Connect`
              - :cpp:class:`ara::crypto::ipc::Connection`
              - :cpp:func:`ara::crypto::ipc::Listen`
              - :cpp:class:`ara::crypto::ipc::Listener`

       **Detailed Design**:
              - :cpp:class:`ara::crypto::ipc::udsshm::AcceptHandler`
              - :cpp:class:`ara::crypto::ipc::udsshm::ConnectionClient`
              - :cpp:class:`ara::crypto::ipc::udsshm::ConnectionId`
              - :cpp:class:`ara::crypto::ipc::udsshm::ConnectionImpl`
              - :cpp:class:`ara::crypto::ipc::udsshm::ConnectionServer`
              - :cpp:class:`ara::crypto::ipc::udsshm::ListenerImpl`
              - :cpp:class:`ara::crypto::ipc::udsshm::EventList`
              - :cpp:class:`ara::crypto::ipc::udsshm::Syscaller`
              - :cpp:class:`ara::crypto::ipc::udsshm::SyscallerImpl`



Public Interfaces
=================

Public CryptoAPI interfaces are standardized by AUTOSAR.
**This chapter shall include some auto-generated rst import for the purpose of linking.**

Note, current proposal is a horrible idea as it reduces interfaces to flat C-style function interfaces instead of reflecting the pure virtual class structure specified by AUTOSAR.
Similarly, it makes no sense to assign a status to an interface that is specified by AUTOSAR - all must be at least <implemented>.


namespace ara::crypto::cryp
---------------------------

The Crypto Library offers applications a standardized Adaptive AUTOSAR interface to cryptographic operations.

..
       _Public interfaces of crypto

LoadCryptoProvider
``````````````````
.. pub_if:: LoadCryptoProvider
	:id: PUB_LOADCRYPTOPROVIDER
	:status: accepted
	:realized_by: SC_CRYPTO

**Detailed Design**: :cpp:func:`ara::crypto::LoadCryptoProvider`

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
	:realized_by: SC_CRYP_PRIVATEKEYIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::PrivateKeyImpl`

PublicKey
`````````
.. pub_if:: PublicKey
	:id: PUB_PUBLICKEY
	:status: accepted
	:realized_by: SC_CRYP_PUBLICKEYIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::PublicKeyImpl`

SymmetricKey
````````````
.. pub_if:: SymmetricKey
	:id: PUB_SYMMETRICKEY
	:status: accepted
	:realized_by: SC_CRYP_SYMMETRICKEYIMPL

**Detailed Design**: :cpp:class:`ara::crypto::cryp::SymmetricKeyImpl`


namespace ara::crypto::keys
---------------------------

LoadKeyStorageProvider
```````````````````````````
.. pub_if:: LoadKeyStorageProvider
	:id: PUB_LOADKEYSTORAGEPROVIDER
	:status: accepted
	:realized_by: SC_CRYPTO

              Factory that creates or return existing single instance of the Key Storage Provider.

              **Detailed Design**: :cpp:func:`ara::crypto::LoadKeyStorageProvider`

..
       _Public interfaces of Keys

KeyStorageProvider
````````````````
.. pub_if:: KeyStorageProvider
	:id: PUB_KEYSTORAGEPROVIDER
	:status: accepted
	:realized_by: SC_CRYPTO_KEYS

              Key Storage Provider interface.

              Any object is uniquely identified by the combination of its UUID and type.

              HSMs/TPMs implementing the concept of "non-extractable keys" should use own copies of externally supplied crypto objects.

              A few software Crypto Providers can share single key slot if they support same format.

              **Detailed Design**: :cpp:class:`ara::crypto::keys::KeyStorageProviderImpl`

KeySlot
```````
.. pub_if:: KeySlot
	:id: PUB_KEYSLOT
	:status: accepted
	:realized_by: SC_CRYPTO_KEYS

              Key slot port-prototype interface.

              This class enables access to a physicl key-slot

              **Detailed Design**: :cpp:class:`ara::crypto::keys::KeySlotImpl`


namespace ara::crypto::x509
---------------------------

LoadX509Provider
```````````````````````````
.. pub_if:: LoadX509Provider
	:id: PUB_LOADX509PROVIDER
	:status: accepted
	:realized_by: SC_CRYPTO

              Factory that creates or return existing single instance of the X.509 Provider.

              X.509 Provider should use the default Crypto Provider for hashing and signature verification!

              Therefore when you load the X.509 Provider, in background it loads the default Crypto Provider too.

              **Detailed Design**: :cpp:func:`ara::crypto::LoadX509Provider`


..
       _Public interfaces of X509

X509Provider
````````````````
.. pub_if:: X509Provider
	:id: PUB_X509PROVIDER
	:status: accepted
	:realized_by: SC_CRYPTO_X509

              X.509 Provider interface.

              The X.509 Provider supports two internal storages: volatile (or session) and persistent.

              All X.509 objects created by the provider should have an actual reference to their parent X.509 Provider.

              The X.509 Provider can be destroyed only after destroying of all its daughterly objects.

              Each method of this interface that creates a X.509 object is non-constant, because any such creation increases a references counter of the X.509 Provider.

              **Detailed Design**: :cpp:class:`ara::crypto::x509::X509ProviderImpl`


Certificate
````````````````
.. pub_if:: Certificate
	:id: PUB_CERTIFICATE
	:status: accepted
	:realized_by: SC_CRYPTO_X509

              X.509 Certificate interface.

              **Detailed Design**: :cpp:class:`ara::crypto::x509::CertificateImpl`

X509DN
````````````````
.. pub_if:: X509DN
	:id: PUB_X509DN
	:status: accepted
	:realized_by: SC_CRYPTO_X509

              Interface of X.509 Distinguished Name (DN).

              **Detailed Design**: :cpp:class:`ara::crypto::x509::X509DNImpl`


X509PublicKeyInfo
````````````````
.. pub_if:: X509PublicKeyInfo
	:id: PUB_X509PUBLICKEYINFO
	:status: accepted
	:realized_by: SC_CRYPTO_X509

              X.509 Public Key Information interface.

              **Detailed Design**: :cpp:class:`ara::crypto::x509::X509PublicKeyInfoImpl`

BasicCertInfo
````````````````
.. pub_if:: BasicCertInfo
	:id: PUB_BASICCERTINFO
	:status: accepted
	:realized_by: SC_CRYPTO_X509

              Basic Certificate Information interface.

              **Detailed Design**: :cpp:class:`ara::crypto::x509::CertificateImpl`

X509Object
````````````````
.. pub_if:: X509Object
	:id: PUB_X509OBJECT
	:status: accepted
	:realized_by: SC_CRYPTO_X509

              Common interface of all objects created by X.509 Provider.

              **Detailed Design**
              - :cpp:class:`ara::crypto::x509::X509DNImpl`
              - :cpp:class:`ara::crypto::x509::CertificateImpl`


Exported Interfaces
-------------------
:download:`AR_20_11 Exported Interfaces <SEC_API_Documentation.pdf>`


Design Decisions
================

.. des_dec:: Importing of unprotected secret key-material
    :id: DD_VULNERABLE_KEY_IMPORT
    :status: accepted
    :relates_to: SC_CRYP_CRYPTOPROVIDERIMPL

    The CryptoAPI interface CryptoProvider::ImportPublicObject() shall allow importing plain-text key-material.
    Application requests are routed to the concrete CryptoProvider implementation within the crypto-service daemon, who can then decide to reject (kUnsupported) or fulfill them.
    The default software CryptoProvider (WolfCrypt) shall support this feature for testing purposes.

    It is highly discouraged to deploy this feature into a productive ECU context!
    If absolutely necessary, a risk assessment in the context of the concrete project should be executed and appropriate countermeasures applied.
    (for example: restrictions in the respective CryptoProvider as to what operations are allowed with keys imported in this way)

    This decision is made to support certain customer use cases where secret key-material must be imported as plain-text into the persistent key-store or for runtime (session) key-usage.

    - Class reference :
    - :cpp:class:`ara::crypto::cryp::CryptoProvider`


.. des_dec:: Generic Grouped Alg Id For Key Import do not support Signature Alg id and Signature Import
    :id: DD_GENERIC_GROUPED_KEY_ALG_ID
    :status: accepted
    :relates_to: SC_CRYPTO_CRYP

    The import Object interfaces support only Key/Seed import. Importing a signature object is not supported. ara:crypto: does not consider it to be a valid use case. Temporary storage of signature object will be supported and the object has to be stored with the Context specific AlgId (Signature AlgId). (Currently ara:crypto FC has Context Specific Alg Ids and grouped Generic Key Alg Ids. Context Specific Alg ids are to create the contexts. Grouped Key Alg ids are present in the key objects and only contains Information on the key alg id. Signature AlgIds need more information than just the Key AlgId, Example: Key/Generic AlgId: kRsa3072; Signature/Context Specific AlgId: RSASSA_PKCS1_v1_5_SHA_256_RSA_2048)

    - Class reference :
    - :cpp:class:`ara::crypto::cryp::CryptoProvider`

.. des_dec:: Crypto Daemon Exit Handling when Configuration Parsing fail for flatcfg variant
    :id: DD_DAEMON_EXIT_HANDLING_CONFIG_FAILURE
    :status: accepted
    :relates_to: SC_SVC_CONFIG

    The Crypto Daemon always expects a valid configuration file. Invalid configuration is considered a security breach and the Daemon is exited. If Config parse fails crypto do not support key-less operations also (Configuration is expected to contain other crypto specific configurations and not just the keyslots)
    - Reference : function main.

.. des_dec:: Process separation between Crypto-Service and Crypto-Users
    :id: DD_PROCESS_SEPARATION
    :status: accepted
    :relates_to: SC_IPC

    Key material shall be isolated from the user (Adaptive Applications).
    In order to accomplish this isolation, the crypto functionalities are split up into to two binaries.
    An library containing the Crypto API, which allows the user to utilize any crypto functionalities.
    And a daemon, which performs the actual crypto operations and makes use of the key material.
    Both elements are executed in separate processes.
    The libarary is running as part of the application process, while the daemon runs as a separate process.
    The key material does not leave the daemon process and is thus not exposed to the user.
    The IPC component facilitates this separation between library and daemon and by allowing a communication between both.


.. des_dec:: Generic design decision for cryp namespace(ara::crypto::cryp)
    :id: DD_GENERIC_API_CRYP
    :status: accepted
    :relates_to: SC_CRYPTO_CRYP,SC_CRYP_AUTHCIPHERIMPL,SC_CRYP_BLOCKSVCIMPL,SC_CRYP_CRYPTOPRIMITIVEIDIMPL,SC_CRYP_CRYPTOPROVIDERIMPL,SC_CRYP_CRYPTOSVCIMPL,SC_CRYP_DECRYPTPRIVATEIMPL,SC_CRYP_DIGESTSVCIMPL,SC_CRYP_ENCRYPTPUBLICIMPL,SC_CRYP_EXTENSIONSVCIMPL,SC_CRYP_HASHFCNIMPL,SC_CRYP_KEYAGREEIMPL,SC_CRYP_KEYDECAPSULATORIMPL,SC_CRYP_KEYDERIVEIMPL,SC_CRYP_KEYENCAPSULATORIMPL,SC_CRYP_PRIVATEKEYIMPL,SC_CRYP_PUBLICKEYIMPL,SC_CRYP_SYMMETRICKEYIMPL,SC_CRYP_MSGAUTHIMPL,SC_CRYP_RNGIMPL,SC_CRYP_SECRETSEEDIMPL,SC_CRYP_SIGNATUREIMPL,SC_CRYP_SIGNATURESVCIMPL,SC_CRYP_SIGNERPRIVATEIMPL,SC_CRYP_STREAMCIPHERIMPL,SC_CRYP_SYMCIPHERIMPL,SC_CRYP_SYMKEYWRAPIMPL,SC_CRYP_VERIFIERPUBLICIMPL, SC_SVC_CRYP_WOLF

    This is responsible for handling the CryptoAPI interfaces from the cryp namespace.
    Segregation of components based on Autosar namespaces.

.. des_dec:: Generic design decision for common namespace(ara::crypto)
    :id: DD_GENERIC_API_CMN
    :status: accepted
    :relates_to: SC_CRYPTO, SC_CRYP_CRYPTOOBJECTUID, SC_SVC_SERVICE

    This is responsible for handling the CryptoAPI interfaces from the common namespace.
    Segregation of components based on Autosar namespaces.


.. des_dec:: Generic design decision for keys namespace(ara::crypto::keys)
    :id: DD_GENERIC_KEYS
    :status: accepted
    :relates_to: SC_CRYPTO_KEYS, SC_KEYS_KEYSLOTIMPL, SC_KEYS_KEYSTORAGEPROVIDERIMPL, SC_SVC_KEYS, SC_SVC_CONFIG

    Under Crypto Library this is responsible for handling KeyManagement interfaces.
    Segregation of components based on Autosar namespaces.


.. des_dec:: Generic design decision for x509 namespace(ara::crypto::x509)
    :id: DD_GENERIC_CERTIFICATES
    :status: accepted
    :relates_to: SC_X509_X509PROVIDERIMPL, SC_X509_CERTIFICATEIMPL, SC_X509_X509DNIMPL, SC_X509_X509PUBLICKEYINFOIMPL, SC_X509_CERTIFICATES, SC_SVC_X509

    Is responsible for X509 Certificate handling interfaces.
    Option:1 In Library(CertificateImpl, X509ProviderImpl, X509DNImpl, X509PublicKeyInfoImpl) provide the interface to Application.
    Option:2 Alternatively, Dameon can directly process the request from user without Library. But its create the security breach.
    CertificateImpl responsible to provide the certificate related informations to the Application.
    X509ProviderImpl mainly responsible to parse, import, load and verify the certificate.
    X509DNImpl responsible to set and get the attribute of Distinguished Name.
    X509PublicKeyInfoImpl responsible to get public key and key related infromations.
    This Library(Option1) interface decision made due to safety requirements, Application should not directly access the Dameon.
    Application provide the request to Library and Library only make the request to crypto dameon.
    This fulfills safety requirements as well as security requirements.
    Segregation of components based on Autosar namespaces.

.. des_dec:: Usage of the persistent key-material in the Cryptographic operation
    :id: DD_CRYPTO_KEY_MATERIAL_USAGE
    :status: accepted
    :relates_to: SC_SVC_CONFIG

    In order to load the key-slot and use the persistent key-material in the Cryptographic operation, corresponding key-slot should be configured.

.. des_dec:: Crypto mandatory configuration
    :id: DD_CRYPTO_MANDATORY_CONFIG
    :status: accepted
    :relates_to: SC_SVC_CONFIG

    Atleast one SoftwareCluster, CryptoModuleInstantiation and CryptoProvider shall be configured.

.. des_dec:: Crypto Daemon configuration variants
    :id: DD_DAEMON_CONFIG_VARIANTS
    :status: accepted
    :relates_to: SC_SVC_CONFIG

    The Crypto Daemon can be used with two different configuration variants ('ecucfg' and 'seccfg'). A specific variant is selected when the Daemon is started.
    Crypto Daemon shall be started with flag `-k` as 'ecucfg' or 'seccfg'. If '-k' flag is not used, Crypto Daemon exits with parser error
    When using the ecucfg variant, a flatcfg binary shall be present in /opt/vrte/crypto_daemon/etc (alternatively, this path can be configured via the environment variable ECUCFG_ENV_VAR_ROOTFOLDER). If not present, Crypto Daemon exits with parser error

.. des_dec:: Start of Crypto Daemon with -c flag
    :id: DD_DAEMON_CONFIG_C_FLAG
    :status: accepted
    :relates_to: SC_SVC_CONFIG

    If any X509 feature is used, Crypto Daemon shall be started with flag `-c` and it must point to the location of the certstore.

.. des_dec:: Usage of QNX message passing
    :id: DD_IPC_QNXMP
    :status: accepted
    :relates_to: SC_IPC, RS_SAF_10014, RS_SAF_00001

    Due to safety requirements on QNX targets the Unix Domain Sockets library cannot be used as it is not safety certified. Therefore, we use QNX message passing (QNX-MP) for QNX builds. This fulfills safety requirements as well as security requirements (caller identification).

.. des_dec:: Start of Crypto Daemon to be continued when encountering unloadable or erronous dynamic crypto provider libraries
    :id: DD_DYNAMICLOADING_INIT_RETURN
    :status: accepted
    :relates_to: SC_SVC_CRYPTO

    The startup of the Crypto Daemon will be continued when encountering unloadable or erronous dynamic crypto provider libraries.
    CryptoProviderRegistry Init() function will not return false as an error indicator which would cause the startup of the crypto daemon
    to be stopped.
    The decision was made to enable applications to work, which are unaffected by the problematic crypto provider libraries.
    Applications, which need the problematic crypto provider libraries, will be unable to run and  will presumably stop during the error
    handling of the API call LoadCryptoProvider().

.. des_dec:: Start of Crypto Daemon with -p flag
    :id: DD_DAEMON_CONFIG_P_FLAG
    :status: accepted
    :relates_to: SC_SVC_CONFIG

    Crypto Daemon may be started with flag `-p` to point to an alternative location of the crypto provider libraries.

.. des_dec:: Key handling and configuration handling is separated in crypto daemon for ecucfg use cases
    ::id: DD_DAEMON_KSP_CONFIG
    :status: accepted
    :relates_to: SC_SVC_CONFIG, SC_SVC_KEYS

    Crypto daemon has internal IKeyManagerConfig interface which handles the key configuration and IPersistantKeyManager interface which handles the persistand storage of keys.
    For seccfg use-cases configuration and key handling are unchanged.

.. des_dec:: Key handling is based on DeploymentType. Each keyslot is associated with a deployment which defines the responsible key handler
    ::id: DD_DAEMON_KSP_KEYSLOT_HANDLER
    :status: accepted
    :relates_to: SC_SVC_KEYS

    For each keyslot a deployment type can be configured. This selects the responsible handler for a keyslot.
    All provider specific key handling is abstracted and implemented in the responsible provider. This is valid for persistent and run-time keystorage.
    The persistant key handlers for the keyslot optionally uses the PersistentKeyStorage interface of the provider if keyslot handling is done at provider level.
    The same is valid for run-time keys which may also be handled at provider level via the EphemeralKeyStorage interface.

.. des_dec:: Error handling for memory allocation in CryptoAPI
    :id: DD_API_MEM_ALLOCATION_ERROR
    :status: accepted
    :relates_to: SC_CRYPTO

    Extended error handling for all interfaces that allocate memory
    in case this call cannot complete due to the instantiation limit (no memory is available at the time of the request).
    Return CryptoErrc::kBusyResource in case this call cannot complete.
    For example, if the limit for the crypto contexts allocated is 20, the call to create another crypto context after that shall return CryptoErrc::kBusyResource.


.. des_dec:: mObjectSize in Import Format
    :id: DD_CRYPTO_IMPORTFMT_CONFIG
    :status: accepted
    :relates_to: SC_SVC_CONFIG

    The user input mObjectSize will be unused, as it is internally derived as payloadSize. mObjectSize will be reserved for future use and will not be removed from the schema.

.. des_dec:: HashFunctionCtx::Finish/GetDigest without heap allocation
    :id: DD_API_CRYP_HASHFN_NO_HEAP_ALLOC
    :status: accepted
    :relates_to: SC_CRYPTO_CRYP,SC_CRYP_HASHFCNIMPL, PUB_HASHFUNCTIONCTX

    The AUTOSAR defined APIs HashFunctionCtx::Finish/GetDigest return a ara::core::Vector.

    This means those APIs will always allocate memory on the heap.

    This is not allowed for the Crypto API library since it's rated ASIL-B.

    Potential alternatives:
       1. replace the Vector allocator with custom one
       2. add overloaded functions which take as a parameter a memory region where to put the result

    Alternative 2. is chosen since alternative 1. cannot be acomplished with the current Vector implementation.

.. des_dec:: KeySlotId is computed based on the AR Path of KeySlot
    ::id: DD_DAEMON_KEYSLOT_ID
    :status: accepted
    :relates_to: SC_SVC_CONFIG, SC_SVC_KEYS

    KeySlotId is computed on Parsing based on the AR Path of KeySlot.
    This is to avoid the user from configuring the KeySlotId and to avoid the user from making mistakes in configuring the KeySlotId.
    Uniqueness of KeySlot will be checked based on the AR Path of KeySlot.
    It is considered that all the flatcfg bin files are parsed together. Software update involving selective parsing of flatcfg bin files is not supported.
    Duplicate AR Path of KeySlot is not allowed and error will be thrown during parsing.
    Previously added sdg of KeySlot, "keySlotNum", is now removed, since it is no longer required.

.. des_dec:: crypto-daemon shall start without configuration when seccfg variant is used
    :id: DD_DAEMON_START_WITHOUT_CONFIG
    :status: accepted
    :relates_to: SC_SVC_CONFIG

    At the startup of the process, crypto-daemon requires some configuration for providing all possible features(CryptoProvider, KeySlot etc.).

    But the configuration(or parts of it) may not be available at that moment.
    For example, it may be corrupt, missing, have incorrect access permissions etc.

    To handle this possible situation, we consider the following alternatives.

    If the whole configuration or parts of it are not available for whatever reason:

    1) crypto-daemon shall print an error describing the problem and stop

    2) crypto-daemon shall print an error describing the problem and start without the faulty/missing resource

       - if the CryptoProvider configuration is not available, only key-less operations(HashFunctionCtx, RandomGeneratorCtx) can be performed using the "default" CryptoProvider
       - if the KeySlot configuration is not available, then that KeySlot(or all of them if the whole configuration is not available) cannot be used and an attempt to load it will receive an error

    We select alternative 2) because alternative 1) may lead to system-wide problems(ECU reset loop, unrecoverable state where UCM unavailability of Crypto stack).

.. des_dec:: crypto-daemon configuration shall be redundant when seccfg variant is used
    :id: DD_DAEMON_REDUNDANT_CONFIG
    :status: accepted
    :relates_to: SC_SVC_CONFIG

    The redundancy of crypto-daemon is realized by using as fallback/backup a read-only version of the configuration initially deployed which is know to be valid.

    This fallback configuration is optional and can be given to the crypto-daemon via a flag(-b).

    This fallback configuration should be stored in a read-only partition to avoid unwanted changes.

    At startup, crypto-daemon will try to parse the configuration from -c(i.e. main configuration).

    If it can't, it will fallback on -b and load that for the missing/corrupted resource(CryptoProvider, KeySlot).

    If -b is not specified, crypto-daemon will start without that resource.

    For CryptoProvider, this means only key-less operations are available via the "default" provider.

    For KeySlot, it means that the KeySlot which could not be parsed will not be available(error will be returned when trying to load it).

    Other alternatives were considered but they were discarded since they added too much complexity.
