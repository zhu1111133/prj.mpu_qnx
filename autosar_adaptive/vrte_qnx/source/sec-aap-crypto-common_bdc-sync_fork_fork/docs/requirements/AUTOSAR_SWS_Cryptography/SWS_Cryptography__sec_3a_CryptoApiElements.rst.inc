Crypto API elements
===================


.. _subsec_3a_Crypto_20_Provider:

Crypto Provider
---------------

A `Crypto Provider`_ is a structural element that organizes cryptographic primitives. Every `Crypto Provider`_ represents exactly either one hardware element, e.g., trusted platform module (TPM) or hardware security module (HSM), or one software element, e.g., cryptographic library. As a general rule, the stack vendor is expected to provide at least one `Crypto Provider`_ for each hardware and/or software element that is available in a project specific environment.

.. sw_req:: SWS_CRYPT_00004
   :id: SWS_CRYPT_00004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL

   Each derived implementation of the interface class `ara::crypto::cryp::CryptoProvider`_ shall encapsulate cryptographic transformations and associated resources, such as `ara::crypto::cryp::CryptoObject`_ and cryptographic primitives, of a single software or hardware cryptography implementation.

   (`RS_CRYPTO_02305`_)

   .. verify:: CryptoProvider instantiation and inspection
      :id: VC_SWS_CRYPT_00004

      A specific CryptoProvider (e.g. for WolfSSL) shall be instantiated and its cryptographic capabilities verified. For this it is sufficient to verify one transformation or CryptoProvider service. Additionally a source code review shall verify implementation does only support cryptography and associated operatoins for exactly one crypto-SW or crypto-HW.

Note: a Crypto Provider may expose only a subset of all available transformations or primitives of the underlying software or hardware cryptography implementation (e.g. in case of weak or outdated primitives). However, this implementation detail shall be documented and communicated to the user.

.. sw_req:: SWS_CRYPT_00005
   :id: SWS_CRYPT_00005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL, PUB_LOADCRYPTOPROVIDER, SC_CRYPTO

   The global factory method `SWS_CRYPT_20099.ara::crypto::LoadCryptoProvider`_ shall instantiate a CryptoProvider identified by the provided InstanceSpecifier.

   (`RS_CRYPTO_02401`_)

   .. verify:: Verifiy CryptoProvider instantiation
      :id: VC_SWS_CRYPT_00005

      Instantiate a CryptoProvider by the LoadCryptoProvider factory method and verify that the object is created.

.. sw_req:: SWS_CRYPT_00006
   :id: SWS_CRYPT_00006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL, SC_SVC_CRYP_WOLF, SC_SVC_SERVICE
   
   Each instance of a `Crypto Provider`_ shall implement one coherent representation of either software based cryptographic algorithms, i.e. library, or hardware based cryptographic algorithms, e.g., `HSM`_.

   (`RS_CRYPTO_02305`_, `RS_CRYPTO_02401`_)

   .. verify:: Review CryptoProvider implementation
      :id: VC_SWS_CRYPT_00006

      Review source code of CryptoProvider implementation and execute one complete functionality to verify it is coherent.

.. sw_req:: SWS_CRYPT_00007
   :id: SWS_CRYPT_00007
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL, SC_IPC
   
   Derived implementations of the interface class `ara::crypto::cryp::CryptoProvider`_ shall isolate all non-session key material from the user (adaptive application).

   (`RS_CRYPTO_02001`_, `RS_CRYPTO_02002`_)

   .. verify:: Key material isolation
      :id: VC_SWS_CRYPT_00007

      Verify persistent key-material (loaded from a KeySlot) is available only indirectly (by handle) to the adaptive application.

.. sw_req:: SWS_CRYPT_00009
   :id: SWS_CRYPT_00009
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL

   The `ara::crypto::cryp::CryptoProvider`_ shall be identified during runtime via call to `SWS_CRYPT_20099.ara::crypto::LoadCryptoProvider`_ with ``InstanceSpecifier`` as an input parameter. Here ``InstanceSpecifier`` represents a path to ``RPortPrototype`` mapped to referenced ``CryptoProvider``.

   (`RS_CRYPTO_02401`_)

   .. verify:: Instantiate CryptoProvider using the InstanceSpecifier
      :id: VC_SWS_CRYPT_00009

      Instantiate CryptoProvider using the InstanceSpecifier and ensure a valid instance is returned.

.. sw_req:: SWS_CRYPT_00500
   :id: SWS_CRYPT_00500
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL

   The interface `SWS_CRYPT_20741.ara::crypto::cryp::CryptoProvider::CreateRandomGeneratorCtx`_ shall return an instance of `ara::crypto::cryp::RandomGeneratorCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The instantiated `ara::crypto::cryp::RandomGeneratorCtx`_ shall only be seeded, if a local-state `ara::crypto::cryp::RandomGeneratorCtx`_ shall be created and the optional boolean parameter initialize is not provided or set to TRUE. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported or equals `ara::crypto.kAlgIdDefault`_ but the `ara::crypto::cryp::CryptoProvider`_ does not support random number generation.
   - `ara::crypto::CryptoErrc.kBusyResource`_, if seeding is requested but cannot be provided.
    Note: kBusyResource cannot be tested since we have only one CryptoProvider with one local state RNG which doesn't support seeding
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to random number generation.

   (`RS_CRYPTO_02206`_)

   .. verify:: Verifiy RNG context creation
      :id: VC_SWS_CRYPT_00500

      Create a RandomGeneratorCtx by AlgId and verify valid instance is returned. Verify error conditions.

While this enables applications to create a ready-to-go RandomGeneratorCtx, it cannot be guaranteed that seeding of the RandomGeneratorCtx is possible at this point in time, e.g., due to a lack of entropy.As applications shall be prevented from modifying the state of global-state RandomGeneratorCtx, applications shall also not be able to trigger the seeding of any global-state RandomGeneratorCtx.

.. sw_req:: SWS_CRYPT_00506
   :id: SWS_CRYPT_00506
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   If `SWS_CRYPT_20741.ara::crypto::cryp::CryptoProvider::CreateRandomGeneratorCtx`_ is called to create a global-state `ara::crypto::cryp::RandomGeneratorCtx`_, the optional boolean parameter initialize shall be ignored and the requested RandomGeneratorCtx shall be returned without modification of its state.

   (`RS_CRYPTO_02206`_)

   .. verify:: Create global RNG
      :id: VC_SWS_CRYPT_00506

      Create a global RandomGeneratorCtx by AlgId and verify valid instance is returned.

.. sw_req:: SWS_CRYPT_00601
   :id: SWS_CRYPT_00601
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20748.ara::crypto::cryp::CryptoProvider::CreateKeyDerivationFunctionCtx`_ shall return an instance of `ara::crypto::cryp::KeyDerivationFunctionCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to key derivation.

   (`RS_CRYPTO_02101`_)

   .. verify:: KeyDerivationFunctionCtx creation
      :id: VC_SWS_CRYPT_00601

      Create a KeyDerivationFunctionCtx by AlgId and verify valid instance is returned. Verify error conditions.

This context needs an identifier to specify the used cryptographic algorithm. This identifier is encoded with the common name as defined in chapter `Cryptographic Primitives Naming Convention`_. This context will also be used in different areas to derive keys, such as `Key Agreement`_ or `Key Encapsulation`_.

.. sw_req:: SWS_CRYPT_00901
   :id: SWS_CRYPT_00901
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20747.ara::crypto::cryp::CryptoProvider::CreateHashFunctionCtx`_ shall return an instance of `ara::crypto::cryp::HashFunctionCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to hashing.

   (`RS_CRYPTO_02205`_)

   .. verify:: HashFunctionCtx creation
      :id: VC_SWS_CRYPT_00901

      Create a HashFunctionCtx by AlgId and verify valid instance is returned. Verify error conditions.

The ``AlgId`` identifier represents the common name as defined in chapter `Cryptographic Primitives Naming Convention`_.

.. sw_req:: SWS_CRYPT_40960
   :id: SWS_CRYPT_40960
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20761.ara::crypto::cryp::CryptoProvider::CreateHashDigest`_ shall return an instance of `ara::crypto::cryp::Signature`_ initialized according to the provided `ara::crypto::CryptoAlgId`_ and hash data (ara::crypto::ReadOnlyMemRegion value). The interface shall only support ara::crypto::CryptoAlgIds of hash primitives and return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_ , if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_ , if the provided CryptoAlgId is supported but does not refer to hashing.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_ , if the size of hash data provided is not compatible with the provided CryptoAlgId.

   (`RS_CRYPTO_02205`_)

   .. verify:: HashDigest creation
      :id: VC_SWS_CRYPT_40960

      Create a HashDigest by AlgId and some raw hash data, and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_01200
   :id: SWS_CRYPT_01200
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20746.ara::crypto::cryp::CryptoProvider::CreateMessageAuthnCodeCtx`_ shall return an instance of `ara::crypto::cryp::MessageAuthnCodeCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId.

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to message authentication code generation or verification.

   (`RS_CRYPTO_02203`_)

   .. verify:: MessageAuthnCodeCtx creation
      :id: VC_SWS_CRYPT_01200

      Create a MessageAuthnCodeCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_40963
   :id: SWS_CRYPT_40963
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20742.ara::crypto::cryp::CryptoProvider::CreateSymmetricBlockCipherCtx`_ shall return an instance of `ara::crypto::cryp::SymmetricBlockCipherCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to symmetric block cipher en/decryption.

   (`RS_CRYPTO_02201`_)

   .. verify:: SymmetricBlockCipherCtx creation
      :id: VC_SWS_CRYPT_40963

      Create a SymmetricBlockCipherCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_40964
   :id: SWS_CRYPT_40964
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20744.ara::crypto::cryp::CryptoProvider::CreateStreamCipherCtx`_ shall return an instance of `ara::crypto::cryp::StreamCipherCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to symmetric stream cipher en/decryption

   (`RS_CRYPTO_02107`_, `RS_CRYPTO_02201`_)

   .. verify:: StreamCipherCtx creation
      :id: VC_SWS_CRYPT_40964

      Create a StreamCipherCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_01806
   :id: SWS_CRYPT_01806
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20745.ara::crypto::cryp::CryptoProvider::CreateAuthCipherCtx`_ shall return an instance of `ara::crypto::cryp::AuthCipherCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to authenticated encryption/decryption.

   (`RS_CRYPTO_02207`_)

   .. verify:: AuthCipherCtx creation
      :id: VC_SWS_CRYPT_01806

      Create a AuthCipherCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_40965
   :id: SWS_CRYPT_40965
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20743.ara::crypto::cryp::CryptoProvider::CreateSymmetricKeyWrapperCtx`_ shall return an instance of `ara::crypto::cryp::SymmetricKeyWrapperCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to symmetric key-wrapping.

   (`RS_CRYPTO_02208`_)

   .. verify:: SymmetricKeyWrapperCtx creation
      :id: VC_SWS_CRYPT_40965

      Create a SymmetricKeyWrapperCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_02400
   :id: SWS_CRYPT_02400
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20757.ara::crypto::cryp::CryptoProvider::CreateVerifierPublicCtx`_ shall return an instance of `ara::crypto::cryp::VerifierPublicCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId.

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to signature verification.

   (`RS_CRYPTO_02204`_)

   .. verify:: VerifierPublicCtx creation
      :id: VC_SWS_CRYPT_02400

      Create a VerifierPublicCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_02408
   :id: SWS_CRYPT_02408
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20756.ara::crypto::cryp::CryptoProvider::CreateSignerPrivateCtx`_ shall return an instance of `ara::crypto::cryp::SignerPrivateCtx`_ implementing the primitive specified by the provided algorithm CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to signature generation..

   (`RS_CRYPTO_02204`_)

   .. verify:: SignerPrivateCtx creation
      :id: VC_SWS_CRYPT_02408

      Create a SignerPrivateCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_02409
   :id: SWS_CRYPT_02409
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20754.ara::crypto::cryp::CryptoProvider::CreateSigEncodePrivateCtx`_ shall return an instance of `ara::crypto::cryp::SigEncodePrivateCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer signature generation with message encoding.

   (`RS_CRYPTO_02204`_)

   .. verify:: SigEncodePrivateCtx creation
      :id: VC_SWS_CRYPT_02409

      Create a SigEncodePrivateCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_02410
   :id: SWS_CRYPT_02410
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20755.ara::crypto::cryp::CryptoProvider::CreateMsgRecoveryPublicCtx`_ shall return an instance of ara::crypto::cryp:: `ara::crypto::cryp::MsgRecoveryPublicCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to signature verification with message recovery.

   (`RS_CRYPTO_02204`_)

   .. verify:: MsgRecoveryPublicCtx creation
      :id: VC_SWS_CRYPT_02410

      Create a MsgRecoveryPublicCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_40966
   :id: SWS_CRYPT_40966
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20750.ara::crypto::cryp::CryptoProvider::CreateEncryptorPublicCtx`_ shall return an instance of `ara::crypto::cryp::EncryptorPublicCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer but does not refer to assymetric encryption.

   (`RS_CRYPTO_02202`_)

   .. verify:: EncryptorPublicCtx creation
      :id: VC_SWS_CRYPT_40966

      Create a EncryptorPublicCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_40967
   :id: SWS_CRYPT_40967
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20752.ara::crypto::cryp::CryptoProvider::CreateKeyEncapsulatorPublicCtx`_ shall return an instance of `ara::crypto::cryp::KeyEncapsulatorPublicCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to key encapsulation.

   (`RS_CRYPTO_02209`_)

   .. verify:: KeyEncapsulatorPublicCtx creation
      :id: VC_SWS_CRYPT_40967

      Create a KeyEncapsulatorPublicCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_40968
   :id: SWS_CRYPT_40968
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20753.ara::crypto::cryp::CryptoProvider::CreateKeyDecapsulatorPrivateCtx`_ shall return an instance of `ara::crypto::cryp::KeyDecapsulatorPrivateCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to key decapsulation.

   (`RS_CRYPTO_02209`_)

   .. verify:: KeyDecapsulatorPrivateCtx creation
      :id: VC_SWS_CRYPT_40968

      Create a KeyDecapsulatorPrivateCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_40961
   :id: SWS_CRYPT_40961
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20760.ara::crypto::cryp::CryptoProvider::CreateSignature`_ shall return an instance of `ara::crypto::cryp::Signature`_ initialized according to the provided primary ara::crypto::CryptoAlgId, authentication tag (ara::crypto::ReadOnlyMemRegion value), the provided `ara::crypto::cryp::RestrictedUseObject`_ key and optionally a secondary ara::crypto::CryptoAlgId of the hash function used with the primary digital signature algorithm. The interface shall only support primary ara::crypto::CryptoAlgIds of digital signature and message authentication code primitives and return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgIds are supported but do not refer to digital signature or message authentication code primitives.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_, if the size of the authentication tag provided is not compatible with the provided primary CryptoAlgId.
   - `ara::crypto::CryptoErrc.kIncompatibleArguments`_, if the primary and secondary CryptoAlgIds are incompatible or if the CryptoAlgId of the provided `ara::crypto::cryp::RestrictedUseObject`_ is incompatible with either the primary and secondary CryptoAlgId.

   (`RS_CRYPTO_02204`_)

   .. verify:: Signature creation
      :id: VC_SWS_CRYPT_40961

      Create a Signature by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_40962
   :id: SWS_CRYPT_40962
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interfaces `SWS_CRYPT_20722.ara::crypto::cryp::CryptoProvider::GeneratePrivateKey`_,`SWS_CRYPT_20723.ara::crypto::cryp::CryptoProvider::GenerateSeed`_ and `SWS_CRYPT_20721.ara::crypto::cryp::CryptoProvider::GenerateSymmetricKey`_ shall generate secret key-material according to the provided `ara::crypto::CryptoAlgId`_ return an instance of `ara::crypto::cryp::PrivateKey`_, `ara::crypto::cryp::SecretSeed`_ or `ara::crypto::cryp::SymmetricKey`_ respectively. Each function shall initialize the object according to the provided `ara::crypto::AllowedUsageFlags`_ and boolean attributes ``isSession`` and ``isExportable``. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to primitive that the interfaces shall generate.

   (`RS_CRYPTO_02101`_)

   .. verify:: PrivateKey, SecretSeed and SymmetricKey generation
      :id: VC_SWS_CRYPT_40962

      Generate a PrivateKey, SecretSeed and SymmetricKey by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: SWS_CRYPT_40969
   :id: SWS_CRYPT_40969
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20758.ara::crypto::cryp::CryptoProvider::CreateKeyAgreementPrivateCtx`_ shall return an instance of `ara::crypto::cryp::KeyAgreementPrivateCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer to key agreement.

   (`RS_CRYPTO_02101`_)

   .. verify:: KeyAgreementPrivateCtx creation
      :id: VC_SWS_CRYPT_40969

      Create a KeyAgreementPrivateCtx by AlgId and verify valid instance is returned. Verify error conditions.

.. sw_req:: Translation of common name to vendor identifier
   :id: SWS_CRYPT_40970
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The interface `SWS_CRYPT_20711.ara::crypto::cryp::CryptoProvider::ConvertToAlgId`_ shall convert the provided primitive name from its string representation according to NamingConvention into a vendor specific `ara::crypto::CryptoAlgId`_. The interface shall return `ara::crypto.kAlgIdUndefined`_, if the provided primitive name is not supported.

   (`RS_CRYPTO_02308`_)

   .. verify:: Convert common name to AlgId
      :id: VC_SWS_CRYPT_40970

      Convert a common algorithm name to AlgId and verify a valid AlgId is returned.

.. sw_req:: Translation of identifier to name
   :id: SWS_CRYPT_40971
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The `SWS_CRYPT_20712.ara::crypto::cryp::CryptoProvider::ConvertToAlgName`_ shall convert a vendor specific algorithm identifier to the common name of the cryptographic algorithm.

   The interface `SWS_CRYPT_20712.ara::crypto::cryp::CryptoProvider::ConvertToAlgName`_ shall convert the provided vendor specific `ara::crypto::CryptoAlgId`_ into a primitive name according to NamingConvention. The interface shall return a ara::core::StringView of the converted primitive name or `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided `ara::crypto::CryptoAlgId`_ is not supported.

   (`RS_CRYPTO_02308`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40971

      <Verification criteria text>

Note: generation of strong key-material is the foundation that underpins all security properties of further cryptographic transformations or protocols. It is the stack vendor's responsibility to ensure strong key-material is generated. The user of the above mentioned generate interfaces provides additional restrictions of how the generated key-material may be used, e.g. restricting usage of a SymmetricKey only to message authentication, forbidding the key-material to be exported or to be persistently stored (session keys).

The CryptoAlgId is the implementation specific identifier that represents the algorithm name, as described in chapter NamingConvention. With this identifier the context is setup matching the requested algorithm. Here, the setup can influence the organization of the cryptographic material, the provided internal buffers for keys, input, or output data and the buffers length. Some cryptographic algorithms need specific initialization parameters. All the specific needs of an algorithm are specified by the corresponding standards, and provide details on how to internally setup the Crypto Provider and its supported cryptographic primitives.


Random Number Generator (RNG)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Generating randomness or pseudo randomness is required for many operations such as creating `Salt`_\ s or `Nonce`_\ s. In order to enable applications to perform these operations, `CryptoAPI`_ provides an interface to generate random data.

Randomness can be generated by True Random Number Generators (TRNGs) or by Cryptographically Secure Pseudo Random Number Generators (CSPRNGs). CSPRNGs hold an internal state that needs to be securely seeded with sufficient entropy. This entropy is used to generate a deterministic but unpredictable stream of random data. More information on the desired properties of CSPRNGs can be found in `DOC_BSIDRNG`_.

.. sw_req:: SWS_CRYPT_00501
   :id: SWS_CRYPT_00501
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_RNGIMPL   

   If a CryptoProvider provides one or more random generator implementations, one random generator implementation shall be documented as the default and a corresponding RandomGeneratorCtx shall be returned when CreateRandomGeneratorCtx() is called with algId == kAlgIdDefault.

   If a `CryptoProvider`_ provides one or more `RNG`_ implementations, one `RNG`_ implementation shall be documented as the default. If ``CreateRandomGeneratorCtx`` is called with the algId parameter equal to ``kAlgIdDefault``, it shall return the default `RNG`_ implementation context.

   (`RS_CRYPTO_02206`_)

   .. verify:: Verify default RNG
      :id: VC_SWS_CRYPT_00501

      Create the default RandomGeneratorCtx using kAlgIdDefault and verify valid instance is returned. Verify error conditions.

The definition of the default `RNG`_ and its implementation is not specified in this document.

Each `ara::crypto::cryp::RandomGeneratorCtx`_ may either rely on state local to the `ara::crypto::cryp::RandomGeneratorCtx`_ instance only, or may rely on global state shared among different `ara::crypto::cryp::RandomGeneratorCtx`_'s instances. In order to prevent malicious applications from being able to predict random data generated for other processes, it is important to ensure that applications must not modify the global state of any `ara::crypto::cryp::RandomGeneratorCtx`_.

.. sw_req:: SWS_CRYPT_00502
   :id: SWS_CRYPT_00502
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_RNGIMPL
   
   If a `ara::crypto::cryp::RandomGeneratorCtx`_ uses global state, calls to its methods ``Seed()``, ``SetKey()``, and ``AddEntropy()`` shall return false without modifying the global state.

   (`RS_CRYPTO_02206`_)

   .. verify:: Verify global RNG cannot be reseeded
      :id: VC_SWS_CRYPT_00502

      Create a global RandomGeneratorCtx and attempt to use Seed(), SetKey() and AddEntropy(). Verify false is returned in each case.

.. sw_req:: SWS_CRYPT_00503
   :id: SWS_CRYPT_00503
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_RNGIMPL
   
   `SWS_CRYPT_22911.ara::crypto::cryp::RandomGeneratorCtx::Seed`_, `SWS_CRYPT_22912.ara::crypto::cryp::RandomGeneratorCtx::Seed`_, and `SWS_CRYPT_22913.ara::crypto::cryp::RandomGeneratorCtx::SetKey`_ shall return false without modifying the global state, if they are called with a ``SymmetricKey`` or a ``SecretSeed`` without the allowed usage flag ``kAllowRngInit``.

   (`RS_CRYPTO_02206`_)

   .. verify:: Verify kAllowRngInit is respected
      :id: VC_SWS_CRYPT_00503

      Attempt to seed or set a key with a SecretSeed or SymmetricKey that does not have the kAllowRngInit usage permission.

How global-state `ara::crypto::cryp::RandomGeneratorCtx`_\ s are seeded is stack-vendor and/or project specific and out of scope of this specification. Local-state `ara::crypto::cryp::RandomGeneratorCtx`_'s may be seeded by `FC Crypto`_.

.. sw_req:: SWS_CRYPT_00504
   :id: SWS_CRYPT_00504
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_RNGIMPL
   
   If ``CreateRandomGeneratorCtx()`` is called to create a local-state `ara::crypto::cryp::RandomGeneratorCtx`_ with ``initialize`` set to true, the internal state of the created `ara::crypto::cryp::RandomGeneratorCtx`_ shall be seeded by `FC Crypto`_ before returning.

   (`RS_CRYPTO_02206`_)

   .. verify:: Verify local RNG seeding at creation
      :id: VC_SWS_CRYPT_00504

      Create a RandomGeneratorCtx and retrieve random data. Run twice and verify data is different.

While this enables applications to create a ready-to-go `ara::crypto::cryp::RandomGeneratorCtx`_, it cannot be guaranteed that seeding of the `ara::crypto::cryp::RandomGeneratorCtx`_ is possible at this point in time, e.g., due to a lack of entropy.

.. sw_req:: SWS_CRYPT_00505
   :id: SWS_CRYPT_00505
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_RNGIMPL
   
   If `SWS_CRYPT_20741.ara::crypto::cryp::CryptoProvider::CreateRandomGeneratorCtx`_ is called to create a local-state `ara::crypto::cryp::RandomGeneratorCtx`_ with ``initialize`` set to true but the context currently cannot be seeded, `SWS_CRYPT_20741.ara::crypto::cryp::CryptoProvider::CreateRandomGeneratorCtx`_ shall return ``CryptoErrorDomain::kBusyResource``.

   (`RS_CRYPTO_02206`_)

   .. verify:: Out of entropy
      :id: VC_SWS_CRYPT_00505

      Hard to test without a TRNG source. Idea is to retrieve random data in a while loop until kBusyResource error is returned and then immediately create another RandomGeneratorCtx. For now code review should suffice (of WolfSSL error code propagation).

As applications shall be prevented from modifying the state of global-state `ara::crypto::cryp::RandomGeneratorCtx`_, applications shall also not be able to trigger the seeding of any global-state `ara::crypto::cryp::RandomGeneratorCtx`_.

A `ara::crypto::cryp::RandomGeneratorCtx`_ may have insufficient entropy to serve a request for random data, e.g., because it has not been seeded or because it ran out of entropy. In these cases, ``Generate()`` shall return errors.

.. sw_req:: SWS_CRYPT_00507
   :id: SWS_CRYPT_00507
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_RNGIMPL
   
   If a call to `SWS_CRYPT_22915.ara::crypto::cryp::RandomGeneratorCtx::Generate`_ of a global-state `ara::crypto::cryp::RandomGeneratorCtx`_ cannot be served with the requested number of random bytes, ``CryptoErrorDomain::kBusyResource`` shall be returned.

   (`RS_CRYPTO_02206`_)

   .. verify:: Out of entropy global
      :id: VC_SWS_CRYPT_00507

      Hard to test without a TRNG source. Idea is to retrieve random data in a while loop until kBusyResource error is returned. For now code review should suffice (of WolfSSL error code propagation).

.. sw_req:: SWS_CRYPT_00508
   :id: SWS_CRYPT_00508
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_RNGIMPL
   
   If a call to ``Generate()`` of a local-state `ara::crypto::cryp::RandomGeneratorCtx`_ cannot be served with the requested number of random bytes, ``CryptoErrorDomain::kUninitializedContext`` shall be returned.

   (`RS_CRYPTO_02206`_)

   .. verify:: Out of entropy local
      :id: VC_SWS_CRYPT_00508

      Hard to test without a TRNG source. Idea is to retrieve random data in a while loop until kBusyResource error is returned. For now code review should suffice (of WolfSSL error code propagation).

These errors represent the possible handling of the error by applications: For a global-state `ara::crypto::cryp::RandomGeneratorCtx`_ the application has to wait, whereas for a local-state `ara::crypto::cryp::RandomGeneratorCtx`_ the application has to provide additional entropy.


Key Derivation Function (KDF)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

According to `DOC_NIST800_56AR2`_, `DOC_ANSI_X963`_, `DOC_NIST800_108`_, and `DOC_SEC_1_V2_2e_0`_ the Key Derivation Function (\ `KDF`_\ ) shall prevent that an attacker, when a derived key was obtained, will gather information about the master secret value or other derived keys. It is also important to strengthen the derived key to prevent an attacker to guess or to brute force the derived key. Therefore, good keys are derived by adding a salt, which avoids dictionary attacks, and a number of iterations, which increase the guessing delay.

.. sw_req:: Symmetric encryption based KDF
   :id: SWS_CRYPT_00603
   :status: rejected
   :reject_reason: not a valid requirement, supported algorithms are defined by the stack vendor
   :safety_level: QM 
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL

   Beside the usage of hashes, the `FC Crypto`_ shall allow to parametrize symmetric encryption algorithms as the used key derivation function. This is done by the algorithm identifier as well.

   (`RS_CRYPTO_02101`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_00603

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_00608
   :id: SWS_CRYPT_00608
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL
   
   The interface `SWS_CRYPT_21512.ara::crypto::cryp::KeyDerivationFunctionCtx::AddSalt`_ shall add a salt value stored in the provided non-secret ReadOnlyMemRegion for subsequent key derivation

   - `SWS_CRYPT_21512.ara::crypto::cryp::KeyDerivationFunctionCtx::AddSalt`_ shall return a `ara::crypto::CryptoErrc.kInvalidInputSize`_ error, if the size of the provided salt is not supported by the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02101`_)

   .. verify:: Verify salt support
      :id: VC_SWS_CRYPT_00608

      Add salt (ReadOnlyMemRegion) to an instantiated KeyDerivationFunctionCtx. Verify error handling.

The `CryptoAPI`_ provides the ``AddSalt`` interface in the `KDF`_ context. Deriving the key is done by the given target symmetric algorithm identifier, which also defines a length of derived key.

.. sw_req:: SWS_CRYPT_00609
   :id: SWS_CRYPT_00609
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL
   
   The interface `SWS_CRYPT_21513.ara::crypto::cryp::KeyDerivationFunctionCtx::AddSecretSalt`_

   shall add a secret salt value stored in the provided ``SecretSeed`` for subsequent key derivation

   - `SWS_CRYPT_21513.ara::crypto::cryp::KeyDerivationFunctionCtx::AddSecretSalt`_ shall return a `ara::crypto::CryptoErrc.kInvalidInputSize`_ error, if the size of the provided secret salt is not supported by the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02101`_)

   .. verify:: Verify SecretSeed can be added as salt
      :id: VC_SWS_CRYPT_00609

      Add salt (SecretSeed) to an instantiated KeyDerivationFunctionCtx. Verify error handling.

.. sw_req:: SWS_CRYPT_00610
   :id: SWS_CRYPT_00610
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL
   
   The interface `SWS_CRYPT_21514.ara::crypto::cryp::KeyDerivationFunctionCtx::ConfigIterations`_ shall configure the number of iterations for subsequent key derivation. If the provided number of iterations is smaller or larger than the implementation of this interface supports, the interface shall return the actual number of iterations applied otherwise the interface shall return the provided number of iterations.

   (`RS_CRYPTO_02101`_)

   .. verify:: Verify iteration support
      :id: VC_SWS_CRYPT_00610

      Configure the iterations and verify expected derived key.

The stack vendor may restrict the maximum number of iterations to avoid overloading the system. The stack vendor may enforce a minimum number of itertions needed to derive a secure key.

.. sw_req:: SWS_CRYPT_00611
   :id: SWS_CRYPT_00611
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL
   
   The interfaces `SWS_CRYPT_21515.ara::crypto::cryp::KeyDerivationFunctionCtx::DeriveKey`_ and `SWS_CRYPT_21516.ara::crypto::cryp::KeyDerivationFunctionCtx::DeriveSeed`_ shall apply the configured key derivation algorithm for the provided context configuration. The interface shall return the derived key material as a ``SymetricKey`` or ``SecretSeed`` respectively. The returned objects shall be configured according to the provided flags ``isSession`` and ``isExportable``. If the flags are not provided the object instance shall be session and not exportable. The interface shall return `ara::crypto::CryptoErrc.kUninitializedContext`_, if the configured key derivation algorithm requires more context configuration than provided.

   (`RS_CRYPTO_02101`_)

   .. verify:: KDF
      :id: VC_SWS_CRYPT_00611

      Derive a SymmetricKey and a SecretSeed, and in each case verify a valid instance is returned. Verify expected secret data is generated by running e.g. ECB encryption on known data. Verify error handling.

.. sw_req:: Signalization of error
   :id: SWS_CRYPT_00622
   :status: rejected
   :reject_reason: not a requirement
   :safety_level: QM
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL
   
   By conventions, if any algorithm fails the `FC Crypto`_ shall provide a distinct error. The context will fail:

   - If the input or output lengths exceed some (very large) implementation defined bound.

   (`RS_CRYPTO_02101`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_00622

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40944
   :id: SWS_CRYPT_40944
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL
   
   The interfaces `SWS_CRYPT_21525.ara::crypto::cryp::KeyDerivationFunctionCtx::SetSourceKeyMaterial`_ and `SWS_CRYPT_21525.ara::crypto::cryp::KeyDerivationFunctionCtx::SetSourceKeyMaterial`_ shall deploy the provided data (\ `ara::crypto::cryp::RestrictedUseObject`_ or ``ReadOnlyMemRegion``\ ) as source input for key derivation. The interface shall return

   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if the allowed usage flag\ `ara::crypto.kAllowKdfMaterial`_ of the provided `ara::crypto::cryp::RestrictedUseObject`_ is not set.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ error, if the provided `ara::crypto::cryp::RestrictedUseObject`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kBruteForceRisk`_ error, if the provided source material is below a implementation defined size

   (`RS_CRYPTO_02101`_)

   .. verify:: Support source key-material
      :id: VC_SWS_CRYPT_40944

      Add source key-material and it is accepted. Verify error handling.

.. sw_req:: SWS_CRYPT_40945
   :id: SWS_CRYPT_40945
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL
   
   The interface `SWS_CRYPT_21523.ara::crypto::cryp::KeyDerivationFunctionCtx::Init`_ shall configure the key derivation by setting the provided ``targetKeyId``, the optionally provided `ara::crypto::CryptoAlgId`_, usage flags and context label of the derived key. The interface shall return:

   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if a `ara::crypto::cryp::RestrictedUseObject`_ has been provided as source key material and its allowed usage flags are more restrictive than the allowed usage flags provided by this interface.
   - `ara::crypto::CryptoErrc.kIncompatibleArguments`_ error, if the provided :ref:`SWS_CRYPT_21523.ara::crypto::cryp::KeyDerivationFunctionCtx::Init.targetAlgId<ARCppParam_SWS_CRYPT_21523.ara::crypto::cryp::KeyDerivationFunctionCtx::Init.targetAlgId>` is incompatible with the size of the key material derived by the configured key derivation algorithm.

   (`RS_CRYPTO_02101`_)

   .. verify:: KDF init
      :id: VC_SWS_CRYPT_40945

      Initialize a KeyDerivationFunctionCtx and verify initialization is supported. Verify error handling.

.. sw_req:: SWS_CRYPT_40946
   :id: SWS_CRYPT_40946
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDERIVEIMPL
   
   The interface `SWS_CRYPT_21521.ara::crypto::cryp::KeyDerivationFunctionCtx::GetTargetAllowedUsage`_ shall return the allowed usage flags of the derived key.

   - If the context has not yet been configured by a call to `SWS_CRYPT_21523.ara::crypto::cryp::KeyDerivationFunctionCtx::Init`_ and a `ara::crypto::cryp::RestrictedUseObject`_ has been provided as source key material, the allowed usage flags of the source key-material shall be returned.
   - If the context has not yet been configured by a call to `SWS_CRYPT_21523.ara::crypto::cryp::KeyDerivationFunctionCtx::Init`_ and no `ara::crypto::cryp::RestrictedUseObject`_ has been provided as source key material, `ara::crypto.kAllowKdfMaterialAnyUsage`_ shall be returned.
   - If the context has been configured by a call to `SWS_CRYPT_21523.ara::crypto::cryp::KeyDerivationFunctionCtx::Init`_, the provided `ara::crypto::AllowedUsageFlags`_ shall be returned or `ara::crypto.kAllowKdfMaterialAnyUsage`_ in case `ara::crypto::AllowedUsageFlags`_ have not been provided.

   (`RS_CRYPTO_02101`_)

   .. verify:: Allowed usage of derived key
      :id: VC_SWS_CRYPT_40946

      Retrieve the allowed usage flags of the derived key. Verify error handling.


Hashing
^^^^^^^

A hash-function is a one-way function and maps an arbitrary string of bits to a fixed-length string of bits. Due to its nature the bit string result is practical infeasible to invert. Hash-functions are basic elements of cryptography functions. Therefore, the `FC Crypto`_ allows application and functional cluster to use common hash-functions and expose access via the `CryptoAPI`_ to the user. The `FC Crypto`_ ensures that the typical properties of modern hash-functions are met and not altered by third parties. The typical properties of modern hash-functions are:

- Determinism: the same input to the hash-function generates always the same result.
- Speed: results are quick to compute.
- No revert: the result is infeasible to revert to the input.
- Collision freedom: two different inputs generate different output.
- Correlation freedom: a small change to the input changes the output significant without providing a correlation of all parts.

.. sw_req:: SWS_CRYPT_00902
   :id: SWS_CRYPT_00902
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   
   The `ara::crypto::cryp::HashFunctionCtx`_ shall implement hashing.

   (`RS_CRYPTO_02204`_)

   .. verify:: Support for hashing
      :id: VC_SWS_CRYPT_00902

      Instantiate a HashFunctionCtx and verify it can be used to obtain a valid hash.

.. sw_req:: SWS_CRYPT_00903
   :id: SWS_CRYPT_00903
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   
   The ``HashFunctionCtx`` shall store the calculated hash value until this ``HashFunctionCtx`` object is destroyed or the function ``Start`` is called again.

   (`RS_CRYPTO_02205`_)

   .. verify:: Life-time of produced hash
      :id: VC_SWS_CRYPT_00903

      Verify an old hash is not available any more after a second invocation of Start() method.

.. sw_req:: Start
   :id: SWS_CRYPT_00908
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   
   The functions `SWS_CRYPT_21110.ara::crypto::cryp::HashFunctionCtx::Start`_, `SWS_CRYPT_21111.ara::crypto::cryp::HashFunctionCtx::Start`_, `SWS_CRYPT_21118.ara::crypto::cryp::HashFunctionCtx::Start`_ shall clear the current hash value and initialize the context with the provided ``IV``.

   - ``Start`` shall return a
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_ error, if the size of the provided ``IV`` is not supported by the configured context ``AlgId``.
   - ``Start`` shall return a `ara::crypto::CryptoErrc.kUnsupported`_ error, if the configured context ``AlgId`` does not support an ``IV``.
   - ``Start`` shall return a `ara::crypto::CryptoErrc.kMissingArgument`_ error, if the configured context ``AlgId`` expected an ``IV`` but none was provided.

   (`RS_CRYPTO_02205`_)

   .. verify:: Hash start
      :id: VC_SWS_CRYPT_00908

      Start a hash calculation and verify correct execution. Verify error handling.

Note, ``Start`` can be called after ``Update``. In this case the ``HashFunctionCtx`` will not return an error, instead ``Start`` will start a new hash value calculation.

Some cryptographic primitives require an Initialization Vector to guarantee randomness or freshness during the data processing. When an application or functional cluster specifies a cryptographic primitive, which requires an `IV`_, the caller must provide the `IV`_.

Hash-function calculation can be resource intensive when the input data has an arbitrary length, which may exceed some (very large) implementation defined bound. A solution is to generate hashes incrementally by presenting parts of the input data, which is hashed. This elementary characteristic is based on two reasons:

- Commonly in practice the entire hash object is not in one contiguous segment available. Instead, often parts are used independently as given by the `HMAC`_ function for example. Here, the inner hash is some preprocessed keying material, followed by the message being `MAC`_'ed. Therefore, a temporary buffer consisting of the `HMAC`_ inner key (''ipad'') and the message can be created. However, this is an overhead.
- The incrementally creation allows to run the hash implementation in memory complexity O(1). The needed memory space for calculation is independent of input size. This is very easy to do with current hash function, such as `SHA-2`_ and `SHA-3`_, where, with a small amount of side memory, the hashing processes the message in pieces.

When an application or functional cluster uses the hash-function of `FC Crypto`_, it expects that the *Crypto Provider* supports this elementary characteristic and the `CryptoAPI`_ exposes the corresponding interface.

.. sw_req:: Update
   :id: SWS_CRYPT_00905
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL

   The functions `SWS_CRYPT_21112.ara::crypto::cryp::HashFunctionCtx::Update`_, `SWS_CRYPT_21113.ara::crypto::cryp::HashFunctionCtx::Update`_, `SWS_CRYPT_21114.ara::crypto::cryp::HashFunctionCtx::Update`_ shall implement the configured hash algorithm calculation.

   (`RS_CRYPTO_02205`_)

   .. verify:: Hash update
      :id: VC_SWS_CRYPT_00905

      Update a hash calculation and verify correct execution.

.. sw_req:: Update
   :id: SWS_CRYPT_00909
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   
   The user application shall be able to call ``Update`` multiple times, each time providing a new chunk of data. ``Update`` shall update the hash value calculation with each new chunk. ``Update`` shall return a ``CryptoErrorDomain::kProcessingNotStarted`` error, if ``Start`` has not been called before.

   (`RS_CRYPTO_02205`_)

   .. verify:: Hash chunk update
      :id: VC_SWS_CRYPT_00909

      Update a hash calculation multiple times each time providing only a part of the input data and verify correct execution. Verify error handling.

With the support of the incrementally creation characteristics the `FC Crypto`_ lost the possibility to know when the input data ends. Therefore, the application or functional cluster needs the possibility to inform the `Crypto Provider`_ that all parts of the input was provided and no further input must be processed. The `CryptoAPI`_ supports this signaling with a corresponding interface.

.. sw_req:: Finish
   :id: SWS_CRYPT_00906
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   
   The function `SWS_CRYPT_21115.ara::crypto::cryp::HashFunctionCtx::Finish`_ shall finalize the hash value calculation and return the hash value, i.e. no more data may be provided by ``Update``.

   - `SWS_CRYPT_21115.ara::crypto::cryp::HashFunctionCtx::Finish`_ shall return a ``CryptoErrorDomain::kProcessingNotStarted`` error, if ``Start`` has not been successfully called before.
   - `SWS_CRYPT_21115.ara::crypto::cryp::HashFunctionCtx::Finish`_ shall return a ``CryptoErrorDomain::kInvalidUsageOrder`` error, if ``Update`` has not been called successfully after the last call to ``Start``.

   (`RS_CRYPTO_02205`_)

   .. verify:: Hash finish
      :id: VC_SWS_CRYPT_00906

      Finish a hash calculation and verify the expected hash is returned. Verify error handling.

.. sw_req:: SWS_CRYPT_00910
   :id: SWS_CRYPT_00910
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   
   If ``Finish`` is called multiple times for the same hash value calculation, then only the first call shall apply the finalizations step; i.e. all other subsequent calls shall only return the hash value.

   (`RS_CRYPTO_02205`_)

   .. verify:: Consecutive hash finish invocation
      :id: VC_SWS_CRYPT_00910

      Call method Finish() on a HashFunctionCtx multiple times in a row and verify the same hash value is returned.

If the signature object is produced by a plain hash-function, then the dependent `COUID`_ of the signature should be set to `COUID`_ of context. However, the hash algorithm ID field of the signature shall be set according to the used algorithm ID. If the signature object is produced by a keyed `MAC`_/`HMAC`_/`AE`_/`AEAD`_ algorithm, then the dependence `COUID`_ of the signature should be set to `COUID`_ of used symmetric key. Instead, the hash algorithm ID field of the signature shall be set to an unknown algorithm ID.

.. sw_req:: Retrieving the hash value
   :id: SWS_CRYPT_00907
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   
   The functions `SWS_CRYPT_21116.ara::crypto::cryp::HashFunctionCtx::GetDigest`_, `SWS_CRYPT_21117.ara::crypto::cryp::HashFunctionCtx::GetDigest`_ shall return the finalized hash value or part of the hash value, if the application requested an offset. The offset specifies the first byte that shall be included in the returned buffer.

   (`RS_CRYPTO_02205`_)

   .. verify:: Retrieve hash
      :id: VC_SWS_CRYPT_00907

      Retrieve the hash value by calling GetDigest() method with and without offset; verify expected hash value is returned.

.. sw_req:: Signalization of missing finalization error
   :id: SWS_CRYPT_00919
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL
   
   The functions `SWS_CRYPT_21116.ara::crypto::cryp::HashFunctionCtx::GetDigest`_, `SWS_CRYPT_21117.ara::crypto::cryp::HashFunctionCtx::GetDigest`_ shall return a `ara::crypto::CryptoErrc.kProcessingNotStarted`_ error, if `SWS_CRYPT_21115.ara::crypto::cryp::HashFunctionCtx::Finish`_ has not been called for the current hash value calculation.

   (`RS_CRYPTO_02205`_)

   .. verify:: GetDigest errors
      :id: VC_SWS_CRYPT_00919

      Verify error handling for GetDigest() method.


Message Authentication Code (MAC)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

According to the ISO-9797 `DOC_iso9797`_ `Message Authentication Code`_ (\ `MAC`_\ ) algorithms are data integrity mechanisms that compute a short string (the Message Authentication Code or MAC) as a complex function of every bit of the data and of a secret key. Their main security property is unforgeability: someone who does not know the secret key should not be able to predict the MAC on any new data string.

`MAC`_ algorithms can be used to provide data integrity, as defined in defined in `DOC_rfc2104`_ and in `DOC_rfc6151`_. Their purpose is the detection of any unauthorized modification of the data such as deletion, insertion, or transportation of items within data. This includes both malicious and accidental modifications. `MAC`_ algorithms can also provide data origin authentication. This means that they can provide assurance that a message has been originated by an entity in possession of a specific secret key.

In order to support these mechanism, the `FC Crypto`_ must provide three basic building blocks:

- A key generation algorithm
- An signing algorithm
- A verifying algorithm

The FC Crypto shall support Message Authentication Code generation as described in `DOC_rfc2104`_ and in `DOC_rfc6151`_.

This identifier is encoded with the common name as defined in chapter `Cryptographic Primitives Naming Convention`_. `MAC`_ algorithms can be constructed from other cryptographic primitives, like cryptographic hash functions (as in the case of HMAC), which are specified in chapter `Hashing`_, or from block cipher algorithms, as defined in chapter `Block cipher`_. Both variants are supported by the `FC Crypto`_. However, the `Crypto Provider`_ can either directly access the cryptographic algorithm or use the exposed interfaces provided by the `CryptoAPI`_.

The context handles two different use cases, when an application or functional cluster start processing or generation of the hash-value:

- The context was fresh initialized. No former data was stored in the context, so the `Crypto Provider`_ can start the calculation on the new data stream (depending from the primitive).
- The context was used previously. Thus, previous stored content will be deleted, the context is rest to a fresh initialization state, and the calculation is started on the new given data stream.

Some cryptographic primitives require an Initialization Vector to guarantee randomness or freshness during the data processing. When an application or functional cluster specifies a cryptographic primitive, which requires an `IV`_, as `MAC`_ algorithms, the caller must provide the `IV`_. Otherwise the `Crypto Provider`_ will throw an error.

.. sw_req:: SWS_CRYPT_01202
   :id: SWS_CRYPT_01202
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   At initialization phase the context allows to specify an optional Initialization Vector (\ `IV`_\ ) or `Nonce`_ value. If `IV`_ size is greater than maximally by the algorithm supported length, then an `FC Crypto`_ uses the leading bytes only.

   (`RS_CRYPTO_02203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_01202

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_01201
   :id: SWS_CRYPT_01201
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   The function `SWS_CRYPT_22110.ara::crypto::cryp::MessageAuthnCodeCtx::Start`_ shall initialize the context for a new data stream processing or generation (depending on the the primitive). The function shall return:

   - `ara::crypto::CryptoErrc.kUninitializedContext`_ error, if the context was not initialized by deploying a key.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_ error, if the size of provided IV is not supported (i.e. if it is not enough for the initialization).
   - `ara::crypto::CryptoErrc.kUnsupported`_ error, if if the base algorithm (or its current implementation) principally does not support the IV variation, but provided IV value is not empty.

   (`RS_CRYPTO_02203`_)

   .. verify:: Start MAC
      :id: VC_SWS_CRYPT_01201

      Initialize a MessageAuthnCodeCtx by calling method Start() and verify correct execution. Verify error handling.

.. sw_req:: Start
   :id: SWS_CRYPT_01203
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   The function `SWS_CRYPT_22111.ara::crypto::cryp::MessageAuthnCodeCtx::Start`_ shall initialize the context for a new data stream processing or generation (depending on the primitive) with a secret seed. If the size of the secret seed size is greater than maximum supported by the algorithm then an implementation may use the leading bytes only from the sequence. The function shall return:

   - `ara::crypto::CryptoErrc.kUninitializedContext`_ error, if the context was not initialized by deploying a key.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_ error, if the size of provided secret seed is not supported (i.e. if it is not enough for the initialization).
   - `ara::crypto::CryptoErrc.kUnsupported`_ if the base algorithm (or its current implementation) principally does not support the secret seed variation.
   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if this transformation type is prohibited by the "allowed usage" restrictions of the provided Secret Seed object.

   (`RS_CRYPTO_02203`_)

   .. verify:: Start MAC with SecretSeed
      :id: VC_SWS_CRYPT_01203

      Initialize a MessageAuthnCodeCtx by calling method Start() with a SecretSeed and verify correct execution. Verify error handling.

.. sw_req:: Update
   :id: SWS_CRYPT_01204
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   The functions `SWS_CRYPT_22112.ara::crypto::cryp::MessageAuthnCodeCtx::Update`_, `SWS_CRYPT_22113.ara::crypto::cryp::MessageAuthnCodeCtx::Update`_, `SWS_CRYPT_22114.ara::crypto::cryp::MessageAuthnCodeCtx::Update`_ shall update the digest calculation context by a new part of the message. The functions shall return:

   - `ara::crypto::CryptoErrc.kProcessingNotStarted`_ error, if the digest calculation was not initiated by a call of the Start() method.

   (`RS_CRYPTO_02203`_)

   .. verify:: Update MAC
      :id: VC_SWS_CRYPT_01204

      Update a MessageAuthnCodeCtx by calling method Update() and verify correct execution. Verify error handling.

.. sw_req:: Finish
   :id: SWS_CRYPT_01207
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   The function `SWS_CRYPT_22115.ara::crypto::cryp::MessageAuthnCodeCtx::Finish`_ shall finalize the hash value calculation, return the hash value and optionally produce the "signature" object. After the call of this function no more data can be provided by calling\ `SWS_CRYPT_22113.ara::crypto::cryp::MessageAuthnCodeCtx::Update`_. The function shall return:

   - `ara::crypto::CryptoErrc.kProcessingNotStarted`_ error, if ``Start`` has not been successfully called before.
   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if ``Update`` has not been called successfully after the last call to ``Start``.

   (`RS_CRYPTO_02203`_)

   .. verify:: Finish MAC
      :id: VC_SWS_CRYPT_01207

      Finish a MessageAuthnCodeCtx by calling method Finish() and verifying expected MAC. Verify error handling.

.. sw_req:: SWS_CRYPT_01208
   :id: SWS_CRYPT_01208
   :status: rejected
   :reject_reason: very unclear
   :safety_level: QM
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   If the signature object is produced by a plain hash-function then the dependence `COUID`_ of the ''signature'' should be set to `COUID`_ of the used context. But the hash algorithm ID field of the signature should be set according to the used algorithm ID.

   (`RS_CRYPTO_02203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_01208

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_01209
   :id: SWS_CRYPT_01209
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   If the signature object is produced by a keyed `MAC`_/`HMAC`_/`AE`_/`AEAD`_ algorithm, then the dependent `COUID`_ of the signature should be set to `COUID`_ of the used symmetric key. However, the hash algorithm ID field of the signature should be set to unknown.

   (`RS_CRYPTO_02203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_01209

      <Verification criteria text>

.. sw_req:: GetDigest
   :id: SWS_CRYPT_01210
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   The functions `SWS_CRYPT_22116.ara::crypto::cryp::MessageAuthnCodeCtx::GetDigest`_, `SWS_CRYPT_22117.ara::crypto::cryp::MessageAuthnCodeCtx::GetDigest`_ shall provide the hashed output. The `CryptoAPI`_ allows also to specific an offset. This offset informs the *Crypto Provider* where the position of first byte of digest is that should be placed to the output buffer. The functions shall return:

   - `ara::crypto::CryptoErrc.kProcessingNotFinished`_ error, if the digest calculation was not finished by a call of the Finish() method.
   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if the buffered digest belongs to a MAC/HMAC/AE/AEAD context initialized by a key without `ara::crypto.kAllowSignature`_ permission.

   (`RS_CRYPTO_02203`_)

   .. verify:: Retrieve MAC by GetDigest
      :id: VC_SWS_CRYPT_01210

      Retrieve the generated MAC by calling method GetDigest() and verify expected MAC. Verify error handling.

The `Key Storage Provider`_ generates and manages the key as described in chapter `Key Generation`_. The key can either be generated or configured in the context of the application or functional cluster. When the `FC Crypto`_ provides the context no key is given. The application or functional cluster will provide the key. The key itself contains also the encoding as an attribute and will not provided by the application or functional cluster in the call of the `CryptoAPI`_ method.

.. sw_req:: SetKey
   :id: SWS_CRYPT_01211
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   The function `SWS_CRYPT_22118.ara::crypto::cryp::MessageAuthnCodeCtx::SetKey`_ shall set (deploy) a key to `ara::crypto::cryp::MessageAuthnCodeCtx`_. The function shall return:

   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ error, if the provided key object is incompatible with this symmetric key context.
   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if the transformation type associated with this context (taking into account the direction specified by transform) is prohibited by the "allowed usage"restrictions of provided key object.

   (`RS_CRYPTO_02203`_)

   .. verify:: Set key for MAC
      :id: VC_SWS_CRYPT_01211

      Verify a SymmetricKey can be set to an instantiated MessageAuthnCodeCtx. Verify error handling.

.. sw_req:: Verify
   :id: SWS_CRYPT_01213
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGAUTHIMPL
   
   The `CryptoAPI`_ shall `SWS_CRYPT_22119.ara::crypto::cryp::MessageAuthnCodeCtx::Check`_ if previous calculated and internally stored `MAC`_ is valid to an expected ''signature'' object. Validation is successful, if value and meta-information of the provided ''signature'' object is identical to calculated digest and current configuration of the context.

   (`RS_CRYPTO_02203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_01213

      <Verification criteria text>


Symmetric encryption
^^^^^^^^^^^^^^^^^^^^

Symmetric encryption uses a shared secret (e.g., share key) to encrypt and / or decrypt an information. Without knowing the key, the information cannot be understood by anyone. Symmetric cryptography can be categorized by two algorithm classes:

#. `Block Cipher`_: Data with a fixed length is transformed (en/decrypted). The system can only process complete blocks of data held in its internal memory.
#. `Stream Cipher`_: Information is encrypted as it streams instead of being retained in the system's memory.


Block cipher
""""""""""""

The encryption method, `Block Cipher`_, applies an algorithm with a `SymmetricKey`_ to encrypt an input data. `Block Cipher`_\ s are commonly used to protect data at rest, such as on file systems.

.. sw_req:: SWS_CRYPT_01502
   :id: SWS_CRYPT_01502
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMCIPHERIMPL
   
   The interface `SWS_CRYPT_23710.ara::crypto::cryp::SymmetricBlockCipherCtx::SetKey`_ shall configure this context for encryption or decryption according to the provided `ara::crypto::CryptoTransform`_ and ensure that the provided ``ara::crypto::cryp::SymmetricKey`` is used for the following en/decryption.

   - ``SetKey`` shall return a ``CryptoErrorDomain::kIncompatibleObject`` error, if the provided ``SymmetricKey`` belongs to a different ``ara::crypto::cryp::CryptoProvider`` instance.
   - ``SetKey`` shall return a ``CryptoErrorDomain::kUsageViolation`` error, if the provided transformation direction (\ ``CryptoTransform::kEncrypt`` or ``CryptoTransform::kDecrypt``\ ) does not match the ``ara::crypto::AllowedUsageFlags`` (\ ``kAllowDataEncryption`` or ``kAllowDataDecryption``, respectively) of the provided ``SymmetricKey``.

   (`RS_CRYPTO_02201`_)

   .. verify:: Verify SetKey on SymmetricBlockCipherCtx
      :id: VC_SWS_CRYPT_01502

      Deploy a SymmetricKey to an instance of SymmetricBlockCipherCtx choosing either en- or decryption and verify en/decryption is executed as expected. Verify error handling.

.. sw_req:: SWS_CRYPT_01501
   :id: SWS_CRYPT_01501
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMCIPHERIMPL
   
   Only the key and transformation direction specified by the last valid call of `SWS_CRYPT_23710.ara::crypto::cryp::SymmetricBlockCipherCtx::SetKey`_ shall be used for the subsequent encryption or decryption operation.

   (`RS_CRYPTO_02107`_, `RS_CRYPTO_02201`_)

   .. verify:: Verify handling of multiple SetKey() calls
      :id: VC_SWS_CRYPT_01501

      Deploy a SymmetricKey to an instance of SymmetricBlockCipherCtx choosing either en- or decryption, then deploy a different key and verify en/decryption is executed as expected using the last deployed key. (run on known test vector)

.. sw_req:: SWS_CRYPT_01508
   :id: SWS_CRYPT_01508
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMCIPHERIMPL
   
   The interface `SWS_CRYPT_23711.ara::crypto::cryp::SymmetricBlockCipherCtx::GetTransformation`_ shall return the `ara::crypto::CryptoTransform`_ that was provided in the last valid call to `SWS_CRYPT_23710.ara::crypto::cryp::SymmetricBlockCipherCtx::SetKey`_.

   - ``GetTransformation`` shall return a ``CryptoErrorDomain::kUninitializedContext`` error, if `SWS_CRYPT_23710.ara::crypto::cryp::SymmetricBlockCipherCtx::SetKey`_ was never called.

   (`RS_CRYPTO_02107`_, `RS_CRYPTO_02201`_)

   .. verify:: Query transformation direction
      :id: VC_SWS_CRYPT_01508

      Deploy a SymmetricKey to an instance of SymmetricBlockCipherCtx choosing either en- or decryption and verify GetTransformation() returns the transformation direction selected. Verify error handling.

.. sw_req:: SWS_CRYPT_01506
   :id: SWS_CRYPT_01506
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMCIPHERIMPL
   
   The interface `SWS_CRYPT_23702.ara::crypto::cryp::SymmetricBlockCipherCtx::GetCryptoService`_ shall return a unique pointer to the `ara::crypto::cryp::CryptoService`_ associated with this context.

   (`RS_CRYPTO_02107`_, `RS_CRYPTO_02201`_)

   .. verify:: Get CryptoService
      :id: VC_SWS_CRYPT_01506

      Retrieve CryptoService and verify a valid instance is returned. Query information specific to the created context and verify it matches the expectation.

.. sw_req:: SWS_CRYPT_01503
   :id: SWS_CRYPT_01503
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMCIPHERIMPL
   
   The interface `SWS_CRYPT_23717.ara::crypto::cryp::SymmetricBlockCipherCtx::ProcessBlock`_ shall apply the configured transformation (encryption or decryption) to the provided ``ara::crypto::ReadOnlyMemRegion`` and return the result. Note: ``ProcessBlock`` shall not apply padding, but instead the size of the input buffer must be equal to the block-size.

   - ``ProcessBlock`` shall return a ``CryptoErrorDomain::kUninitializedContext`` error, if `SWS_CRYPT_23710.ara::crypto::cryp::SymmetricBlockCipherCtx::SetKey`_ was never called.
   - ``ProcessBlock`` shall return a ``CryptoErrorDomain::kInvalidInputSize`` error, if the size of the input buffer is not equal to the block-size.

   (`RS_CRYPTO_02201`_)

   .. verify:: Block processing
      :id: VC_SWS_CRYPT_01503

      Instantiate a SymmetricBlockCipherCtx, deploy a key with either en- or decryption selected and verify a single, full block of data (size depends on algorithm, e.g. 16 Byte for AES-128) is correctly processed. Verify error handling.

.. sw_req:: SWS_CRYPT_01504
   :id: SWS_CRYPT_01504
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMCIPHERIMPL
   
   The interface `SWS_CRYPT_23715.ara::crypto::cryp::SymmetricBlockCipherCtx::ProcessBlocks`_ shall apply the configured transformation (encryption or decryption) to the provided `ara::crypto::ReadOnlyMemRegion`_ and return the result. Note: ``ProcessBlocks`` shall not apply padding, but instead the size of the input buffer must be a multiple of the block-size.

   - ``ProcessBlock`` shall return a ``CryptoErrorDomain::kUninitializedContext`` error, if `SWS_CRYPT_23710.ara::crypto::cryp::SymmetricBlockCipherCtx::SetKey`_ was never called.
   - ``ProcessBlock`` shall return a ``CryptoErrorDomain::kInvalidInputSize`` error, if the size of the input buffer is not a multiple of the block-size.

   (`RS_CRYPTO_02201`_)

   .. verify:: Multiple block processing
      :id: VC_SWS_CRYPT_01504

      Instantiate a SymmetricBlockCipherCtx, deploy a key with either en- or decryption selected and verify data equal in size to a multiple of the block size (size depends on algorithm, e.g. 16 Byte for AES-128) is correctly processed. Verify error handling.


.. _subsubsubsec_3a_Streamcipher:

Stream Cipher
"""""""""""""

A `Stream Cipher`_ is used for `SymmetricKey`_ cryptography, or when the same key is used to encrypt and decrypt data. `Stream Cipher`_\ s encrypt pseudo-random sequences with bits of plain-text in order to generate cipher-text, usually with XOR. `Stream Cipher`_\ s are good for fast implementations with low resource consumption. These two features help the defender implement resistance strategies in devices that may not have the resources for a `Block Cipher`_ implementation. `Stream Cipher`_\ s can be broadly classified into those that work better in hardware and those that work better in software. `Stream Cipher`_\ s are commonly used to protect data in motion, such as encrypting data on the network.

.. sw_req:: SWS_CRYPT_01651
   :id: SWS_CRYPT_01651
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23602.ara::crypto::cryp::StreamCipherCtx::GetBlockService`_ shall return a unique pointer to the `ara::crypto::cryp::BlockService`_ associated with this context.

   (`RS_CRYPTO_02107`_, `RS_CRYPTO_02201`_)

   .. verify:: Get BlockService
      :id: VC_SWS_CRYPT_01651

      Retrieve a BlockService and verify a valid instance is returned. Query information specific to the created context and verify it matches the expectation.

.. sw_req:: SWS_CRYPT_01658
   :id: SWS_CRYPT_01658
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL

   The interface `SWS_CRYPT_23620.ara::crypto::cryp::StreamCipherCtx::CountBytesInCache`_ shall return the number of input data bytes currently held in the context cache.

   (`RS_CRYPTO_02201`_)

   .. verify:: StreamCipherCtx CountBytesInCache
      :id: VC_SWS_CRYPT_01658

      Call the method and verify that its output is as expected.

Note, that the above requirement applies only to block-wise modes when the user supplied input data that is not a multiple of the block-size. In this case the last data chunk, which cannot be processed because it is less than the block-size, must be cached until the next data processing call adds sufficient data to complete the block-size (and continue processing).

.. sw_req:: SWS_CRYPT_01659
   :id: SWS_CRYPT_01659
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23623.ara::crypto::cryp::StreamCipherCtx::SetKey`_ shall configure this context for encryption or decryption according to the provided `ara::crypto::CryptoTransform`_ and ensure that the provided `SWS_CRYPT_23710.ara::crypto::cryp::SymmetricKey`_ is used for the following en/decryption.

   - ``SetKey`` shall return a ``CryptoErrorDomain::kIncompatibleObject`` error, if the provided ``SymmetricKey`` belongs to a different ``ara::crypto::cryp::CryptoProvider`` instance.
   - ``SetKey`` shall return a ``CryptoErrorDomain::kUsageViolation`` error, if the provided transformation direction (\ ``CryptoTransform::kEncrypt`` or ``CryptoTransform::kDecrypt``\ ) does not match the ``ara::crypto::AllowedUsageFlags`` (\ ``kAllowDataEncryption`` or ``kAllowDataDecryption``\ ) of the provided ``SymmetricKey``.

   (`RS_CRYPTO_02201`_)

   .. verify:: StreamCipherCtx SetKey
      :id: VC_SWS_CRYPT_01659

      Deploy a SymmetricKey to an instance of StreamCipherCtx using either en- or decryption and verify en- or decrypt operation is as expected. Verify error handling.

.. sw_req:: SWS_CRYPT_01660
   :id: SWS_CRYPT_01660
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23624.ara::crypto::cryp::StreamCipherCtx::GetTransformation`_ shall return the `ara::crypto::CryptoTransform`_ that was provided in the last valid call to `SWS_CRYPT_23710.ara::crypto::cryp::StreamCipherCtx::SetKey`_.

   - ``GetTransformation`` shall return a ``CryptoErrorDomain::kUninitializedContext`` error, if `SWS_CRYPT_23710.ara::crypto::cryp::StreamCipherCtx::SetKey`_ was never called.

   (`RS_CRYPTO_02201`_)

   .. verify:: StreamCipherCtx transformation direction
      :id: VC_SWS_CRYPT_01660

      Retrieve transformation direction from an instance of StreamCipherCtx after a SymmetricKey was deployed and verify transformation direction is as configured during key deployment.

.. sw_req:: SWS_CRYPT_01661
   :id: SWS_CRYPT_01661
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23611.ara::crypto::cryp::StreamCipherCtx::IsBytewiseMode`_ shall return TRUE, if the algorithm specified during context creation supports updating data byte-wise. It shall return FALSE, if the algorithm can process only data in multiples of the block-size.

   (`RS_CRYPTO_02201`_)

   .. verify:: Byte-wise stream support
      :id: VC_SWS_CRYPT_01661

      Instantiate a StreamCipherCtx with defined algorithm and verify returned byte-wise property matches expectation.

Some operation modes of specific `Stream Cipher`_\ s are seekable, e.g., `DOC_rfc5930`_, `DOC_rfc7905`_, or `DOC_Canniere_triviumspecifications`_, and others are not. Seekable means that the user can efficiently seek to any position in the data stream in constant time. If the user needs such functionality and it is unclear if the chosen algorithm provides this kind of functionality, the support of such a mode can be queried.

.. sw_req:: SWS_CRYPT_01662
   :id: SWS_CRYPT_01662
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23612.ara::crypto::cryp::StreamCipherCtx::IsSeekableMode`_ shall return TRUE, if the algorithm specified during context creation supports seek operations.

   (`RS_CRYPTO_02201`_)

   .. verify:: Seekable support
      :id: VC_SWS_CRYPT_01662

      Instantiate a StreamCipherCtx with defined algorithm and verify returned seekable property matches expectation.

.. sw_req:: SWS_CRYPT_01653
   :id: SWS_CRYPT_01653
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23613.ara::crypto::cryp::StreamCipherCtx::Seek`_ shall increment/decrement the position of the next byte to process according to the provided ``offset``. If the second and optional boolean parameter equals TRUE, ``offset`` shall be counted from the start of the stream.

   - ``Seek`` shall return a ``CryptoErrorDomain::kUnsupported`` error, if this context does not support seeking.
   - ``Seek`` shall return a ``CryptoErrorDomain::kProcessingNotStarted`` error, if processing was not started by successfully calling ``Start`` or has already been terminated by successfully calling ``FinishBytes``.
   - ``Seek`` shall return a ``CryptoErrorDomain::kBelowBoundary`` error, if the absolute seek position is negative.
   - ``Seek`` shall return a ``CryptoErrorDomain::kInvalidArgument`` error, if the interface `SWS_CRYPT_23611.ara::crypto::cryp::StreamCipherCtx::IsBytewiseMode`_ returns FALSE and the ``offset`` is not aligned on the block boundary.

   (`RS_CRYPTO_02201`_)

   .. verify:: Seek functionality
      :id: VC_SWS_CRYPT_01653

      Instantiate StreamCipherCtx with algorithm AES-CTR and verify seeking is supported incrementally and in absolute terms (seek = en/decrypt a block of data that is in the middle/end of the full data). Verify error handling.

.. sw_req:: SWS_CRYPT_01654
   :id: SWS_CRYPT_01654
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23625.ara::crypto::cryp::StreamCipherCtx::Start`_ shall initialize the context either with an optional `ara::crypto::ReadOnlyMemRegion`_ or a mandatory `ara::crypto::cryp::SecretSeed`_. If the size of initialization data is larger than required by the context, only the leading bytes shall be used.

   - ``Start`` shall return a ``CryptoErrorDomain::kUninitializedContext`` error, if ``SetKey`` was never called on this context.
   - ``Start`` shall return a ``CryptoErrorDomain::kInvalidInputSize`` error, if not enough initialization data has been provided.
   - ``Start`` shall return a ``CryptoErrorDomain::kUnsupported`` error, if the algorithm selected during context creation does not support initialization but initialization data has been provided nonetheless.
   - ``Start`` shall return a ``CryptoErrorDomain::kUsageViolation`` error, if the transformation direction provided by a call to ``StreamCipherCtx::SetKey`` (\ ``CryptoTransform::kEncrypt`` or ``CryptoTransform::kDecrypt``\ ) does not match the ``ara::crypto::AllowedUsageFlags`` (\ ``kAllowDataEncryption`` or ``kAllowDataDecryption``\ ) of the provided ``SecretSeed``.

   (`RS_CRYPTO_02201`_)

   .. verify:: Starting a StreamCipherCtx
      :id: VC_SWS_CRYPT_01654

      Initialize a "CBC/AES-128" StreamCipherCtx by calling Start() with a 32-Byte ReadOnlyMemRegion IV and with a known 16-Byte SecretSeed as IV, verify expected result after execution of known encrypt operation. Verify error handling.
	  Note: CryptoErrorDomain::kUnsupported cannot be tested, because we currently do not support stream ciphers that do NOT need an IV.
   
``Start`` can be called even if processing has already been started by calling for example ``ProcessBlocks``. In this case ``Start`` will cancel the previous transformation and discard the intermediate result, and re-initialize the context for the new transformation.

Note: `SWS_CRYPT_23625.ara::crypto::cryp::StreamCipherCtx::Start`_ must be called even if the selected algorithm does not support initialization. In this case an empty `ara::crypto::ReadOnlyMemRegion`_ must be provided.

.. sw_req:: SWS_CRYPT_01655
   :id: SWS_CRYPT_01655
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23614.ara::crypto::cryp::StreamCipherCtx::ProcessBlocks`_ shall apply the configured transformation (encryption or decryption) to the provided data. If the data has been provided as a `ara::crypto::ReadOnlyMemRegion`_, ``ProcessBlock`` shall return the processed data. If the data was provided as a `ara::crypto::ReadWriteMemRegion`_, the input data shall be overwritten with the processed data. Note: the size of the input or input and output buffer must be a multiple of the block-size.

   - ``ProcessBlock`` shall return a ``CryptoErrorDomain::kInvalidUsageOrder`` error, if this interface is called after `SWS_CRYPT_23616.ara::crypto::cryp::StreamCipherCtx::ProcessBytes`_ has been called.
   - ``ProcessBlock`` shall return a ``CryptoErrorDomain::kInvalidInputSize`` error, if the size of the input buffer is not a multiple of the block-size.
   - ``ProcessBlock`` shall return a ``CryptoErrorDomain::kProcessingNotStarted`` error, if processing was not started by successfully calling ``Start`` or has already been terminated by successfully calling ``FinishBytes``.

   (`RS_CRYPTO_02201`_)

   .. verify:: StreamCipherCtx data processing
      :id: VC_SWS_CRYPT_01655

      Execute transformation on 32-Byte of known data, and verify the return value when providing the data as ReadOnlyMemRegion; verify also the content of the provided ReadWriteMemRegion when the data was provided by a ReadWriteMemRegion. Verify error handling.

.. sw_req:: SWS_CRYPT_01656
   :id: SWS_CRYPT_01656
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23616.ara::crypto::cryp::StreamCipherCtx::ProcessBytes`_ shall apply the configured transformation (encryption or decryption) to the provided data and return the result. Note: the size of the input buffer does not need to be a multiple of the block-size. Therefore, if ``IsBytewiseMode`` equals FALSE, ``ProcessBytes`` shall keep an internal buffer equal in size to the block-size and only process full blocks of data. If a call to this interface left unprocessed data in the buffer, the subsequent call's input data shall continue filling the buffer until it can be processed.

   - ``ProcessBlock`` shall return a ``CryptoErrorDomain::kProcessingNotStarted`` error, if processing was not started by successfully calling ``Start`` or has already been terminated by successfully calling ``FinishBytes``.

   (`RS_CRYPTO_02201`_)

   .. verify:: StreamCipherCtx ProcessBytes
      :id: VC_SWS_CRYPT_01656

      Call the method with known data and check its output is as expected. Verify error handling.

.. sw_req:: SWS_CRYPT_01657
   :id: SWS_CRYPT_01657
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The interface `SWS_CRYPT_23618.ara::crypto::cryp::StreamCipherCtx::FinishBytes`_ shall apply the configured transformation (encryption or decryption) to the provided data for the last and final time, and return the result. If ``IsBytewiseMode`` equals FALSE and the provided data is insufficient to end processing with a completely filled internal block-size buffer (cache), then padding shall be applied according to the algorithm selected when creating this context. For decryption the padding shall be removed before returning the processed data.

   - ``FinishBytes`` shall return a ``CryptoErrorDomain::kProcessingNotStarted`` error, if processing was not started by successfully calling ``Start`` or has already been terminated by successfully calling ``FinishBytes``.

   (`RS_CRYPTO_02201`_)

   .. verify:: Finish StreamCipherCtx
      :id: VC_SWS_CRYPT_01657

      Finalize a StreamCipherCtx decryption on known data using FinishBytes() to provide the last block of data and repeat this procedure using a feedback mode of AES on data that is not aligned on the block size; in both cases verify expected result. and Verify error handling.

Some `Stream Cipher`_ need an exact multiple of the block length in byte. If the length of the data to be encrypted is not an exact multiple, it must be padded to make it so. Available padding schemes are for example, `DOC_rfc2898`_, `DOC_rfc8018`_, `DOC_rfc2315`_, or `DOC_ANSI_3a_1988_3a_FIE`_.


Authenticated Encryption
^^^^^^^^^^^^^^^^^^^^^^^^

Authenticated Encryption (\ `AE`_\ ) or Authenticated Encryption with Associated Data (\ `AEAD`_\ ) provide confidentiality and data authenticity simultaneously. `AEAD`_ adds the ability to check the integrity and authenticity of some Associated Data (AD), also called ''additional authenticated data''. Additionally, this mechanism adds an `Message Authentication Code`_ (\ `MAC`_\ ), as described in chapter `Message Authentication Code (MAC)`_, to conform that encrypted data is authentic.

Note: the class ``ara::crypto::cryp::AuthCipherCtx`` provides authenticity and confidentiality only for well known algorithm-protocols that derive both their properties from a single symmetric key (e.g. ChaCha20-Poly1305, aead/gimli24v1 or AES-GCM). To implement a custom authenticated-encryption protocol (following a pattern of Encrypt-then-Mac, Mac-then-encrypt or Encrypt-and-Mac) the classes ``ara::crypto::cryp::StreamCipherCtx`` and ``ara::crypto::cryp::MessageAuthnCodeCtx`` can be used.

.. sw_req:: SWS_CRYPT_01800
   :id: SWS_CRYPT_01800
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The functions `SWS_CRYPT_20312.ara::crypto::cryp::AuthCipherCtx::UpdateAssociatedData`_, `SWS_CRYPT_20313.ara::crypto::cryp::AuthCipherCtx::UpdateAssociatedData`_, `SWS_CRYPT_20314.ara::crypto::cryp::AuthCipherCtx::UpdateAssociatedData`_ shall return a ``CryptoErrorDomain::kInvalidUsageOrder`` error, if ``ProcessConfidentialData`` has already been called.

   (`RS_CRYPTO_02207`_)

   .. verify:: Error handling associated data AuthCipherCtx
      :id: VC_SWS_CRYPT_01800

      Verify no associated data can be provided after confidential data has been provided at least once.

.. sw_req:: SWS_CRYPT_01801
   :id: SWS_CRYPT_01801
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   If associated data is provided by calling `SWS_CRYPT_20312.ara::crypto::cryp::AuthCipherCtx::UpdateAssociatedData`_, `SWS_CRYPT_20313.ara::crypto::cryp::AuthCipherCtx::UpdateAssociatedData`_, `SWS_CRYPT_20314.ara::crypto::cryp::AuthCipherCtx::UpdateAssociatedData`_, the `MAC`_ calculation must be updated with the associated data.

   (`RS_CRYPTO_02207`_)

   .. verify:: Update MAC with associated data
      :id: VC_SWS_CRYPT_01801

      Verify the MAC calculation is updated when calling AuthCipherCtx::UpdateAssociatedData.

.. sw_req:: SWS_CRYPT_01802
   :id: SWS_CRYPT_01802
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   Calling ``UpdateAssociatedData`` is optional for the user. In this case the `MAC`_ shall be calculated over the confidential data only.

   (`RS_CRYPTO_02207`_)

   .. verify:: MAC update with only confidential data
      :id: VC_SWS_CRYPT_01802

      Verify MAC is calculated over confidential data only, i.e. when no associated data is provided.

.. sw_req:: SWS_CRYPT_01803
   :id: SWS_CRYPT_01803
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The function `SWS_CRYPT_23634.ara::crypto::cryp::AuthCipherCtx::ProcessConfidentialData`_ shall update the calculation of the `MAC`_ with the confidential data.

   (`RS_CRYPTO_02207`_)

   .. verify:: Confidential data update
      :id: VC_SWS_CRYPT_01803

      Verify MAC is calculated over confidential data.

.. sw_req:: SWS_CRYPT_01804
   :id: SWS_CRYPT_01804
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   If the transformation direction (\ `SWS_CRYPT_21715.ara::crypto::cryp::AuthCipherCtx::GetTransformation`_\ )is `ara::crypto::CryptoTransform.kEncrypt`_, `SWS_CRYPT_23634.ara::crypto::cryp::AuthCipherCtx::ProcessConfidentialData`_ shall also encrypt the provided plaintext data and return the ciphertext.

   (`RS_CRYPTO_02207`_)

   .. verify:: Verify AE encryption
      :id: VC_SWS_CRYPT_01804

      Verify ciphertext is returned after providing confidential data during encryption.

.. sw_req:: SWS_CRYPT_01805
   :id: SWS_CRYPT_01805
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   If the transformation direction is `ara::crypto::CryptoTransform.kDecrypt`_, `SWS_CRYPT_23635.ara::crypto::cryp::AuthCipherCtx::ProcessConfidentialData`_ shall also decrypt the provided plaintext data and return the plaintext, only if the calculated `MAC`_ matches the provided ``expectedTag``. If the calculated `MAC`_ does not match the provided ``expectedTag``, ``CryptoErrorDomain::kAuthTagNotValid`` error shall be returned instead.

   (`RS_CRYPTO_02207`_)

   .. verify:: Verify AE decryption
      :id: VC_SWS_CRYPT_01805

      Verify plaintext is returned after providing confidential data during decryption only if the calculated MAC matches the expected MAC.

.. sw_req:: SWS_CRYPT_01807
   :id: SWS_CRYPT_01807
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The `SWS_CRYPT_23911.ara::crypto::cryp::AuthCipherCtx::SetKey`_ interface of the ``AuthCipherCtx`` shall check the allowed-usage flags of the key parameter provided.The function shall return

   - a `ara::crypto::CryptoErrc.kUsageViolation`_ error, if `ara::crypto.kAllowDataEncryption`_ is not set and the transformation direction is ``CryptoTransform::kEncrypt``.
   - a `ara::crypto::CryptoErrc.kUsageViolation`_ error, if `ara::crypto.kAllowDataEncryption`_ is not set and the transformation direction is ``CryptoTransform::kDecrypt``.

   (`RS_CRYPTO_02207`_)

   .. verify:: Error handling AE SetKey
      :id: VC_SWS_CRYPT_01807

      Verify error handling.

.. sw_req:: SWS_CRYPT_01808
   :id: SWS_CRYPT_01808
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The function `SWS_CRYPT_24714.ara::crypto::cryp::AuthCipherCtx::Start`_ shall initialize the transformation using the provided `IV`_ or `Nonce`_. The function shall return:

   - a `ara::crypto::CryptoErrc.kUninitializedContext`_ error, if `SWS_CRYPT_23911.ara::crypto::cryp::AuthCipherCtx::SetKey`_ has not been called before.
   - a `ara::crypto::CryptoErrc.kInvalidInputSize`_ error, if the provided data is insufficient.
   - a `ara::crypto::CryptoErrc.kUnsupported`_ error, if the ``AlgId`` specified does not support an `IV`_ or a `Nonce`_.
   - a `ara::crypto::CryptoErrc.kUsageViolation`_ error, if a ``SecretSeed`` instance has been provided as the `IV`_ or `Nonce`_ and its allowed usage flags (\ `ara::crypto.kAllowDataEncryption`_ or `ara::crypto.kAllowDataDecryption`_\ ) do not match the transformation direction set by the `SWS_CRYPT_23911.ara::crypto::cryp::AuthCipherCtx::SetKey`_ function `ara::crypto::CryptoTransform.kEncrypt`_ or `ara::crypto::CryptoTransform.kDecrypt`_.

   (`RS_CRYPTO_02207`_)

   .. verify:: Verify AE start
      :id: VC_SWS_CRYPT_01808

      Verify authenticated encryption can be started with an IV. Verify error handling.

.. sw_req:: SWS_CRYPT_01811
   :id: SWS_CRYPT_01811
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_STREAMCIPHERIMPL
   
   The `SWS_CRYPT_20316.ara::crypto::cryp::AuthCipherCtx::GetDigest`_ function shall return the calculated `MAC`_ as raw data only after the ``ProcessConfidentialData`` has been successfully executed.

   (`RS_CRYPTO_02207`_)

   .. verify:: AE digest
      :id: VC_SWS_CRYPT_01811

      Verify the MAC of an authenticated encryption can be retrieved only after the confidential data has been processed.


Key Wrapping
^^^^^^^^^^^^

Key Wrapping (as defined in `DOC_rfc3394`_ and `DOC_rfc5649`_\ ) encapsulates key material, which is used for example to store a key in an unsecure environment or transport a key by an unsecure channel. Wrapping a key is a kind of encryption of the key and contributes to confidentiality.

Wrapping a key requires a `KEK`_. With the call of the `CryptoAPI`_ interface the `KEK`_ is set (deployed) to the key wrapper algorithm context. Additionally, a ''direction'' indicator is used to define the transformation direction, such as wrapping, unwrapping, signature calculation, or signature verification.

.. sw_req:: SWS_CRYPT_02121
   :id: SWS_CRYPT_02121
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMKEYWRAPIMPL
   
   The interface `SWS_CRYPT_24013.ara::crypto::cryp::SymmetricKeyWrapperCtx::CalculateWrappedKeySize`_ shall calculate the size of the wrapped key based on the provided ``keyLength`` of the key to wrap and return the result.

   (`RS_CRYPTO_02208`_)

   .. verify:: Wrapped key size estimation
      :id: VC_SWS_CRYPT_02121

      Verify the estimation of the wrapped key size matches the expectation given known input data (key payload size, wrapping algorithm).

.. sw_req:: SWS_CRYPT_02122
   :id: SWS_CRYPT_02122
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMKEYWRAPIMPL
   
   The interface `SWS_CRYPT_24018.ara::crypto::cryp::SymmetricKeyWrapperCtx::SetKey`_ shall configure this context for encryption or decryption according to the provided `ara::crypto::CryptoTransform`_ and ensure the provided `ara::crypto::cryp::SymmetricKey`_ is used as the key-encryption-key (KEK) for subsequent processing in this context.

   - ``SetKey`` shall return a ``CryptoErrorDomain::kIncompatibleObject`` error, if the provided ``SymmetricKey`` belongs to a different ``ara::crypto::cryp::CryptoProvider`` instance.
   - ``SetKey`` shall return a ``CryptoErrorDomain::kUsageViolation`` error, if the provided transformation direction (\ ``CryptoTransform::kEncrypt`` or ``CryptoTransform::kDecrypt``\ ) does not match the ``ara::crypto::AllowedUsageFlags`` (\ ``kAllowKeyExporting`` or ``kAllowKeyImporting``\ ) of the provided ``SymmetricKey``.

   (`RS_CRYPTO_02208`_)

   .. verify:: Key wrap SetKey
      :id: VC_SWS_CRYPT_02122

      Deploy a known SymmetricKey to an instance of SymmetricKeyWrapperCtx and execute the wrapping on known data; verify the deployed key was used by comparing the result with expected data. Verify error handling.

.. sw_req:: SWS_CRYPT_02123
   :id: SWS_CRYPT_02123
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMKEYWRAPIMPL
   
   Only the key and transformation direction specified by the last valid call of `SWS_CRYPT_24018.ara::crypto::cryp::SymmetricKeyWrapperCtx::SetKey`_ shall be used for the subsequent encryption or decryption operation.

   (`RS_CRYPTO_02107`_, `RS_CRYPTO_02201`_)

   .. verify:: Multiple SetKey
      :id: VC_SWS_CRYPT_02123

      Deploy a random SymmetricKey to an instance of SymmetricKeyWrapperCtx, subsequently deploy a second known SymmetricKey and execute the wrapping on known data; verify the last deployed key was used by comparing the result with expected data.

.. sw_req:: SWS_CRYPT_02104
   :id: SWS_CRYPT_02104
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMKEYWRAPIMPL
   
   The interface `SWS_CRYPT_24012.ara::crypto::cryp::SymmetricKeyWrapperCtx::GetMaxTargetKeyLength`_ shall return the maximum bit-length of the payload (key-material) that can be protected by the algorithm specified during context creation.

   (`RS_CRYPTO_02208`_)

   .. verify:: Max payload length in bit
      :id: VC_SWS_CRYPT_02104

      Verify GetMaxTargetKeyLength returns the expected maximum payload bit-length supported by a specific wrapping algorithm.

.. sw_req:: SWS_CRYPT_02106
   :id: SWS_CRYPT_02106
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMKEYWRAPIMPL
   
   The interface `SWS_CRYPT_24011.ara::crypto::cryp::SymmetricKeyWrapperCtx::GetTargetKeyGranularity`_ shall return the granularity in Bytes of the payload (key-material) that can be protected by the algorithm specified during context creation.

   (`RS_CRYPTO_02208`_)

   .. verify:: Key wrap granularity
      :id: VC_SWS_CRYPT_02106

      Verify GetTargetKeyGranularity returns the expected minimum payload size that can be wrapped by a specific wrapping algorithm.

The granularity of key-material refers to the minimum key-size that can be protected and implies that the actual key-size has to be a multiple of this value.

.. sw_req:: wrap
   :id: SWS_CRYPT_02105
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMKEYWRAPIMPL
   
   The interface `SWS_CRYPT_24014.ara::crypto::cryp::SymmetricKeyWrapperCtx::WrapKeyMaterial`_ shall execute the key-wrap operation on the key-material of the provided ``ara::crypto::RestrictedUseObject`` and return the result.

   - ``WrapKeyMaterial`` shall return a ``CryptoErrorDomain::kInvalidInputSize`` error, if the length of the provided ``ara::crypto::RestrictedUseObject`` is unsupported by the algorithm specified during context creation.
   - ``WrapKeyMaterial`` shall return a ``CryptoErrorDomain::kUninitializedContext`` error, if `SWS_CRYPT_24018.SymmetricKeyWrapperCtx::SetKey`_ was never called.
   - ``WrapKeyMaterial`` shall return a ``CryptoErrorDomain::kUsageViolation`` error, if the ``kAllowExport`` flag is not set in the ``ara::crypto::AllowedUsageFlags`` of the provided ``ara::crypto::RestrictedUseObject``, or if the ``kAllowKeyExporting`` flag of the ``ara::crypto::AllowedUsageFlags`` is not set for the ``SymmetricKey`` specified in the ``SetKey`` call.

   (`RS_CRYPTO_02208`_)

   .. verify:: Key wrap
      :id: VC_SWS_CRYPT_02105

      Wrap known key material using a SymmetricKeyWrapperCtx with defined configuration; verify result is as expected. Verify error handling.

The flags ``ara::crypto::AllowedUsageFlags`` (\ ``kAllowKeyExporting`` or ``kAllowKeyImporting``\ ) are set for the provided ``SymmetricKey``.

Note: this interface was designed to support for example RFC3394 or RFC5649.

.. sw_req:: unwrap
   :id: SWS_CRYPT_02107
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMKEYWRAPIMPL
   
   The interface `SWS_CRYPT_24016.ara::crypto::cryp::SymmetricKeyWrapperCtx::UnwrapKey`_ shall execute the key-unwrap operation on the provided `ara::crypto::ReadOnlyMemRegion`_ and return a unique smart pointer to the instantiated ``ara::crypto::RestrictedUseObject``. ``UnwrapKey`` shall also apply the provided ``ara::crypto::AllowedUsageFlags`` and ``ara::crypto::CryptoAlgId`` to the created ``RestrictedUseObject``.

   (`RS_CRYPTO_02208`_)

   .. verify:: RestrictedUseObject unwrap
      :id: VC_SWS_CRYPT_02107

      Unwrap wrapped known key material using a SymmetricKeyWrapperCtx with defined configuration; verify result by executing a cryptographic transformation with the unwrapped key on known data. Verify allowed usage is set correctly on the instantiated unwrapped RestrictedUseObject.

.. sw_req:: unwrap
   :id: SWS_CRYPT_02108
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMKEYWRAPIMPL
   
   The interface `SWS_CRYPT_24015.ara::crypto::cryp::SymmetricKeyWrapperCtx::UnwrapSeed`_ shall execute the key-unwrap operation on the provided `ara::crypto::ReadOnlyMemRegion`_ and return a unique smart pointer to the instantiated ``ara::crypto::SecretSeed``. ``UnwrapSeed`` shall also apply the provided ``ara::crypto::AllowedUsageFlags`` and ``ara::crypto::CryptoAlgId`` to the created ``SecretSeed``.

   (`RS_CRYPTO_02208`_)

   .. verify:: SecretSeed unwrap
      :id: VC_SWS_CRYPT_02108

      Unwrap wrapped known seed using a SymmetricKeyWrapperCtx with defined configuration; verify result by executing a cryptographic transformation with the unwrapped SecretSeed on known data. Verify allowed usage is set correctly on the instantiated unwrapped SecretSeed.

.. sw_req:: error handling during unwrap
   :id: SWS_CRYPT_02109
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SYMKEYWRAPIMPL
   
   The interfaces `SWS_CRYPT_24015.SymmetricKeyWrapperCtx::UnwrapSeed`_ and `SWS_CRYPT_24016.SymmetricKeyWrapperCtx::UnwrapKey`_ shall

   - return a ``CryptoErrorDomain::kInvalidInputSize`` error, if the length of the provided ``ara::crypto::ReadOnlyMemRegion`` is unsupported by the algorithm specified during context creation.
   - return a ``CryptoErrorDomain::kUninitializedContext`` error, if `SWS_CRYPT_24018.SymmetricKeyWrapperCtx::SetKey`_ was never called.
   - return a ``CryptoErrorDomain::kUsageViolation`` error, if the ``kAllowKeyImporting`` flag of the ``ara::crypto::AllowedUsageFlags`` is not set for the ``SymmetricKey`` specified in the ``SetKey`` call.

   (`RS_CRYPTO_02208`_)

   .. verify:: Unwrap error handling
      :id: VC_SWS_CRYPT_02109

      Verify error handling.


Digital signatures
^^^^^^^^^^^^^^^^^^

Digital signature contributes to goal authenticity when information is transferred. Guaranteeing the authenticity of the information asymmetric cryptography is used, where the information is signed by a private key and verified later by using the matching public key. When the verification is successful, the receiver of the information can be sure that the owner of the private key is the sender of the information.

.. sw_req:: SWS_CRYPT_02411
   :id: SWS_CRYPT_02411
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGRECOVERYIMPL
   
   The `ara::crypto::cryp::MsgRecoveryPublicCtx`_ shall implement digital signature verification with message recovery according to `DOC_ISOIEC9796_2d_2`_.

   (`RS_CRYPTO_02204`_)

   .. verify:: Verify msg recovery
      :id: VC_SWS_CRYPT_02411

      Verify signature verification with message recovery on known data.

.. sw_req:: SWS_CRYPT_02412
   :id: SWS_CRYPT_02412
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SIGENCODEIMPL

   The `ara::crypto::cryp::SigEncodePrivateCtx`_ shall implement digital signature generation with message encoding according to `DOC_ISOIEC9796_2d_2`_.

   (`RS_CRYPTO_02204`_)

   .. verify:: Sign msg encoding
      :id: VC_SWS_CRYPT_02412

      Verify message signing with encoding into the generated signature on known data.

.. sw_req:: SWS_CRYPT_02413
   :id: SWS_CRYPT_02413
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SIGNERPRIVATEIMPL
   
   The `ara::crypto::cryp::SignerPrivateCtx`_ shall implement digital signature generation.

   (`RS_CRYPTO_02204`_)

   .. verify:: Signer
      :id: VC_SWS_CRYPT_02413

      Generate a valid digital signature with SignerPrivateCtx.

.. sw_req:: SWS_CRYPT_02414
   :id: SWS_CRYPT_02414
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_VERIFIERPUBLICIMPL
   
   The `ara::crypto::cryp::VerifierPublicCtx`_ shall implement digital signature verification.

   (`RS_CRYPTO_02204`_)

   .. verify:: Verifier
      :id: VC_SWS_CRYPT_02414

      Verify a valid digital signature with VerifierPublicCtx.

.. sw_req:: SWS_CRYPT_01820
   :id: SWS_CRYPT_01820
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_VERIFIERPUBLICIMPL
   
   The interface `SWS_CRYPT_24115.ara::crypto::cryp::VerifierPublicCtx::SetKey`_ shall ensure the provided `ara::crypto::cryp::PrivateKey`_ is used in the following signature generation. The interface shall return

   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if the allowed usage flag `ara::crypto.kAllowSignature`_ of the provided `ara::crypto::cryp::PrivateKey`_ is not set.
   - `ara::crypto::CryptoErrc.kIncompatibleArguments`_ error, if the provided `ara::crypto::cryp::PrivateKey`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kIncompatibleArguments`_ error, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::PrivateKey`_ is not compatible with the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02207`_)

   .. verify:: DSA set private key
      :id: VC_SWS_CRYPT_01820

      Deploy a known PrivateKey to an instance of SignerPrivateCtx and generate a signature on known data; verify result matches expectation. Verify error handling.

.. sw_req:: SWS_CRYPT_01821
   :id: SWS_CRYPT_01821
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_VERIFIERPUBLICIMPL
   
   The interface `SWS_CRYPT_24115.ara::crypto::cryp::VerifierPublicCtx::SetKey`_ shall ensure the provided `ara::crypto::cryp::PublicKey`_ is used in the following signature verification. The interface shall return

   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if the allowed usage flag `ara::crypto.kAllowVerification`_ of the provided `ara::crypto::cryp::PublicKey`_ is not set.
   - `ara::crypto::CryptoErrc.kIncompatibleArguments`_ error, if the provided `ara::crypto::cryp::PublicKey`_ belongs to a different ``ara::crypto::cryp::CryptoProvider`` instance.
   - `ara::crypto::CryptoErrc.kIncompatibleArguments`_ error, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::PublicKey`_ is not compatible with the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02207`_)

   .. verify:: DSA set public key
      :id: VC_SWS_CRYPT_01821

      Deploy a known PublicKey to an instance of VerifierPublicCtx and verify a known signature on known data; verify result matches expectation. Verify error handling.

.. sw_req:: SWS_CRYPT_01822
   :id: SWS_CRYPT_01822
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SIGENCODEIMPL
   
   The interface `SWS_CRYPT_23211.ara::crypto::cryp::SigEncodePrivateCtx::SetKey`_ shall ensure the provided `ara::crypto::cryp::PrivateKey`_ is used in the following signature generation with message encoding. The interface shall return

   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if the allowed usage flag `ara::crypto.kAllowSignature`_ of the provided `ara::crypto::cryp::PrivateKey`_ is not set.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ error, if the provided `ara::crypto::cryp::PrivateKey`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ error, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::PrivateKey`_ is not compatible with the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02207`_)

   .. verify:: SigEncode set key
      :id: VC_SWS_CRYPT_01822

      Deploy a known PrivateKey to an instance of SigEncodePrivateCtx and generate a signature on known data; verify result matches expectation. Verify error handling.

.. sw_req:: SWS_CRYPT_01823
   :id: SWS_CRYPT_01823
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGRECOVERYIMPL
   
   The interface `SWS_CRYPT_22211.ara::crypto::cryp::MsgRecoveryPublicCtx::SetKey`_ shall ensure the provided `ara::crypto::cryp::PublicKey`_ is used in the following signature verification with message decoding. The interface shall return

   - `ara::crypto::CryptoErrc.kUsageViolation`_ error, if the allowed usage flag `ara::crypto.kAllowVerification`_ of the provided `ara::crypto::cryp::PublicKey`_ is not set.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_\ error, if the provided `ara::crypto::cryp::PublicKey`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ error, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::PublicKey`_ is not compatible with the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02207`_)

   .. verify:: Msg recovery set key
      :id: VC_SWS_CRYPT_01823

      Deploy a known PublicKey to an instance of MsgRecoveryPublicCtx and verify a known signature and recover message; verify result matches expectation. Verify error handling.

.. sw_req:: Pre-hashed signing
   :id: SWS_CRYPT_02415
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SIGNERPRIVATEIMPL
   
   The interfaces `SWS_CRYPT_23511.ara::crypto::cryp::SignerPrivateCtx::SignPreHashed`_ and `SWS_CRYPT_23513.ara::crypto::cryp::SignerPrivateCtx::SignPreHashed`_ shall implement the signing algorithm configured for this context without hashing. Note: hashing has already been applied by the user. Both interfaces shall return

   - `ara::crypto::CryptoErrc.kProcessingNotFinished`_ , if a `ara::crypto::cryp::HashFunctionCtx`_ has been supplied and the hash value computation has not been finished.
   - `ara::crypto::CryptoErrc.kUninitializedContext`_ , if `SWS_CRYPT_23515.ara::crypto::cryp::SignerPrivateCtx::SetKey`_ was not called before.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_ , if the supplied `ara::crypto::ReadOnlyMemRegion`_ parameter ``hashValue`` or ``context`` is incompatible with the configured signature algorithm.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_ , if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::HashFunctionCtx`_ or the directly provided `ara::crypto::CryptoAlgId`_ is incompatible with the configured signature algorithm.

   (`RS_CRYPTO_02204`_)

   .. verify:: Sign prehashed
      :id: VC_SWS_CRYPT_02415

      Sign prehashed data and verify result matches expectation. Verify error handling.

.. sw_req:: Signing
   :id: SWS_CRYPT_02416
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SIGNERPRIVATEIMPL
   
   The interface `SWS_CRYPT_23512.ara::crypto::cryp::SignerPrivateCtx::Sign`_ shall implement the signing algorithm configured for this context. The interface shall return

   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_23515.ara::crypto::cryp::SignerPrivateCtx::SetKey`_ was not called before.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_, if a supplied `ara::crypto::ReadOnlyMemRegion`_ parameter's size is incompatible with the configured signature algorithm.

   (`RS_CRYPTO_02204`_)

   .. verify:: Sign
      :id: VC_SWS_CRYPT_02416

      Sign known data with known Privatekey and verify result matches expectation. Verify error handling.

.. sw_req:: Pre-hashed verification
   :id: SWS_CRYPT_02417
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_VERIFIERPUBLICIMPL
   
   The functions `SWS_CRYPT_24111.ara::crypto::cryp::VerifierPublicCtx::VerifyPrehashed`_, `SWS_CRYPT_24113.ara::crypto::cryp::VerifierPublicCtx::VerifyPrehashed`_ and `SWS_CRYPT_24114.ara::crypto::cryp::VerifierPublicCtx::VerifyPrehashed`_ shall implement the verification algorithm configured for this context without hashing. Note: hashing has already been applied by the user. All interfaces shall return

   - `ara::crypto::CryptoErrc.kProcessingNotFinished`_, if a `ara::crypto::cryp::HashFunctionCtx`_ has been supplied and the hash value computation has not been finished.
   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_24115.ara::crypto::cryp::VerifierPublicCtx::SetKey`_ was not called before.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_, if the supplied `ara::crypto::ReadOnlyMemRegion`_ parameter ``hashValue`` or ``context`` or ``signature`` is incompatible with the configured signature algorithm.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::HashFunctionCtx`_ or the directly provided `ara::crypto::CryptoAlgId`_ is incompatible with the configured signature algorithm.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the `ara::crypto::CryptoAlgId`_ of this context does not match the `ara::crypto::CryptoAlgId`_ of signature; or the required `ara::crypto::CryptoAlgId`_ of the hash is not `ara::crypto.kAlgIdDefault`_ and the required hash `ara::crypto::CryptoAlgId`_ of this context does not match ``hashAlgId`` or the hash `ara::crypto::CryptoAlgId`_ of signature.
   - `ara::crypto::CryptoErrc.kIncompatibleArguments`_, if the provided hash `ara::crypto::CryptoAlgId`_ is not `ara::crypto.kAlgIdDefault`_ and the `ara::crypto::CryptoAlgId`_ of the provided signature object does not match the provided hash `ara::crypto::CryptoAlgId`_.
   - `ara::crypto::CryptoErrc.kBadObjectReference`_, if the provided signature object does not reference the public key loaded to the context, i.e. if the COUID of the public key in the context is not equal to the COUID referenced from the signature object.

   (`RS_CRYPTO_02204`_)

   .. verify:: Verify prehashed
      :id: VC_SWS_CRYPT_02417

      Verify a prehashed message and verify result matches expectation. Verify error handling.

.. sw_req:: Truncation of hash value
   :id: SWS_CRYPT_02418
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_VERIFIERPUBLICIMPL
   
   The functions `SWS_CRYPT_24111.ara::crypto::cryp::VerifierPublicCtx::VerifyPrehashed`_ and `SWS_CRYPT_23511.ara::crypto::cryp::SignerPrivateCtx::SignPreHashed`_ shall truncate the provided hash value, if the bitlength of the provided hash value is larger than the bitlength used for signing/verification or if the configured algorithm `ara::crypto::CryptoAlgId`_ used to instantiate this context) allows the use of a hash-value with the provided bitlength and specifies a truncation.

   (`RS_CRYPTO_02204`_)

   .. verify:: Sign/Verify truncation of prehashed data
      :id: VC_SWS_CRYPT_02418

      Verify prehashed data of a size larger than expected (allowed by algorithm) is supported for VerifyPrehashed and SignPrehashed.

.. sw_req:: Signing
   :id: SWS_CRYPT_02419
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_VERIFIERPUBLICIMPL
   
   The interface `SWS_CRYPT_24112.ara::crypto::cryp::VerifierPublicCtx::Verify`_ shall implement the verification algorithm configured for this context. The interface shall return

   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_24115.ara::crypto::cryp::VerifierPublicCtx::SetKey`_ was not called before.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_, if a supplied `ara::crypto::ReadOnlyMemRegion`_ parameter's size is incompatible with the configured signature algorithm.

   (`RS_CRYPTO_02204`_)

   .. verify:: Verify
      :id: VC_SWS_CRYPT_02419

      Verify known signature with known PublicKey and verify result matches expectation. Verify error handling.

.. sw_req:: SWS_CRYPT_02421
   :id: SWS_CRYPT_02421
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGRECOVERYIMPL
   
   The interface `SWS_CRYPT_22215.ara::crypto::cryp::MsgRecoveryPublicCtx::DecodeAndVerify`_ shall decode the message from the provided signature and return the message after successful verification according to the configured context `ara::crypto::CryptoAlgId`_.

   (`RS_CRYPTO_02204`_)

   .. verify:: Decode and verify
      :id: VC_SWS_CRYPT_02421

      Verify a known signature and verify the result as well as the returned message matches the expectation.

Note: algorithms that compute a signature over a short message allow to embedd the message inside of the signature. Similarly, the reverse algorithms first decode the message and return it only after successful verification.

.. sw_req:: SWS_CRYPT_02420
   :id: SWS_CRYPT_02420
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_SIGENCODEIMPL

   The interface `SWS_CRYPT_23215.ara::crypto::cryp::SigEncodePrivateCtx::SignAndEncode`_ shall sign the provided input buffer (message) and encode the message into the generated signature according to the algorithm configured for this context. The interface shall return this signature with encoded message as a vector of bytes or

   - `ara::crypto::CryptoErrc.kInvalidInputSize`_, if the provided message data is larger than allowed by the configured context `ara::crypto::CryptoAlgId`_.
   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_23211.ara::crypto::cryp::SigEncodePrivateCtx::SetKey`_ has not been called before.

   (`RS_CRYPTO_02204`_)

   .. verify:: Sign and encode
      :id: VC_SWS_CRYPT_02420

      Sign a known message short enough to be encoded into the produced signature and verify the result matches the expectation. Verify error handling.

.. sw_req:: SWS_CRYPT_02422
   :id: SWS_CRYPT_02422
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_MSGRECOVERYIMPL
   
   The interface `SWS_CRYPT_22215.ara::crypto::cryp::MsgRecoveryPublicCtx::DecodeAndVerify`_ shall decode the message from the provided signature and return the message only after successful verification according to the algorithm configured for this context. The interface shall return

   - `ara::crypto::CryptoErrc.kInvalidInputSize`_, if the provided signature data is incomplete. Note: the configured context `ara::crypto::CryptoAlgId`_ expects more data than provided.
   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_22211.ara::crypto::cryp::MsgRecoveryPublicCtx::SetKey`_ has not been called before.
   - `ara::crypto::CryptoErrc.kAuthTagNotValid`_, if decoded message could not be verified.

   (`RS_CRYPTO_02204`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_02422

      <Verification criteria text>

The context is generated with an algorithm identifier as specified in chapter `Cryptographic Primitives Naming Convention`_.


Asymmetric encryption
^^^^^^^^^^^^^^^^^^^^^

Asymmetric encryption, asymmetric cryptography, or public key cryptography is a system, which is based on a pair of keys, public key and private key. As the name suggest, a public key can be distributed public to everyone without losing secrecy. Instead, a private key must be kept secret. Compared to symmetric cryptography, every user, who possesses the public key, can encrypt information, but only the user with the private key can decrypt the information.

.. sw_req:: Separation of asymmetric transformation directions
   :id: SWS_CRYPT_02700
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_ENCRYPTPUBLICIMPL, SC_CRYP_DECRYPTPRIVATEIMPL
   
   The `ara::crypto::cryp::EncryptorPublicCtx`_ shall implement the asymmetric encryption operation of a `plaintext`_ to a `ciphertext`_. The `ara::crypto::cryp::DecryptorPrivateCtx`_ shall implement the asymmetric decryption operation of a `ciphertext`_ to a `plaintext`_. It shall be possible to use both contexts independently.

   (`RS_CRYPTO_02202`_)

   .. verify:: Asym en/decryption
      :id: VC_SWS_CRYPT_02700

      Execute asymmetric encryption on known data and verify result matches expectation. Execute asymmetric decryption on known data and verify result matches expectation.

The separation of the encryption and decryption context allows an application or functional cluster to encrypt or decrypt independently based on their needs. When an application or functional cluster need both, encryption and decryption, it has to setup both contexts.

.. sw_req:: Creation of DecryptorPrivateCtx and EncryptorPublicCtx
   :id: SWS_CRYPT_02701
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_ENCRYPTPUBLICIMPL, SC_CRYP_DECRYPTPRIVATEIMPL
   
   The interface `SWS_CRYPT_20751.ara::crypto::cryp::CryptoProvider::CreateDecryptorPrivateCtx`_ shall return an instance of `ara::crypto::cryp::DecryptorPrivateCtx`_ implementing the algorithm specified by the provided parameter CryptoAlgId. The interface shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_, if the provided CryptoAlgId is not supported.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided CryptoAlgId is supported but does not refer assymetric decryption hashing.

   (`RS_CRYPTO_02202`_)

   .. verify:: Create DecryptorPrivateCtx
      :id: VC_SWS_CRYPT_02701

      Create an instance of DecryptorPrivateCtx and verify valid instance is returned. Verify error handling.

The ``AlgId`` is the implementation specific identifier that represents the algorithm name, as described in chapter `Cryptographic Primitives Naming Convention`_. With this identifier the context is setup matching the asymmetric algorithm. Here, the setup can influence the organization of the cryptographic material, the provided internal buffers for keys, input, or output data and the buffers length. Some asymmetric cryptographic algorithms need specific initialization parameters. All the specific needs of an asymmetric algorithm, the corresponding standards gives detailed insights how to setup internally the `Crypto Provider`_ and its supported cryptographic primitives.

The `Key Storage Provider`_ generates and manages the key as described in chapter `Key Generation`_. The key can either be generated or configured in the context of the application or functional cluster. When the `FC Crypto`_ provides the context no key is given. The application or functional cluster will provide the key. The key itself contains also the encoding as an attribute and will not provided by the application or functional cluster in the call of the `CryptoAPI`_ method.

.. sw_req:: SWS_CRYPT_02702
   :id: SWS_CRYPT_02702
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_ENCRYPTPUBLICIMPL
   
   The `SWS_CRYPT_21010.ara::crypto::cryp::EncryptorPublicCtx::SetKey`_ shall check the allowed-usage flags of the key parameter provided. If `ara::crypto.kAllowDataEncryption`_ is not set, a `ara::crypto::CryptoErrc.kUsageViolation`_ error shall be returned.

   (`RS_CRYPTO_02202`_)

   .. verify:: Aym encrypt set key error handling
      :id: VC_SWS_CRYPT_02702

      Verify error handling.

.. sw_req:: SWS_CRYPT_02703
   :id: SWS_CRYPT_02703
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_DECRYPTPRIVATEIMPL
   
   The `SWS_CRYPT_20810.ara::crypto::cryp::DecryptorPrivateCtx::SetKey`_ shall check the allowed-usage flags of the key parameter provided. If `ara::crypto.kAllowDataDecryption`_ is not set, a `ara::crypto::CryptoErrc.kUsageViolation`_ error shall be returned.

   (`RS_CRYPTO_02202`_)

   .. verify:: Aym decrypt set key error handling
      :id: VC_SWS_CRYPT_02703

      Verify error handling.

.. sw_req:: Encrypting
   :id: SWS_CRYPT_02704
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_ENCRYPTPUBLICIMPL
   
   The interfaces `SWS_CRYPT_21013.ara::crypto::cryp::EncryptorPublicCtx::ProcessBlock`_, `SWS_CRYPT_21012.ara::crypto::cryp::EncryptorPublicCtx::ProcessBlock`_ shall execute the encryption operation using the deployed public key.

   (`RS_CRYPTO_02202`_)

   .. verify:: Encrypt block
      :id: VC_SWS_CRYPT_02704

      Execute an asymmetric encrypt operation and verify result matches expectation.

.. sw_req:: Decrypting
   :id: SWS_CRYPT_02705
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_DECRYPTPRIVATEIMPL
   
   The interface `SWS_CRYPT_20813.ara::crypto::cryp::DecryptorPrivateCtx::ProcessBlock`_, `SWS_CRYPT_20812.ara::crypto::cryp::DecryptorPrivateCtx::ProcessBlock`_ shall execute the decryption operation using the deployed public key.

   (`RS_CRYPTO_02202`_)

   .. verify:: Decrypt block
      :id: VC_SWS_CRYPT_02705

      Execute an asymmetric decrypt operation and verify result matches expectation.

.. sw_req:: SWS_CRYPT_02706
   :id: SWS_CRYPT_02706
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_ENCRYPTPUBLICIMPL, SC_CRYP_DECRYPTPRIVATEIMPL
   
   If the parameter ``suppressPadding`` is set to FALSE, the interface ``ProcessBlock`` shall add padding as specified by the ``AlgId``. If the parameter ``suppressPadding`` is set to TRUE, the interface ``ProcessBlock`` shall not add any padding.

   (`RS_CRYPTO_02202`_)

   .. verify:: Asym padding
      :id: VC_SWS_CRYPT_02706

      Verify padding is applied during en/decrypt on data with size smaller than the block size of the algorithm selected to instantiate the DecryptorPrivateCtx/EncryptorPublicCtx.

If a padding shall be applied or how the padding layout looks like, this is encoded in the common name, as described in chapter `Cryptographic Primitives Naming Convention`_.

.. sw_req:: Errors of ProcessBlock
   :id: SWS_CRYPT_02726
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_DECRYPTPRIVATEIMPL
   
   The functions `SWS_CRYPT_20813.ara::crypto::cryp::DecryptorPrivateCtx::ProcessBlock`_, `SWS_CRYPT_20812.ara::crypto::cryp::DecryptorPrivateCtx::ProcessBlock`_ shall return

   - `ara::crypto::CryptoErrc.kUninitializedContext`_ error, if ``SetKey`` was not called before.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_ error, if ``suppressPadding`` is set to TRUE and the user provided insufficient data.

   (`RS_CRYPTO_02202`_)

   .. verify:: Asym error handling
      :id: VC_SWS_CRYPT_02726

      Verify error handling.


Key Encapsulation Mechanism (KEM)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Briefly, a key encapsulation mechanism (\ `KEM`_\ ) works just like a public-key encryption scheme, except that the encryption algorithm takes no input other than another key. Therefore, the `KEM`_ uses randomly generated key material, the key encryption key (\ `KEK`_\ ), to encapsulate an input, in this situation a key. The input is encapsulated with an encryption with a target public key, as given in `DOC_rfc3278`_, `DOC_rfc5753`_, and `DOC_Kaliski_3a_1996_3a_IPS_3a_647214_2e_720379`_. The `KEK`_ can be derived from the encapsulated key material or from randomly generated data by application of a `KDF`_.

.. sw_req:: Keying-Data
   :id: SWS_CRYPT_03000
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYENCAPSULATORIMPL
   
   The interface `SWS_CRYPT_21810.ara::crypto::cryp::KeyEncapsulatorPublicCtx::AddKeyingData`_ shall set the provided `ara::crypto::cryp::RestrictedUseObject`_ as payload to be encapsulated (keying-data). The interface shall return

   - `ara::crypto::CryptoErrc.kUsageViolation`_, if the allowed usage flag ``kAllowExport`` of the provided `ara::crypto::cryp::RestrictedUseObject`_ is not set.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the provided `ara::crypto::cryp::RestrictedUseObject`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_, if the size of the provided `ara::crypto::cryp::RestrictedUseObject`_ is not supported by the configured `ara::crypto::CryptoAlgId`_ of this context.
   Note: kInvalidInputSize cannot occur in the implementation with RSA-KEM.

   (`RS_CRYPTO_02209`_)

   .. verify:: KEM add keying data
      :id: VC_SWS_CRYPT_03000

      Deploy a RestrictedUseObject to be wrapped to an instance of KeyEncapsulatorPublicCtx and verify success. Verify error handling.

.. sw_req:: Encapsulation
   :id: SWS_CRYPT_03002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYENCAPSULATORIMPL
   
   The interface `SWS_CRYPT_21813.ara::crypto::cryp::KeyEncapsulatorPublicCtx::Encapsulate`_ shall execute key-encapsulation according to the configured `ara::crypto::CryptoAlgId`_ of this context. If the context allows specifying the used key-derivation function and/or the key-encapsulation-key (KEK) primitive, the interface shall override the initial context configuration with the provided `ara::crypto::cryp::KeyDerivationFunctionCtx`_ and `ara::crypto::CryptoAlgId`_. The interface shall return a byte-vector containing the encapsulated keying-data or

   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_21815.ara::crypto::cryp::KeyEncapsulatorPublicCtx::SetKey`_ and `SWS_CRYPT_21810.ara::crypto::cryp::KeyEncapsulatorPublicCtx::AddKeyingData`_ have not been called successfully before.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided `ara::crypto::cryp::KeyDerivationFunctionCtx`_ or `ara::crypto::CryptoAlgId`_ are incompatible with the configured `ara::crypto::CryptoAlgId`_ of this context.

   (`RS_CRYPTO_02209`_)

   .. verify:: KEM encapsulate
      :id: VC_SWS_CRYPT_03002

      Execute the encapsulation and verify the result. Verify error handling. (note: currently, only discrete RSA-KEM configurations are supported, hence we do not allow overriding the KEK algorithm or KDF)

.. sw_req:: Key Decapsulation
   :id: SWS_CRYPT_03003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDECAPSULATORIMPL
   
   The interface `SWS_CRYPT_21412.ara::crypto::cryp::KeyDecapsulatorPrivateCtx::DecapsulateKey`_ shall execute key-decapsulation on the provided `ara::crypto::ReadOnlyMemRegion`_ according to the configured `ara::crypto::CryptoAlgId`_ of this context. If the context allows specifying the used key-derivation function and/or the key-encapsulation-key (KEK) primitive, the interface shall override the initial context configuration with the provided `ara::crypto::cryp::KeyDerivationFunctionCtx`_ and `ara::crypto::CryptoAlgId`_ (kekAlgId). The interface shall return a non-exportable, non-storable instance of `ara::crypto::cryp::SymmetricKey`_ representing the decapsulated keying-data with usage restrictions set according to the provided `ara::crypto::AllowedUsageFlags`_ or `ara::crypto.kAllowKdfMaterialAnyUsage`_, if `ara::crypto::AllowedUsageFlags`_ are not provided. The returned object's `ara::crypto::CryptoAlgId`_ shall be set to the provided `ara::crypto::CryptoAlgId`_ (keyingDataAlgId). The interface shall return

   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_21815.ara::crypto::cryp::KeyEncapsulatorPublicCtx::SetKey`_ has not been called successfully before.
   - `ara::crypto::CryptoErrc.kInvalidArgument`_, if the provided `ara::crypto::cryp::KeyDerivationFunctionCtx`_ or `ara::crypto::CryptoAlgId`_ are incompatible with the configured `ara::crypto::CryptoAlgId`_ of this context.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_, if the size of the provided `ara::crypto::ReadOnlyMemRegion`_ is not supported by the configured `ara::crypto::CryptoAlgId`_ of this context.

   (`RS_CRYPTO_02209`_)

   .. verify:: KEM decapsulate
      :id: VC_SWS_CRYPT_03003

      Decapsulate a known encapsulated byte-array and verify the returned SymmetricKey machtes the expectation (hint: compute MAC on known data); additionally verify the SymmetricKey's allowed usage flags and algorithm match those provided in the decapsulate call; additionally verify the SymmetricKey cannot be exported or persistently stored. Verify error handling.

.. sw_req:: Seed Decapsulation
   :id: SWS_CRYPT_03004
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDECAPSULATORIMPL
   
   The interface `SWS_CRYPT_21411.ara::crypto::cryp::KeyDecapsulatorPrivateCtx::DecapsulateSeed`_ shall execute key-decapsulation on the provided `ara::crypto::ReadOnlyMemRegion`_ according to the configured `ara::crypto::CryptoAlgId`_ of this context. The interface shall return a non-exportable, non-storable instance of `ara::crypto::cryp::SecretSeed`_ representing the decapsulated keying-data with usage restrictions set according to the provided `ara::crypto::AllowedUsageFlags`_ or `ara::crypto.kAllowKdfMaterialAnyUsage`_, if `ara::crypto::AllowedUsageFlags`_ are not provided. The returned object's `ara::crypto::CryptoAlgId`_ shall be set to the `ara::crypto::CryptoAlgId`_ of this context. The interface shall return

   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_21815.ara::crypto::cryp::KeyEncapsulatorPublicCtx::SetKey`_ has not been called successfully before.
   - `ara::crypto::CryptoErrc.kInvalidInputSize`_, if the size of the provided `ara::crypto::ReadOnlyMemRegion`_ is not supported by the configured `ara::crypto::CryptoAlgId`_ of this context.

   (`RS_CRYPTO_02209`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_03004

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_03005
   :id: SWS_CRYPT_03005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYDECAPSULATORIMPL
   
   The interface `SWS_CRYPT_21413.ara::crypto::cryp::KeyDecapsulatorPrivateCtx::SetKey`_ shall ensure the provided `ara::crypto::cryp::PrivateKey`_ is used in the following key decapsulation. The interface shall return

   - `ara::crypto::CryptoErrc.kUsageViolation`_, if the allowed usage flag `ara::crypto.kAllowKeyImporting`_ of the provided ``ara::crypto::cryp::PrivateKey`` is not set.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the provided `ara::crypto::cryp::PrivateKey`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::PrivateKey`_ is not compatible with the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02209`_)

   .. verify:: KEM decapsulate set key
      :id: VC_SWS_CRYPT_03005

      Deploy a known SymmetricKey to an instance of KeyDecapsulatorPrivateCtx and execute the decapsulate operation; verify result matches expectation. Verify error handling.

.. sw_req:: SWS_CRYPT_03006
   :id: SWS_CRYPT_03006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYENCAPSULATORIMPL
   
   The interface `SWS_CRYPT_21815.ara::crypto::cryp::KeyEncapsulatorPublicCtx::SetKey`_ shall ensure the provided `ara::crypto::cryp::PublicKey`_ is used in the following key encapsulation. The interface shall return

   - `ara::crypto::CryptoErrc.kUsageViolation`_, if the allowed usage flag `ara::crypto.kAllowKeyExporting`_ of the provided `ara::crypto::cryp::PublicKey`_ is not set.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the provided `ara::crypto::cryp::PublicKey`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::PublicKey`_ is not compatible with the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02209`_)

   .. verify:: KEM encapsulate set key
      :id: VC_SWS_CRYPT_03006

      Deploy a known SymmetricKey to an instance of KeyEncapsulatorPublicCtx and execute the encapsulate operation; verify result matches expectation. Verify error handling.

.. sw_req:: SWS_CRYPT_03007
   :id: SWS_CRYPT_03007
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYENCAPSULATORIMPL
   
   The interfaces `SWS_CRYPT_21817.ara::crypto::cryp::KeyEncapsulatorPublicCtx::GetKekEntropy`_ and `SWS_CRYPT_21415.ara::crypto::cryp::KeyDecapsulatorPrivateCtx::GetKekEntropy`_ shall return the entropy of the key encapsulation key (KEK) in bits, if a KEK is available or the expected entropy can be computed before KEK generation. The interfaces shall return 0 otherwise.

   (`RS_CRYPTO_02209`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_03007

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_03008
   :id: SWS_CRYPT_03008
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYENCAPSULATORIMPL
   
   The interfaces `SWS_CRYPT_21818.ara::crypto::cryp::KeyEncapsulatorPublicCtx::GetEncapsulatedSize`_ and `SWS_CRYPT_21416.ara::crypto::cryp::KeyDecapsulatorPrivateCtx::GetEncapsulatedSize`_ shall return the size of the encapsulated keying-data in Bytes. The interfaces shall return 0, if the size is unknown at this time, because

   - the configured KEM algorithm does not specify a fixed size.
   - the keying-data has not been set yet (encapsulation).
   - the encapsulated data has not been provided yet (decapsulation).

   (`RS_CRYPTO_02209`_)

   .. verify:: KeyEncapsulatorPublicCtx GetEncapsulatedSize
      :id: VC_SWS_CRYPT_03008

      Call the method and verify that its output is as expected.

.. sw_req:: SWS_CRYPT_03009
   :id: SWS_CRYPT_03009
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYENCAPSULATORIMPL
   
   The interfaces `SWS_CRYPT_21802.ara::crypto::cryp::KeyEncapsulatorPublicCtx::GetExtensionService`_ and `SWS_CRYPT_21402.ara::crypto::cryp::KeyDecapsulatorPrivateCtx::GetExtensionService`_ shall return an instance of `ara::crypto::cryp::ExtensionService`_ that provides information on the configuration of this context at the time the interface was called.

   (`RS_CRYPTO_02209`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_03009

      <Verification criteria text>


Key Exchange Protocol, Key Exchange Mechanism, and Key Exchange Scheme
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Key material is an essential element of cryptographic algorithms. Therefore, key material must either be ephemeral (i.e. only temporary) or must be stored persistently in confidential form to ensure it is kept secret. This avoids exposure and missuse. However, there are situations when key material must be exchanged without actually transmitting the secret (key-material) itself. One example for this is secure communication using symmetric cryptography in the presence of untrusted communication networks and dynamic connections (i.e. communication partners are not known in advance). In such situations the Diffie-Hellman key exchange scheme `DOC_IEEE_1055638`_ is the common used key agreement mechanism.

.. sw_req:: Encryption algorithm
   :id: SWS_CRYPT_03311
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO, SC_CRYP_PRIVATEKEYIMPL, SC_CRYP_PUBLICKEYIMPL

   The `FC Crypto`_ shall provide an encryption algorithm, which matches the chosen public-private key pair and the key exchange schema.

   (`RS_CRYPTO_02101`_)

   .. verify:: duplicate requirement
      :id: VC_SWS_CRYPT_03311

      Any verification that successfully executes KEM also verifies this requirement: VC_SWS_CRYPT_03005, VC_SWS_CRYPT_03006

.. sw_req:: Ephemeral key usage
   :id: SWS_CRYPT_03300
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL, SC_CRYP_PRIVATEKEYIMPL
   
   The interface `SWS_CRYPT_20722.ara::crypto::cryp::CryptoProvider::GeneratePrivateKey`_ shall support the generation of `ara::crypto::cryp::PrivateKey`_ instances of primitive types matching the `ara::crypto::CryptoAlgId`_ provided as part of a successful call to `SWS_CRYPT_20758.ara::crypto::cryp::CryptoProvider::CreateKeyAgreementPrivateCtx`_.

   (`RS_CRYPTO_02101`_)

   .. verify:: Key generation for key agreement
      :id: VC_SWS_CRYPT_03300

      Select a supported algorithm ID for KeyAgreementPrivateCtx and generate a matching PrivateKey; verify successful generation.

Note: if a specific algorithm for key agreement is supported by the stack, then also the generation of matching key-material shall be supported to enable ephemeral usage of this scheme.

The `Key Storage Provider`_ generates and manages the key as described in chapter `Key Generation`_.

.. sw_req:: SetKey
   :id: SWS_CRYPT_03312
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYAGREEIMPL
   
   The interface `SWS_CRYPT_21313.ara::crypto::cryp::KeyAgreementPrivateCtx::SetKey`_ shall ensure the provided `ara::crypto::cryp::PrivateKey`_ is used in the following key agreement. The interface shall return

   - `ara::crypto::CryptoErrc.kUsageViolation`_, if the allowed usage flag `ara::crypto.kAllowKeyAgreement`_ of the provided `ara::crypto::cryp::PrivateKey`_ is not set.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the provided `ara::crypto::cryp::PrivateKey`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::PrivateKey`_ is not compatible with the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02102`_)

   .. verify:: Key agreement set key
      :id: VC_SWS_CRYPT_03312

      Deploy a known PrivateKey to an instance of KeyAgreementPrivateCtx and execute the key agreement; verify result matches expectation. Verify error handling.

.. sw_req:: SWS_CRYPT_03313
   :id: SWS_CRYPT_03313
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYAGREEIMPL
   
   The interface `SWS_CRYPT_21302.ara::crypto::cryp::KeyAgreementPrivateCtx::GetExtensionService`_ shall return an instance of `ara::crypto::cryp::ExtensionService`_ that provides information on the configuration of this context at the time the interface was called.

   (`RS_CRYPTO_02103`_)

   .. verify:: KeyAgreementPrivateCtx GetExtensionService
      :id: VC_SWS_CRYPT_03313

      Call the method and verify the received instance by calling its methods and checking their output against expected data.

Key agreement requires as input the public key of the communication partner (other side). To retrieve an instance of `ara::crypto::cryp::PublicKey`_ representing the public key received from the communication partner, the interface `SWS_CRYPT_20732.ara::crypto::cryp::CryptoProvider::ImportPublicObject`_ can be used. Similarly, the communication partner requires the public key of the local application. To send this public data the interface `SWS_CRYPT_10711.ara::crypto::Serializable::ExportPublicly`_ can be used to retrieve the raw data of the public key. Each `ara::crypto::cryp::PublicKey`_ instance provides this interface.

While the scheme specified here is termed ''key agreement'', what is actually agreed (or exchanged) is a common shared secret. How this secret data is obtained and used is up to the application. Therefore, the `ara::crypto::cryp::KeyAgreementPrivateCtx`_ provides two dedicated interfaces to generate a shared secret used for secret seeding or as key-material.

.. sw_req:: Seed agreement
   :id: SWS_CRYPT_03301
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYAGREEIMPL
   
   The interface `SWS_CRYPT_21311.ara::crypto::cryp::KeyAgreementPrivateCtx::AgreeSeed`_ shall execute the key agreement scheme specified at the creation of this context using the provided `ara::crypto::cryp::PublicKey`_. The interface shall return a non-exportable, non-storable instance of `ara::crypto::cryp::SecretSeed`_ representing the calculated shared secret and restrict the object allowed usage according to the provided allowed usage flags or to `ara::crypto.kAllowKdfMaterialAnyUsage`_, in case allowed usage flags are not provided. The returned object's `ara::crypto::CryptoAlgId`_ shall be set to the `ara::crypto::CryptoAlgId`_ of this context. The interface shall return

   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_21313.ara::crypto::cryp::KeyAgreementPrivateCtx::SetKey`_ was not successfully called before.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the provided `ara::crypto::cryp::PublicKey`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::PublicKey`_ is not compatible with the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02104`_)

   .. verify:: Agree seed
      :id: VC_SWS_CRYPT_03301

      Configure and execute seed agreement with known data; verify returned SecretSeed instance matches expectation; additionally verify the SecretSeed cannot be persistently stored or exported; additionally verify the SecretSeed's allowed usage flags are as configured. Verify error handling.

.. sw_req:: Key agreement
   :id: SWS_CRYPT_03302
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYAGREEIMPL
   
   The interface `SWS_CRYPT_21312.ara::crypto::cryp::KeyAgreementPrivateCtx::AgreeKey`_ shall execute the key agreement scheme specified at the creation of this context using the provided `ara::crypto::cryp::PublicKey`_ and return a non-exportable, non-storable instance of `ara::crypto::cryp::SymmetricKey`_. The returned `ara::crypto::cryp::SymmetricKey`_ shall be restricted according to the provided allowed usage flags as well as to the provided `ara::crypto::CryptoAlgId`_. The interface shall return

   - `ara::crypto::CryptoErrc.kUninitializedContext`_, if `SWS_CRYPT_21313.ara::crypto::cryp::KeyAgreementPrivateCtx::SetKey`_ was not successfully called before.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the provided `ara::crypto::cryp::PublicKey`_ belongs to a different `ara::crypto::cryp::CryptoProvider`_ instance.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_, if the `ara::crypto::CryptoAlgId`_ of the provided `ara::crypto::cryp::PublicKey`_ is not compatible with the `ara::crypto::CryptoAlgId`_ used to instantiate this context.

   (`RS_CRYPTO_02105`_)

   .. verify:: Agree key
      :id: VC_SWS_CRYPT_03302

      Configure and execute key agreement with known data; verify returned SymmetricKey instance matches expectation; additionally verify the SymmetricKey cannot be persistently stored or exported; additionally verify the SymmetricKey's allowed usage flags are as configured. Verify error handling.

.. sw_req:: Key agreement - optional KDF
   :id: SWS_CRYPT_03303
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYAGREEIMPL
   
   If no `ara::crypto::cryp::KeyDerivationFunctionCtx`_ is provided in the call to `SWS_CRYPT_21312.ara::crypto::cryp::KeyAgreementPrivateCtx::AgreeKey`_, the returned `ara::crypto::cryp::SymmetricKey`_ shall represent the calculated shared secret. Otherwise it shall represent the output of key-derivation using the shared secret as input.

   (`RS_CRYPTO_02105`_)

   .. verify:: KeyAgreementPrivateCtx::AgreeKey optional KDF
      :id: VC_SWS_CRYPT_03303

      Call the method with and without a KDF and verify that it behaves as expected in both cases.

.. sw_req:: Key agreement - optional call parameters
   :id: SWS_CRYPT_03304
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_KEYAGREEIMPL
   
   The interface `SWS_CRYPT_21312.ara::crypto::cryp::KeyAgreementPrivateCtx::AgreeKey`_ shall only process the optionally provided parameters `ara::crypto::ReadOnlyMemRegion`_ salt and `ara::crypto::ReadOnlyMemRegion`_ ctxLabel, if required by the configured `ara::crypto::CryptoAlgId`_ of this context. If such parameters are required, but not provided, an empty value shall be used.

   (`RS_CRYPTO_02105`_)

   .. verify:: Key agreement salt/ctxLabel
      :id: VC_SWS_CRYPT_03304

      Can be covered by slightly modifying VC_SWS_CRYPT_03302, if the selected key agreement algorithm does not support salt/ctxLabel. In this case run VC_SWS_CRYPT_03302 again, but also set random ReadOnlyMemRegions for the salt and ctxLabel; verify the result is the same as in VC_SWS_CRYPT_03302.


Identification of cryptographic primitives and using one
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Cryptographic primitives are the basic building blocks of cryptographic systems. These well-established and frequently used elements can be implemented in hardware or software. Every implementation can be independent from each other and provided by different vendors. Implementations are represented by `Crypto Provider`_. This kind of decoupling provides some negative impacts. Every vendor can choose the cryptographic primitives and their names independently. Then, during development phase of application or functional cluster, it is not clear how to access the needed algorithm. Therefore, a common name is specified, which allows to develop functionality independent from `FC Crypto`_. The common name of the algorithm is given in chapter `Cryptographic Primitives Naming Convention`_. With this common name, it is possible to bind the application or function cluster to the `FC Crypto`_ during integration phase. However, this approaches needs both, the interface to translate the common name to a vendor specific name and the support from the `FC Crypto`_.

.. sw_req:: SWS_CRYPT_03904
   :id: SWS_CRYPT_03904
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPRIMITIVEIDIMPL
   
   The `SWS_CRYPT_20411.ara::crypto::cryp::CryptoContext::GetCryptoPrimitiveId`_ shall return a `ara::crypto::cryp::CryptoPrimitiveId`_ of the current used cryptographic algorithm.

   (`RS_CRYPTO_02308`_)

   .. verify:: COUID usage
      :id: VC_SWS_CRYPT_03904

      Instantiate a random transformation context with known algorithm and query the CryptoPrimitiveId; verify it matches the selected algorithm used to instantiate the context.

.. sw_req:: SWS_CRYPT_03905
   :id: SWS_CRYPT_03905
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPRIMITIVEIDIMPL
   
   The `SWS_CRYPT_20651.ara::crypto::cryp::CryptoPrimitiveId::GetPrimitiveName`_ shall return the common name of the current used cryptographic algorithm.

   (`RS_CRYPTO_02308`_)

   .. verify:: CryptoPrimitiveId GetPrimitiveName
      :id: VC_SWS_CRYPT_03905

      Call the method and verify that its output is as expected.

.. sw_req:: SWS_CRYPT_03906
   :id: SWS_CRYPT_03906
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPRIMITIVEIDIMPL
   
   The `SWS_CRYPT_20652.ara::crypto::cryp::CryptoPrimitiveId::GetPrimitiveId`_ shall return the `ara::crypto::cryp::CryptoPrimitiveId`_ of the current used cryptographic algorithm.

   (`RS_CRYPTO_02308`_)

   .. verify:: COUID detail
      :id: VC_SWS_CRYPT_03906

      Instantiate a random transformation context with known algorithm and query the CryptoPrimitiveId; verify its' ara::crypto::CryptoAlgId matches the selected algorithm used to instantiate the context.

This allows a decoupling of the vendor specific implementation and the using application. With this freedom a late binding during integration phase is realized.


Support on internal elements (Loading, Update, Import, and Export)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Loading cryptographic material
   :id: SWS_CRYPT_04200
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The load interfaces `SWS_CRYPT_20733.ara::crypto::cryp::CryptoProvider::LoadObject`_, `SWS_CRYPT_20762.ara::crypto::cryp::CryptoProvider::LoadSymmetricKey`_, `SWS_CRYPT_20763.ara::crypto::cryp::CryptoProvider::LoadPublicKey`_, `SWS_CRYPT_20764.ara::crypto::cryp::CryptoProvider::LoadPrivateKey`_, `SWS_CRYPT_20765.ara::crypto::cryp::CryptoProvider::LoadSecretSeed`_ shall load the content from the location pointed to by the provided IOInterface and return an instance of type CryptoObject, SymmetricKey, PublicKey, PrivateKey and SecretSeed respectively. The load interface shall return

   - `ara::crypto::CryptoErrc.kEmptyContainer`_, if the underlying resource this IOInterface points to is empty.
   - `ara::crypto::CryptoErrc.kResourceFault`_ , if the underlying resource this IOInterface points to is faulty.
   - `ara::crypto::CryptoErrc.kModifiedResource`_ , if the underlying resource has been modified after the IOInterface has been opened, i.e., the IOInterface has been invalidated.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ , if the underlying resource belongs to another incompatible CryptoProvider or if the type of the crypto object to be returned by the respective interface does not match the type contained in the underlying resource.

   Notes:

   - kResourceFault: not applicable for current implementation
   - kIncompatibleObject: "incompatible CryptoProvider" case cannot be tested since the current implementation contains only one CryptoProvider
   - ara::crypto::cryp::CryptoProvider::LoadSecretSeed cannot be tested due to missing implementation

   (`RS_CRYPTO_02105`_, `RS_CRYPTO_02112`_, `RS_CRYPTO_02113`_)

   .. verify:: Load crypto objects
      :id: VC_SWS_CRYPT_04200

      Instantiate each crypto object type (SymmetricKey, PrivateKey, SecretSeed, PublicKey) at least once using the matching dedicated interface for loading or LoadObject from the storage location pointed to by an instance of IOInterface; very successful execution. Verify error handling.

.. sw_req:: SWS_CRYPT_40947
   :id: SWS_CRYPT_40947
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10819.ara::crypto::IOInterface::GetAllowedUsage`_ shall return the allowed usage flags of the underlying CryptoObject this IOInterface points to. If the content that the IOInterface points to is empty, `ara::crypto.kAllowPrototypedOnly`_ shall be returned.

   (`RS_CRYPTO_02004`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40947

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40948
   :id: SWS_CRYPT_40948
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10813.ara::crypto::IOInterface::GetCapacity`_ shall return capacity of the underlying resource in bytes.

   (`RS_CRYPTO_02004`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40948

      <Verification criteria text>

Note: IOInterfaces always point to an underlying resource to store CryptoObjects such as the RAM buffer of a VolatileTrustedContainer or the persistent memory of a KeySlot. In both cases the underlying resource has a maximum capacity to store a CryptoObject and the content may be empty.

.. sw_req:: SWS_CRYPT_40949
   :id: SWS_CRYPT_40949
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10812.ara::crypto::IOInterface::GetCryptoObjectType`_ shall return the CryptoObjectType of the underlying CryptoObject this IOInterface points to. In case the underlying resource this IOInterface points to is empty, `ara::crypto::CryptoObjectType.kUndefined`_ shall be returned.

   (`RS_CRYPTO_02004`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40949

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40950
   :id: SWS_CRYPT_40950
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10817.ara::crypto::IOInterface::GetPayloadSize`_ shall return size of the underlying CryptoObject's key-material this IOInterface points to in bytes. The interface shall return 0, if the container is empty.

   (`RS_CRYPTO_02004`_)

   .. verify:: IOInterface payload size
      :id: VC_SWS_CRYPT_40950

      Retrieve an IOInterface of a KeySlot with known content and query its size; verify result matches the expectation.

.. sw_req:: SWS_CRYPT_40951
   :id: SWS_CRYPT_40951
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10822.ara::crypto::IOInterface::GetPrimitiveId`_ shall return the vendor specific CryptoAlgId of the underlying CryptoObject this IOInterface points to. If the underlying resource this IOInterface points to is empty, `ara::crypto.kAlgIdUndefined`_ shall be returned.

   (`RS_CRYPTO_02004`_)

   .. verify:: IOInterface GetPrimitiveId
      :id: VC_SWS_CRYPT_40951

      Call the method and verify that its output is as expected.

.. sw_req:: SWS_CRYPT_40952
   :id: SWS_CRYPT_40952
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10818.ara::crypto::IOInterface::GetTypeRestriction`_ shall return the CryptoObjectType that is allwed to be stored in the underlying resource this IOInterface points to. The interface shall return `ara::crypto::CryptoObjectType.kUndefined`_

   - if this IOInterface points to a VolatileTrustedContainer.
   - if this IOInterface points to a KeySlot and the KeySlot's `ara::crypto::keys::KeySlotPrototypeProps.mAllowContentTypeChange`_ flag is set to TRUE.

   (`RS_CRYPTO_02004`_)

   .. verify:: IOInterface GetTypeRestriction
      :id: VC_SWS_CRYPT_40952

      Call the method and verify that its output is as expected.

.. sw_req:: SWS_CRYPT_40953
   :id: SWS_CRYPT_40953
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10816.ara::crypto::IOInterface::IsObjectExportable`_ shall only return TRUE, if ``kAllowExport`` is set in the allowed usage flags of the CryptoObject stored in the underlying resource this IOInterface points to.

   (`RS_CRYPTO_02004`_)

   .. verify:: IOInterface IsObjectExportable
      :id: VC_SWS_CRYPT_40953

      Call the method and verify that its output is as expected.

.. sw_req:: SWS_CRYPT_40954
   :id: SWS_CRYPT_40954
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10815.ara::crypto::IOInterface::IsObjectSession`_ shall return TRUE, if the CryptoObject stored in the underlying resource this IOInterface points to is volatile and cannot be persisted (session flag set). The interface shall return FALSE, if the underlying resource this IOInterface points to

   - is a KeySlot.
   - is is empty.
   - is volatile but can be persisted.

   (`RS_CRYPTO_02004`_)

   .. verify:: IOInterface IsObjectSession
      :id: VC_SWS_CRYPT_40954

      Call the method and verify that its output is as expected.

.. sw_req:: SWS_CRYPT_40955
   :id: SWS_CRYPT_40955
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10823.ara::crypto::IOInterface::IsValid`_ shall only return TRUE, if the underlying resource this IOInterface points to is a VolatileTrustedContainer or a KeySlot that has not been modified since this IOInterface has been obtained by calling `SWS_CRYPT_30409.ara::crypto::keys::KeySlot::Open`_ on the loaded KeySlot instance.

   (`RS_CRYPTO_02004`_)

   .. verify:: IOInterface IsValid
      :id: VC_SWS_CRYPT_40955

      Call the method and verify that its output is as expected.

.. sw_req:: SWS_CRYPT_40956
   :id: SWS_CRYPT_40956
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10814.ara::crypto::IOInterface::IsVolatile`_ shall only return TRUE, if this IOInterface points to a VolatileTrustedContainer.

   (`RS_CRYPTO_02004`_)

   .. verify:: IOInterface IsVolatile
      :id: VC_SWS_CRYPT_40956

      Call the method and verify that its output is as expected.

.. sw_req:: SWS_CRYPT_40957
   :id: SWS_CRYPT_40957
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO
   
   The interface `SWS_CRYPT_10821.ara::crypto::IOInterface::IsWritable`_ shall only return TRUE, if this IOInterface points to a VolatileTrustedContainer or this IOInterface has been obtained by calling `SWS_CRYPT_30409.ara::crypto::keys::KeySlot::Open`_ with the writable flag set to TRUE.

   (`RS_CRYPTO_02004`_)

   .. verify:: IOInterface IsWritable
      :id: VC_SWS_CRYPT_40957

      Call the method and verify that its output is as expected.

The serialization format for exporting/importing is not yet standardized in AUTOSAR.

Therefore it is the responsibility of the platform vendor to adequately de-/serialize CryptoObjects including all relevant meta-data such that CryptoObjects can be transferred between adaptive machines (of the same vendor) without loss of information and functionality.

.. sw_req:: Exporting secure objects
   :id: SWS_CRYPT_04202
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The function `SWS_CRYPT_20728.ara::crypto::cryp::CryptoProvider::ExportSecuredObject`_ shall serialize the provided CryptoObject and apply the transformation specified by the provided SymmetricKeyWrapperCtx. The function shall return the serialized data as a vector of bytes or

   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ if the object cannot be exported due to `SWS_CRYPT_20513.ara::crypto::cryp::CryptoObject::IsExportable`_ returning FALSE.
   - `ara::crypto::CryptoErrc.kIncompleteArgState`_ if the provided SymmetricKeyWrapperCtx is not fully initialized.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ if the flag kAllowKeyExporting of the SymmetricKey set in the provided SymmetricKeyWrapperCtx is not set to TRUE
   Note: kIncompatibleObject can not be tested since kAllowKeyExporting most be set to TRUE so that SymmetricKeyWrapperCtx to be initialized.

   (`RS_CRYPTO_02004`_)

   .. verify:: Export secured direct
      :id: VC_SWS_CRYPT_04202

      Load a known CryptoObject and export it; verify returned byte array matches expectation. Verify error handling.

.. sw_req:: SWS_CRYPT_04213
   :id: SWS_CRYPT_04213
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The function `SWS_CRYPT_20729.ara::crypto::cryp::CryptoProvider::ExportSecuredObject`_ shall serialize the CryptoObject contained in the storage location pointed to by the provided IOInterface after applying the transformation specified by the provided SymmetricKeyWrapperCtx. The function shall return the serialized data as a vector of bytes or

   - `ara::crypto::CryptoErrc.kEmptyContainer`_ if the underlying resource this IOInterface points to is empty
   - `ara::crypto::CryptoErrc.kIncompleteArgState`_ if the provided SymmetricKeyWrapperCtx is not fully initialized
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ if the flag kAllowKeyExporting of the SymmetricKey set in the provided SymmetricKeyWrapperCtx is not set
   Note: kIncompatibleObject can not be tested since kAllowKeyExporting most be set to TRUE so that SymmetricKeyWrapperCtx to be initialized.
   - `ara::crypto::CryptoErrc.kModifiedResource`_ if this IOInterface points to an instance of a KeySlot that has been modified after the IOInterface has been opened.

   (`RS_CRYPTO_02006`_)

   .. verify:: Export secured by IOInterface
      :id: VC_SWS_CRYPT_04213

      Load a KeySlot with known content, retrieve an IOInterface to it, and export it; verify returned byte array matches expectation. Verify error handling.

.. sw_req:: Exporting public objects
   :id: SWS_CRYPT_04203
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The function `SWS_CRYPT_20731.ara::crypto::cryp::CryptoProvider::ExportPublicObject`_ shall serialize the CryptoObject contained in the storage location pointed to by the provided IOInterface. The function shall return the serialized data as a vector of bytes or

   - `ara::crypto::CryptoErrc.kEmptyContainer`_ if the underlying resource this IOInterface points to is empty.
   - `ara::crypto::CryptoErrc.kUnexpectedValue`_ if the underlying resource this IOInterface points contains a RestrictedUseObject.
   - `ara::crypto::CryptoErrc.kModifiedResource`_ if this IOInterface points to an instance of a KeySlot that has been modified after the IOInterface has been opened.

   (`RS_CRYPTO_02004`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_04203

      <Verification criteria text>

Both ExportSecuredObject interfaces can export internal objects in a secure manner. This allows exchanging cryptographic objects between platforms or different applications without exposing them to third parties.

.. sw_req:: SWS_CRYPT_40958
   :id: SWS_CRYPT_40958
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOOBJECTUID, PUB_CRYPTOOBJECTUID
   
   The function `SWS_CRYPT_20513.ara::crypto::cryp::CryptoObject::IsExportable`_ shall only return TRUE, if ``kAllowExport`` is set in the allowed usage flags of this CryptoObject.

   (`RS_CRYPTO_02006`_)

   .. verify:: Exportable attribute
      :id: VC_SWS_CRYPT_40958

      Generate a CryptoObject with allowed usage flag kAllowExport set to FALSE and attempt to export; verify export is denied. Repeat the procedure but with kAllowExport set to TRUE; verify export is successful.

.. sw_req:: Importing secure objects
   :id: SWS_CRYPT_04204
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The function `SWS_CRYPT_20730.ara::crypto::cryp::CryptoProvider::ImportSecuredObject`_ shall unwrap securely serialized data provided by the application according to the specified SymmetricKeyWrapperCtx. The unwrapped CryptoObject shall be deserialized and saved to the persistent or volatile storage represented by the provided IOInterface. The function shall return

   - `ara::crypto::CryptoErrc.kUnexpectedValue`_ if the payload (serialized CryptoObject) contains invalid data.
   - `ara::crypto::CryptoErrc.kBadObjectType`_ if the contained CryptoObject does not match the provided CryptoObjectType.
   - `ara::crypto::CryptoErrc.kIncompleteArgState`_ if the provided SymmetricKeyWrapperCtx is not fully initialized.
   - `ara::crypto::CryptoErrc.kIncompatibleObject`_ if the flag kAllowKeyExporting of the SymmetricKey set in the provided SymmetricKeyWrapperCtx is not set to TRUE.
   - `ara::crypto::CryptoErrc.kInsufficientCapacity`_ if the capacity of the underlying resource pointed to by the provided IOInterface is insufficient to hold the deserialized CryptoObject.
   - `ara::crypto::CryptoErrc.kUnreservedResource`_ if the IOInterface is not opened writable.

   (`RS_CRYPTO_02004`_)

   .. verify:: Import secured
      :id: VC_SWS_CRYPT_04204

      Import a known securely serialized crypto object into the storage location pointed to by an instance of IOInterface; verify import success by loading (instantiating) the contained crypto object and executing MAC verify on known data. Verify error handling.

.. sw_req:: Importing public objects
   :id: SWS_CRYPT_04205
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The function `SWS_CRYPT_20732.ara::crypto::cryp::CryptoProvider::ImportPublicObject`_ shall deserialize the provided serialized data and save the contained CryptoObject to the persistent or volatile storage represented by the provided IOInterface. The function shall return

   - `ara::crypto::CryptoErrc.kUnexpectedValue`_ if the payload (serialized CryptoObject and associated meta-data) contains invalid data.
   - `ara::crypto::CryptoErrc.kBadObjectType`_ if the contained CryptoObject does not match the provided exptected CryptoObjectType.
   - `ara::crypto::CryptoErrc.kInsufficientCapacity`_ if the capacity of the underlying resource pointed to by the provided IOInterface is insufficient to hold the deserialized CryptoObject.
   - `ara::crypto::CryptoErrc.kUnreservedResource`_ if the IOInterface is not opened writable.

   (`RS_CRYPTO_02004`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_04205

      <Verification criteria text>

Vulnerability notice: using the interface ImportPublicObject() to import secret key-material without confidentiality protection is strongly discouraged.

This is an obvious attack path and may compromise security of the whole platform. It is assumed that all parties involved in such a setup are aware of the risk and implement sufficient countermeasures.

.. sw_req:: SWS_CRYPT_04207
   :id: SWS_CRYPT_04207
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The function `SWS_CRYPT_20725.ara::crypto::cryp::CryptoProvider::GetPayloadStorageSize`_ shall return the minimum required capacity of a KeySlot for storing a CryptoObject defined by the provided CryptoAlgId and CryptoObjectType. The function shall return

   - `ara::crypto::CryptoErrc.kUnknownIdentifier`_ if the provided CryptoAlgId is unsupported or the provided CryptoAlgId equals `ara::crypto::CryptoObjectType.kUndefined`_.
   - `ara::crypto::CryptoErrc.kIncompatibleArguments`_ if the provided pair of CryptoAlgId and CryptoObjectType represents an unsupported combination.

   (`RS_CRYPTO_02004`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_04207

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_04208
   :id: SWS_CRYPT_04208
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The function `SWS_CRYPT_20726.ara::crypto::cryp::CryptoProvider::AllocVolatileContainer`_ shall allocate a volatile buffer with sufficient size to hold cryptographic data of the provided capacity and the meta-data associated with each CryptoObject. The function shall return an instance of VolatileTrustedContainer representing the allocated buffer or `ara::crypto::CryptoErrc.kInsufficientResource`_, if not enough volatile memory is available for allocation.

   (`RS_CRYPTO_02004`_)

   .. verify:: Allocate volatile container with capacity
      :id: VC_SWS_CRYPT_04208

      Allocate a volatile container for an AES-128 SymmetricKey and verify an instance of SymmetricKey can be saved to the allocated container. Verify error handling by requesting a capacity equal to the maximum size of std::size_t.

This type of containers could be used for execution of import operations described above.

.. sw_req:: SWS_CRYPT_40959
   :id: SWS_CRYPT_40959
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The function `SWS_CRYPT_20727.ara::crypto::cryp::CryptoProvider::AllocVolatileContainer`_ shall allocate a volatile buffer with sufficient size to hold cryptographic data and the meta-data associated with each CryptoObject. The necessary size of cryptographic data shall be computed from the provided pair of CryptoAlgId and CryptoObjectType. The function shall return an instance of VolatileTrustedContainer representing the allocated buffer or

   - `ara::crypto::CryptoErrc.kInsufficientResource`_, if not enough volatile memory is available for allocation
   - `ara::crypto::CryptoErrc.kInvalidArgument`_ if the provided pair of CryptoAlgId and CryptoObjectType represents an unsupported combination.

   (`RS_CRYPTO_02004`_)

   .. verify:: Allocate volatile container with algId
      :id: VC_SWS_CRYPT_40959

      Allocate a volatile container for algId "AES-128" and type "SymmetricKey", and verify an instance of SymmetricKey can be saved to the allocated container. Verify error handling.

.. sw_req:: SWS_CRYPT_04209
   :id: SWS_CRYPT_04209
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_CRYPTOPROVIDERIMPL
   
   The `CryptoAPI`_ shall document all importing or exporting by a logging mechanism. This information can be queried.

   (`RS_CRYPTO_02004`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_04209

      <Verification criteria text>


.. _subsec_3a_KeyStorageProvider:

Key Storage Provider
--------------------

The Key Storage Provider (\ `KSP`_, namespace ara::crypto::keys) is responsible for secure (confidential and or authentic) storage of different type key material (public, private, secret keys, or seeds) and other security critical cryptographic objects (digital signatures, hash, `MAC`_ HMAC tags). These cryptographic objects are represented as a `KeySlot`_\ s.

`KeySlot`_\ s used by application are defined by the integrator in the manifest via :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`.

:ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` and :ref:`CryptoKeySlotToPortPrototypeMapping<ARMetaClass_CryptoKeySlotToPortPrototypeMapping>`

.. sw_req:: SWS_CRYPT_10000
   :id: SWS_CRYPT_10000
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False

   The `FC Crypto`_ shall provide access to the :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`\ s for every :ref:`AdaptiveApplicationSwComponentType<ARMetaClass_AdaptiveApplicationSwComponentType>`. Every :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` is represented by :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` in application design.

   (`RS_CRYPTO_02004`_, `RS_CRYPTO_02305`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_10000

      <Verification criteria text>

Assignment of :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`\ s to a :ref:`CryptoProvider<ARMetaClass_CryptoProvider>` is described in the manifest. So with the usage of a :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` that is typed by a :ref:`CryptoKeySlotInterface<ARMetaClass_CryptoKeySlotInterface>` the assignment to :ref:`CryptoProvider<ARMetaClass_CryptoProvider>` is established.

.. sw_req:: SWS_CRYPT_10003
   :id: SWS_CRYPT_10003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_KEYS_KEYSLOTIMPL

   The `CryptoAPI`_ shall provide a function to obtain `CryptoProvider`_. With a call of ``MyProvider`` the `FC Crypto`_ provides the correspinding `CryptoProvider`_ of a `KeySlot`_.

   (`RS_CRYPTO_02009`_)

   .. verify:: Verify KeySlotImpl::MyProvider
      :id: VC_SWS_CRYPT_10003

      Verify whether a call to MyProvider API shall return the provider associate with the loaded key slot

The manifest contains separate deployment data for each :ref:`Process<ARMetaClass_Process>`. The class :ref:`CryptoKeySlotToPortPrototypeMapping<ARMetaClass_CryptoKeySlotToPortPrototypeMapping>` defines the mapping between a :ref:`Process<ARMetaClass_Process>`, a :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`, and an :ref:`RPortPrototype<ARMetaClass_RPortPrototype>`. Furthermore, the class :ref:`CryptoProviderToPortPrototypeMapping<ARMetaClass_CryptoProviderToPortPrototypeMapping>` defines the mapping between a :ref:`Process<ARMetaClass_Process>`, a :ref:`CryptoProvider<ARMetaClass_CryptoProvider>`, and an :ref:`RPortPrototype<ARMetaClass_RPortPrototype>`. Figure `Key deployment`_ shows the relevant model elements. Additional model elements and links are only shown for context.

.. _`Key deployment`:

.. figure:: img/AR_MetaModel_DOC_CryptoKeyDeployment.png

   Key deployment

.. sw_req:: SWS_CRYPT_10005
   :id: SWS_CRYPT_10005
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False

   The `KeySlot`_ shall be identified during runtime. The `CryptoAPI`_ provides an interface with a call to `SWS_CRYPT_30115.ara::crypto::keys::KeyStorageProvider::LoadKeySlot`_ to support this. The interface needs an ``InstanceSpecifier`` as an input parameter. Here, ``InstanceSpecifier`` represents a path to :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` mapped to needed :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`.

   (`RS_CRYPTO_02405`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_10005

      <Verification criteria text>

`CryptoAPI`_ consumers work with logically single `KSP`_ that is used for access to all cryptographic objects independently from their physical hosting on the `ECU`_. However, from the stack supplier point of view, each `HSM`_ may support own back-end `KSP`_ responsible for access control to internally stored cryptographic objects. All back-end `KSP`_ are hidden from the consumers (under public `CryptoAPI`_\ ).

.. sw_req:: SWS_CRYPT_10004
   :id: SWS_CRYPT_10004
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False

   The `FC Crypto`_ shall ensure confidentiality and authenticity of processed and stored objects with a correct `KSP`_ implementation (similar to Classic Platform). Thus, its implementation shall be isolated from the consumers' code space.

   (`RS_CRYPTO_02008`_, `RS_CRYPTO_02009`_, `RS_CRYPTO_02106`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_10004

      <Verification criteria text>

The ''Key Management'' functionality is split into four parts:

#. Key Storage Provider API (namespace crypto::keys).
#. Certificate Management Provider API completely (namespace crypto::x509).
#. Key Material Generation, Secured Export, Public/Secured Import and auxiliary API (via methods of crypto::cryp::Crypto Provider interface). These methods represent all actions that need implementation of cryptographic transformations of keys. The usage of `HSM`_ is implemented in hardware and thus may not support all APIs as software solutions would.
#. Generic serialization of public cryptographic objects (via crypto::Serializable interface). Taking into account the deep dependence of 3rd category of the ''Key Management'' sub-API from other cryptographic functionality, possibility to reuse some functional blocks (including mechanisms of access control to key material in `HSM`_ realms), there is no practical sense to separate this sub-API from `Crypto Provider`_ `API`_.

Key Storage & Certificate Management are realized by separated interfaces, because they can be implemented completely independent. This allows to combine both provided by different vendors.


Serializable interface
^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_CRYPT_10200
   :id: SWS_CRYPT_10200
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False

   The `CryptoAPI`_ shall provide an interfaces `SWS_CRYPT_10711.ara::crypto::Serializable::ExportPublicly`_, `SWS_CRYPT_10712.ara::crypto::Serializable::ExportPublicly`_ for exporting of any public (by nature) objects, where additional integrity or confidentiality protection are not needed.

   (`RS_CRYPTO_02112`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_10200

      <Verification criteria text>

Interfaces of all public (non-confidential) cryptographic objects and certificates that principally support serialization in plain (non-encrypted and non-authenticated) form are derived from the `ara::crypto::Serializable`_ interface. Actually, this interface provides only one serialization method :ref:`SWS_CRYPT_10712.ara::crypto::Serializable::ExportPublicly.formatId<ARCppParam_SWS_CRYPT_10712.ara::crypto::Serializable::ExportPublicly.formatId>`.


Key Generation
^^^^^^^^^^^^^^

Key Generation is the process of generating cryptographic keys. There are two types of Key Generation based on the used cryptographic algorithms:

#. Symmetric Algorithms: A symmetric system consists of a key, which is shared between the different parties.

   .. sw_req:: Symmetric cryptography
      :id: SWS_CRYPT_10300
      :status: verified
      :safety_level: QM
      :securityrelevant: False
      :satisfied_by: SC_CRYPTO_CRYP
      
      The `FC Crypto`_ shall support symmetric cryptography.

      (`RS_CRYPTO_02101`_)

      .. verify:: Crypto shall support symmetric cryptography
         :id: VC_SWS_CRYPT_10300

         Use symmetric cryptography primitives and verify that they work as expected.


   .

   .. sw_req:: SWS_CRYPT_10301
      :id: SWS_CRYPT_10301
      :status: verified
      :safety_level: QM
      :securityrelevant: False
      :satisfied_by: SC_CRYPTO_CRYP
      
      The `FC Crypto`_ shall allocate a new symmetric key object by a call of function `SWS_CRYPT_20721.ara::crypto::cryp::CryptoProvider::GenerateSymmetricKey`_ and fill it by a new randomly generated value. The function shall return

      - `ara::crypto::CryptoErrc.kUnknownIdentifier`_ error, if the `ara::crypto::CryptoAlgId`_ has an unsupported value.
      - `ara::crypto::CryptoErrc.kIncompatibleArguments`_ error, if :ref:`SWS_CRYPT_20721.ara::crypto::cryp::CryptoProvider::GenerateSymmetricKey.allowedUsage<ARCppParam_SWS_CRYPT_20721.ara::crypto::cryp::CryptoProvider::GenerateSymmetricKey.allowedUsage>` is incompatible with target algorithm specified by `ara::crypto::CryptoAlgId`_.

      (`RS_CRYPTO_02101`_)

      .. verify:: CryptoProvider GenerateSymmetricKey
         :id: VC_SWS_CRYPT_10301

         Call the method and verify that the generated key works as expected(e.g. can be used to encrypt). Verify error handling.


   .
#. Asymmetric Algorithms: Asymmetric systems consist of public and private key, which are generated. The public key is used for encryption, key encapsulation, or signature verification. The private key is used for decryption, key encapsulation, key exchange, or digital signature calculation.

   .. sw_req:: Asymmetric cryptography
      :id: SWS_CRYPT_10303
      :status: verified
      :safety_level: QM
      :securityrelevant: False
      :satisfied_by: SC_CRYPTO_CRYP
      
      The `FC Crypto`_ shall support asymmetric cryptography.

      (`RS_CRYPTO_02101`_)

      .. verify:: Crypto shall support asymmetric cryptography
         :id: VC_SWS_CRYPT_10303

         Use asymmetric cryptography primitives and verify that they work as expected.


   .

   .. sw_req:: SWS_CRYPT_10304
      :id: SWS_CRYPT_10304
      :status: rejected
      :reject_reason: not a requirement / too unclear
      :safety_level: QM
      :securityrelevant: False

      The `FC Crypto`_ shall support the asymmetric key generation. The `CrypotAPI`_ provide such functionality. The private key is generated by calling `SWS_CRYPT_20722.ara::crypto::cryp::CryptoProvider::GeneratePrivateKey`_.

      (`RS_CRYPTO_02101`_)

      .. verify:: <VC Head>
         :id: VC_SWS_CRYPT_10304

         <Verification criteria text>


   .. sw_req:: SWS_CRYPT_10305
      :id: SWS_CRYPT_10305
      :status: rejected
      :reject_reason: not a requirement / too unclear
      :safety_level: QM
      :securityrelevant: False

      The corresponding public key can be obtained from a private key object by ``GetPublicKey``. This function is part of the `CrypotAPI`_.

      (`RS_CRYPTO_02002`_)

      .. verify:: <VC Head>
         :id: VC_SWS_CRYPT_10305

         <Verification criteria text>


   .. sw_req:: SWS_CRYPT_10306
      :id: SWS_CRYPT_10306
      :status: rejected
      :reject_reason: not a requirement / too unclear
      :safety_level: QM
      :securityrelevant: False

      As private and public key are tightly coupled which each other, they should have the same `COUID`_. A common `COUID`_ shall be shared for both private and public keys.

      (`RS_CRYPTO_02005`_)

      .. verify:: <VC Head>
         :id: VC_SWS_CRYPT_10306

         <Verification criteria text>



Exporting and Importing of Key Material
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Exporting of key material is sometimes necessary. This is useful during the setup of communication channels, for example. Importing key material is also important for a later use. Export and Import facilities of `CryptoProvider`_ are described in `Support on internal elements (Loading, Update, Import, and Export)`_.

Another use case to export and import key material is the confidential delivery of symmetric keys, e.g., transport keys. This technique is called data encapsulation mechanism and provides a ''crypto envelope'' or ''digital envelope'' that protects the secrecy and integrity of data using symmetric-key cryptographic techniques concept. The `FC Crypto`_ provides two contexts, ``KeyAgreementPrivateCtx`` and ``KeyEncapsulatorPublicCtx``, which implements the data encapsulation mechanism. Additionally, it is possible to assure non-repudiation by adding a digital signature. This is provided via the ``HashFunctionCtx`` and ``SignerPrivateCtx``. All contexts contains two building blocks:

- The encryption algorithm
- The decryption algorithm

.. sw_req:: SWS_CRYPT_10403
   :id: SWS_CRYPT_10403
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False

   The `FC Crypto`_ shall provide private key agreement functionality by a specific context. This context is the `ara::crypto::cryp::KeyAgreementPrivateCtx`_. The `CryptoAPI`_ generates this context via an interface. This interface needs an identifier of the target key-agreement cryptographic algorithm to setup the correct context.

   (`RS_CRYPTO_02105`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_10403

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_10401
   :id: SWS_CRYPT_10401
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False

   Key agreement private context shall provide functionality to produce a common secret seed `ara::crypto::cryp::SecretSeed`_.

   (`RS_CRYPTO_02007`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_10401

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_10402
   :id: SWS_CRYPT_10402
   :status: rejected
   :reject_reason: not a requirement / too unclear
   :safety_level: QM
   :securityrelevant: False

   Key agreement private context shall provide functionality to produce a common symmetric key.

   (`RS_CRYPTO_02103`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_10402

      <Verification criteria text>


Certificate handling (X.509 Provider)
-------------------------------------

`X.509`_ Certificate Management Provider (\ `X.509 Provider`_\ ) is responsible for `X.509`_ certificates parsing, verification, authentic storage and local searching by different attributes. In addition, `X.509 Provider`_ is responsible for storage, management, and processing of Certificate Revocation Lists (\ `CRL`_\ s) and Delta `CRL`_\ s. The `X.509 Provider`_ supports the preparation of requests, responses, and parsing according to the Online Certificate Status Protocol (\ `OCSP`_\ ) as defined in `DOC_rfc2360`_ and `DOC_rfc6960`_.

.. sw_req:: SWS_CRYPT_20000
   :id: SWS_CRYPT_20000
   :status: rejected
   :reject_reason: not a requirement, cannot be tested
   :safety_level: QM

   `FC Crypto`_ supports only a single instance of the `ara::crypto::x509::X509Provider`_. As the `X.509 Provider`_ is completely independent from `ara::crypto::cryp::CryptoProvider`_ and `ara::crypto::keys::KeyStorageProvider`_ implementation details, it is possible that different vendors provide `X.509 Provider`_ and `CryptoProvider`_ / `KeyStorageProvider`_. Therefore, the standardized `CryptoAPI`_ guarantees interoperability between these independent building blocks. Applications or functional clusters can access certificates by :ref:`CryptoCertificateInterface<ARMetaClass_CryptoCertificateInterface>`, which is provided by `X.509 Provider`_.

   (`RS_CRYPTO_02307`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20000

      <Verification criteria text>

Any `FC Crypto`_ implementation shall include a single `X.509 Provider`_. Responsibility of this provider is the support of Public Key Infrastructure (\ `PKI`_\ ) as defined in `DOC_standardX509`_. A `PKI`_ contains a root certificate and one or many certificates. Main feature are:

#. Storages of certificates, certification signing requests (\ `CSR`_\ s), and certificate revocation lists (\ `CRL`_\ s).
#. Complete parsing of `X.509`_ certificates and certificate signing requests (\ `CSR`_\ ).
#. Encoding of all public components of certificate signing requests (e.g. Distinguished Names and `X.509`_ Extensions).
#. Verification of certificates and certification chains (according to current set of trusted certificates).
#. Trust management of the stored certificates.
#. Search of certificates in local storage based on different parameters.
#. Automatic building of the trust chains according to saved certificates, `CRL`_\ s, and trust configuration.

.. sw_req:: SWS_CRYPT_20001
   :id: SWS_CRYPT_20001
   :status: rejected
   :reject_reason: not a requirement, cannot be tested
   :safety_level: QM

   The `CryptoAPI`_ provides a secure local access to specific information. The minimal information, which shall be accessable, are the specific system name, the private key, which is associated with the caller, the name of the `CA`_, which is used as a trust authority, and the `ara::crypto::x509::X509PublicKeyInfo`_ (or a fingerprint of the public key where a self-certified version is available elsewhere).

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20001

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20002
   :id: SWS_CRYPT_20002
   :status: rejected
   :reject_reason: not a requirement, cannot be tested
   :safety_level: QM

   The `ara::crypto::x509::X509Provider`_ shall store and provide the root `ara::crypto::x509::Certificate`_ and all needed `CA`_\ s along the `certification path`_, together with the reference to the corresponding public and private keys, which are handled by the `ara::crypto::keys::KeyStorageProvider`_. All elements, which are relevant for the `certification path`_, shall be stored with local access either hard-coded into the software or in a persistent and tamper-proof manner. The decision how to store the elements is based on:

   - Updatability of certificates: When certificates shall be exchangeable or revocable, then these are stored in a volatile but persistent storage. Fixed certificates, which stay forever for example, can be stored hard-coded.
   - Use case specific: An application or functional cluster can have pre-configured certificates, which are stored along side the configuration, e.g. in ARXML.
   - Project specific

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20002

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20003
   :id: SWS_CRYPT_20003
   :status: rejected
   :reject_reason: not a requirement, cannot be tested, also what algorithms are used in the system (or not) is project specific and not known by AUTOSAR
   :safety_level: QM

   The `FC Crypto`_ shall provide all cryptographic algorithms to generate, validate, and process certificates, which are used in the system. Depending on the certificate the `X.509 Provider`_ uses the corresponding `Crypto Provider`_. However, the `X.509 Provider`_ can either directly access the cryptographic algorithm or use the exposed interfaces provided by the `CryptoAPI`_.

   (`RS_CRYPTO_02204`_, `RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20003

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20004
   :id: SWS_CRYPT_20004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO_X509, SC_SVC_X509

   The `X.509 Provider`_ shall support `ASN.1`_ parsing. Thus it provides an `ASN.1`_ parser to read the specific syntax of `X.509`_ certificates. Typical `X.509`_ certificates must follow the definition given in `DOC_standardX509`_ and `DOC_rfc5280`_:

   #. Certificate

      #. Version Number
      #. `SWS_CRYPT_40216.ara::crypto::x509::Certificate::SerialNumber`_
      #. Signature Algorithm ID
      #. `SWS_CRYPT_40213.ara::crypto::x509::Certificate::IssuerDn`_
      #. Validity period

         #. `SWS_CRYPT_40214.ara::crypto::x509::Certificate::StartTime`_
         #. `SWS_CRYPT_40215.ara::crypto::x509::Certificate::EndTime`_

      #. `SWS_CRYPT_40112.ara::crypto::x509::BasicCertInfo::SubjectDn`_
      #. Subject Public Key Info

         #. Public Key Algorithm
         #. Subject Public Key

      #. Issuer Unique Identifier (optional)
      #. Subject Unique Identifier (optional)
      #. Extensions (optional)

   #. Certificate Signature Algorithm
   #. Certificate Signature

   Theses certificates are described by :ref:`CryptoServiceCertificate<ARMetaClass_CryptoServiceCertificate>` with all elements.

   (`RS_CRYPTO_02306`_)

   .. verify:: ASN.1 support
      :id: VC_SWS_CRYPT_20004

      parse a certificate, and use the Certificate class methods to verify that all asn.1 fields have been properly identified. 

The `X.509 Provider`_ parses certificates when an application or functional cluster uses the `CryptoAPI`_ interfaces for importing, storing, or verifying of `CSR`_\ s and certificates. This can be problematic when cross-certification or cross-signing is used. Cross-certification allows to trust one entity in another `PKI`_. Here, one part of the `PKI`_ tree signs a part of another `PKI`_ tree and vice verse. The `X.509 Provider`_ shall handle this cross-signing in a correct manner, transparent for the application or functional cluster.

.. sw_req:: Freedom of interference during update
   :id: SWS_CRYPT_20005
   :status: rejected
   :reject_reason: not a valid requirement, there's so many terms undefined ... also you cannot change the key-pair of a certificate anyways without also updating the certificate signature which is computed also over the public key
   :safety_level: QM

   It must be possible to regularly update any key pair of certificates, which are part of a `PKI`_ tree, without affecting any other key pair of related certificates, which can be also part of the same `PKI`_ tree or part of an independent tree.

   (`RS_CRYPTO_02112`_, `RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20005

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20006
   :id: SWS_CRYPT_20006
   :status: rejected
   :reject_reason: not a valid requirement, too vague, no definitions of who shall do what
   :safety_level: QM

   The `X.509 Provider`_ shall generate certificates, so called self-signed certificates, and `CSR`_\ s based on standardized cryptographic algorithms. A specific algorithm can be chosen by the application or the functional cluster in the generation call. It shall be ensured that the `Crypto Provider`_ exposes the needed algorithms. During the `CSR`_ generation a key pair, public and private key, is generated as well. These keys are stored, by the `Key Storage Provider`_. Therefore, the `X.509 Provider`_ shall use either internally or via exposed interfaces the functionality of the `Key Storage Provider`_ to create, store, and manage the keys.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20006

      <Verification criteria text>

`X.509 Provider`_ supports two variants of long-term storage types:

#. ''Persistent'' storage is dedicated for `X.509`_ artifacts that should survive after `ECU`_ restart / shutdown.
#. ''Volatile'' (or ''Session'') is dedicated for `X.509`_ artifacts, that are valuable only in scope of current session of an application or functional cluster, importing these artifacts to the storage.

.. sw_req:: SWS_CRYPT_20007
   :id: SWS_CRYPT_20007
   :status: rejected
   :reject_reason: what are issued certificates and how can the X509Provider identify them?
   :safety_level: QM

   The `X.509 Provider`_ shall store issued certificates in a persistent manner.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20007

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20009
   :id: SWS_CRYPT_20009
   :status: rejected
   :reject_reason: not a valid requirement, how can the X509Provider obtain a new certificate? where is this revocation list specified/required?
   :safety_level: QM

   When a certificates expires, the `X.509 Provider`_ shall replace the certificate with a new certificate. Additionally, the `X.509 Provider`_ may add the certificate on revocation list. The `X.509 Provider`_ shall update the internal state to reflect this change.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20009

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20010
   :id: SWS_CRYPT_20010
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   `X.509 Provider`_ implementation shall require especial capability ''Trust Master'' from applications that will set specific certificate as a root of trust `SWS_CRYPT_40625.ara::crypto::x509::X509Provider::SetAsRootOfTrust`_.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20010

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20011
   :id: SWS_CRYPT_20011
   :status: rejected
   :reject_reason: not a valid requirement, how shall POP be done?
   :safety_level: QM

   `X.509 Provider`_ shall support the Proof-Of-Possession (POP) of the private key.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20011

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40943
   :id: SWS_CRYPT_40943
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYPTO_X509,SC_SVC_X509,SC_X509_CERTIFICATES,SC_X509_X509PROVIDERIMPL

   The functions `SWS_CRYPT_40915.ara::crypto::x509::X509Provider::ParseCustomCertExtensions`_, `SWS_CRYPT_40914.ara::crypto::x509::X509Provider::ParseCustomCertExtensions`_ shall parse the extension identified by the parameter oid of the provided Certificate and call the functions of the provided callback class customExtensionsParser in the order of occurence of the ASN.1 elements in the parsed certificate. If the parameter oid is not given, then ParseCustomCertExtensions shall parse all extensions of the certificate.

   - If the parameter oid is given but the certificate does not contain an extension with the given oid, then ParseCustomCertExtensions shall return CryptoErrorDomain::kUnexpectedValue.
   - If a function of the callback class customExtensionsParser returns any error, then ParseCustomCertExtensions shall stop parsing the certificate and return CryptoErrorDomain::kRuntimeFault.

   (`RS_CRYPTO_02306`_)

   .. verify:: Parse custom certificate extension fields
      :id: VC_SWS_CRYPT_40943

      Load the X509 provider. Call ParseCertificate and call the ParseCustomCertExtensions. Check that it parses all extensions of the certificate or corresponding OID.


Certificate Signing Request
^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_CRYPT_20301
   :id: SWS_CRYPT_20301
   :status: accepted
   :reject_reason: borderline understandable requirement, formulation is not a requirement
   :safety_level: QM
   :securityrelevant: False

   The `X.509 Provider`_ produces the Certificate Signing Request by `SWS_CRYPT_40640.ara::crypto::x509::X509Provider::CreateCertSignRequest`_. This is done in a specific context, which needs an identifier of the target asymmetric cryptographic algorithm and the corresponding public-private key pair. The `ara::crypto::x509::CertSignRequest`_\ (CSR) is signed by the private key and contains the public key.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20301

      <Verification criteria text>

The identification of the used algorithm is done by the common name, as specified in `Cryptographic Primitives Naming Convention`_.

The `X.509 Provider`_ delegates the `CSR`_ self-signature creation to the corresponding context, which is also responsible for processing of the correspondent private key.

.. sw_req:: SWS_CRYPT_20302
   :id: SWS_CRYPT_20302
   :status: rejected
   :reject_reason: not a valid requirement, what is the interface call? what is global configuration?
   :safety_level: QM

   `X.509 Provider`_ shall encode all meta-information (\ `Distinguished name`_ and `X.509`_ Extensions). This meta-information is added during the `CSR`_ generation to the `CSR`_ before the signature is generated. The `Distinguished name`_ and `X.509`_ Extensions, can be either global or locally defined. The specific context is given either during the interface call (locally defined) or specified in the configuration (global). However, the specific local settings shall overwrite the global ones during the `CSR`_ generation. If no meta-information is provided, the global ones shall be used as default.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20302

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20303
   :id: SWS_CRYPT_20303
   :status: rejected
   :reject_reason: not a valid requirement, not precise enough, what is meta-information?
   :safety_level: QM

   All meta-information shall be encoded according to the `X.509`_ specification (as given in `DOC_standardX509`_, `DOC_rfc2986`_, `DOC_rfc5967`_, `DOC_rfc2511`_, `DOC_rfc4211`_, `DOC_rfc2311`_, and `DOC_X_2e_690`_\ ).

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20303

      <Verification criteria text>

`X.509 Provider`_ distinguishes three states of a `CSR`_:

#. ''New'' - the `CSR`_ is created, but is not yet sent to the Certification Authority (\ `CA`_\ ).
#. ''Pending'' - the `CSR`_ was already sent to the `CA`_, but the internal was not yet updated. Either the `CSR`_ was not returned or was not processed.
#. ''Retrieved'' - the `CSR`_ was returned from the `CA`_, and is either processed or the processing was not started yet.

When a signed `CSR`_ is retrieved, the `X.509 Provider`_ will import the `CSR`_ and starts the processing.

.. sw_req:: SWS_CRYPT_20304
   :id: SWS_CRYPT_20304
   :status: rejected
   :reject_reason: not a valid requirement, what means stored locally? which interface shall be provided?
   :safety_level: QM

   Each `CSR`_ is an artifact produced by the `X.509 Provider`_ and is stored locally. The `CryptoAPI`_ provides an interface to allow an application or functional cluster to trigger the storing.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20304

      <Verification criteria text>


Using Certificates
^^^^^^^^^^^^^^^^^^

.. sw_req:: Importing / Installation
   :id: SWS_CRYPT_20601
   :status: rejected
   :reject_reason: not a valid requirement, what is the mentioned mechanism? how is installation done? what is meant by install certification path?
   :safety_level: QM

   The `X.509 Provider`_ provides a mechanism for applications or functional clusters to import `SWS_CRYPT_40621.ara::crypto::x509::X509Provider::Import`_ or install certificates, parts of `certification path`_\ s, or full `certification path`_\ s.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20601

      <Verification criteria text>

This allows the user to integrate certificates into the system, especially when these are generated outside the system itself. Therefore, the `CryptoAPI`_ provides an interface to import certificates. This interface can be configured during the integration phase by using the `PortInterface`_, as shown in `Certificate deployment`_, or the specific API call. When a certificate is imported, the `X.509 Provider`_ validates the certificate or the `certification path`_\ s with the corresponding `PKI`_. Additionally, the `X.509 Provider`_ checks if all `Distinguished name`_\ s and `X.509`_ Extensions are matching the pre-configured meta-information (global information) or specified ones (local information). Specific meta-information is provided by the application or functional cluster via the interface call. If no specific meta-information is provided, the global ones are used as default. Importing can be done either via a file, which is stored on the system, or as an `ASN.1`_ encoded information directly. If an internal error occurred or the internal policy prohibits the importing, the caller will be informed by an error.

.. sw_req:: Exporting
   :id: SWS_CRYPT_20602
   :status: rejected
   :reject_reason: not a valid requirement, how shall the export be done? the X509Provider cannot export anything without being triggered by an adaptive application
   :safety_level: QM

   The `X.509 Provider`_ exports a certificate, a bundle of certificates, a part of a `certification path`_, or a full `certification path`_. The private key of the corresponding export is not included in the export.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20602

      <Verification criteria text>

The export is done in `ASN.1`_ encoding according to `X.509`_ standard. The application or functional cluster can define the certificate format, such as `BER`_, `DER`_, or `PEM`_, and specify if the export shall be stored as file or provided directly. The used meta-information, `Distinguished name`_ and `X.509`_ Extension, ca be provided locally during the export, or provided globally, as configured. However, the local ones will overwrite the global ones. If no meta-information is given, the global ones are used as default. Revoked certificated are not exported. In this case or the exporting cannot be done, either an internal error occurred or the internal policy prohibits it, the caller will be informed by an error.

.. sw_req:: Getting or Querying
   :id: SWS_CRYPT_20603
   :status: rejected
   :reject_reason: not a valid requirement, reads like explanatory text covering several interfaces without explicitly mentioning them or exactly specifying their behavior
   :safety_level: QM

   When an application or a functional cluster needs a specific certificate, it can either use a configured one (this is provided via the :ref:`CryptoCertificateInterface<ARMetaClass_CryptoCertificateInterface>` ) or can get a certificate via the `X.509 Provider`_ mechanism. If the user knows, which certificate it wnts to access, it can do this by providing the direct handle or the `COUID`_. However, it occurs that the user does not know exactly which certificate is needed. Therefore, the `X.509 Provider`_ allows to query the certificate. The application or functional cluster then can provide either certificate information, such as certificate serial number or issuer, the meta-information, part of the meta-information, the environment the certificate is used for (e.g., `IPsec`_ or `TLS`_\ ), or provide parts of the `certification path`_. In this case the `X.509 Provider`_ provides a list of all matching certificates `ara::crypto::x509::BasicCertInfo`_ or an error, when no matching certificate was found o r the caller has not the corresponding access rights for the found certificates.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20603

      <Verification criteria text>

.. sw_req:: Querying with wildcards
   :id: SWS_CRYPT_40912
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   When an instance of class `ara::crypto::x509::X509DN`_ is created all attributes of this instance shall be none-initialized. None-initialized attributes shall serve as wildcards.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40912

      <Verification criteria text>

.. sw_req:: Sets of certificates
   :id: SWS_CRYPT_40913
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The function `SWS_CRYPT_40631.ara::crypto::x509::X509Provider::FindCertByDn`_ shall provide a set of all certificates that match the attributes of parameter subjectDn. The function findCertByDn shall ignore none-initialized attributes of parameter subjectDn for the search for certificates.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40913

      <Verification criteria text>

Figure `Certificate deployment`_ shows the model elements that are relevant for the deployment of certificates.

.. _`Certificate deployment`:

.. figure:: img/AR_MetaModel_DOC_CryptoCertificateDeployment.png

   Certificate deployment

.. sw_req:: Validation of certification path
   :id: SWS_CRYPT_20611
   :status: rejected
   :reject_reason: too vague, when is a certificate installed? how will the validation be triggered?
   :safety_level: QM

   When a certificate is installed, the whole certificate chain must be validated based on the whole tree path up to the root certificate (e.g., vehicle root) by `SWS_CRYPT_40629.ara::crypto::x509::X509Provider::CheckCertStatus`_, `SWS_CRYPT_40630.ara::crypto::x509::X509Provider::CheckCertStatus`_, `SWS_CRYPT_40615.ara::crypto::x509::X509Provider::CountCertsInChain`_, `SWS_CRYPT_40616.ara::crypto::x509::X509Provider::ParseCertChain`_, `SWS_CRYPT_40617.ara::crypto::x509::X509Provider::ParseCertChain`_, `SWS_CRYPT_40619.ara::crypto::x509::X509Provider::VerifyCertChain`_. Only certificates, which are not root certificates, are checked.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20611

      <Verification criteria text>

Root certificates are not checked, because these are the trust anchors of the system. Because root certificates play this special role, root certificate shall be stored in a tamper proof manner to avoid malicious manipulation. How this is done is not part of this standard.

.. sw_req:: SWS_CRYPT_20612
   :id: SWS_CRYPT_20612
   :status: rejected
   :reject_reason: not a valid requirement, no concrete interfaces a specified, detailed functional specification is not provided either
   :safety_level: QM

   Supporting a full certificate life-cycle, the `FC Crypto`_ provides functionality to generate certificate signing request, where the needed encoding (i.e., `DER`_ or `PEM`_\ ) can be specified and the correct setting is ensured. The `CryptoAPI`_ provides this interface for CSR generation. Additionally, the `CryptoAPI`_ offers the specific interfaces to generate certificates and certificate chains, which can then be used by other protocols, i.e., `IKE`_.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20612

      <Verification criteria text>

The `PKI`_ contains the certificates of the vehicle side, i.e. all certificates or artifacts that are part of the vehicle. It is structured based on functions on the `CA`_ level (level 2) and on distributed issuers on the Sub-CA level (level 3). The top level is defined by the vehicle root certificate, which is provided by every OEM and serves as a trust anchor. Also `X.509 Provider`_ may keep root certificates of 3rd party trusted `CA`_\ s in order to communicate with external service providers.

.. sw_req:: SWS_CRYPT_20613
   :id: SWS_CRYPT_20613
   :status: rejected
   :reject_reason: not a valid requirement, how is en/decoding according to ANS.1 to be provided? how can it be selected?
   :safety_level: QM

   The `FC Crypto`_ allows to encode and decode `ASN.1`_-based standard formats (like `DOC_rfc5208`_, `DOC_rfc7292`_\ ), as specified in `DOC_standardX680`_, `DOC_standardX682`_, and `DOC_standardX683`_. The `CryptoAPI`_ allows an application or functional cluster to select the encoding.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20613

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20614
   :id: SWS_CRYPT_20614
   :status: rejected
   :reject_reason: not a valid requirement, no functional requirement is even mentioned, this reads like a (bad) summary of what TPS_Manfist specifies
   :safety_level: QM

   The `CryptoAPI`_ provide all required `X.509`_ functionality related with access to the certification target private key (used for signature of own certificate request, via top-level context interface). The target private key can have a type different from signature (e.g., decryption or key-agreement). This is specified by the connection between :ref:`CryptoCertificate<ARMetaClass_CryptoCertificate>` and :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>`. This connection is done by a mapping.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20614

      <Verification criteria text>

The mapping is provided by :ref:`CryptoCertificateToCryptoKeySlotMapping<ARMetaClass_CryptoCertificateToCryptoKeySlotMapping>` as shown in `Certificate deployment`_.

.. sw_req:: SWS_CRYPT_20615
   :id: SWS_CRYPT_20615
   :status: rejected
   :reject_reason: borderline understandable, no concrete interfaces are mentioned, further it is not mentioned how self-signed certificates can be obtained
   :safety_level: QM

   The `X.509 Provider`_ shall verify self-signed certificates besides `PKI`_ based signatures. The `CryptoAPI`_ provides methods to specify the certificate and the used cryptographic algorithm. Based on the algorithm the `X.509 Provider`_ compares the given signature with the calculated one. If both are matching, the certificate is valid. Otherwise, the `X.509 Provider`_ will return an error.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20615

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20616
   :id: SWS_CRYPT_20616
   :status: rejected
   :reject_reason: not a valid requirement, who is the PKI client? what interface shall use the private key?
   :safety_level: QM

   The access to the `PKI`_-client's private key shall be used only internally and indirectly via the `X.509 Provider`_ interface. The private key will never leave the boundary of the `FC Crypto`_.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20616

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20617
   :id: SWS_CRYPT_20617
   :status: rejected
   :reject_reason: not a valid requirement, which functions are meant? and how is any of this functional specification?
   :safety_level: QM

   `X.509 Provider`_ is using the base cryptographic functions provided by the `Crypto Provider`_. `CryptoAPI`_ provides related functions to store, retrieve, enumerate, verify, and use the information stored in the certificates.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20617

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20618
   :id: SWS_CRYPT_20618
   :status: rejected
   :reject_reason: not a valid requirement, a certificate store is never defined, the protection mechanisms mentioned are just examples (explanatory)
   :safety_level: QM

   In the `CryptoAPI`_ context, the certificate store is protected from unauthorized access and tampering. This can be done by cryptographic mechanism, such as providing an `MAC`_, or by storing the certificates in a secure storage, such as a `TPM`_.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20618

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20619
   :id: SWS_CRYPT_20619
   :status: rejected
   :reject_reason: borderline understandable, sounds like an abstract summary of a X509Provider implementation
   :safety_level: QM

   During the initialization of the *FC Crypto*, all needed steps for service instantiation is done. This includes importing a root `CA`_ public key, setting up the `certification path`_ with all public keys along the path, checking the revocation status of certificates, updating the *X.509 Provider* internal management structure with certificate status, and the certificate ecosystem.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20619

      <Verification criteria text>


Revocation of certificates
^^^^^^^^^^^^^^^^^^^^^^^^^^

The `X.509 Provider`_ supports the revocation of certificates. This is done by using standard mechanism, such as certificate revocation lists (\ `CRL`_\ s) and certificate trust lists (\ `CTL`_\ s). The `X.509 Provider`_ is the organizational part of the `FC Crypto`_, which handles and stores during run-time these `CRL`_\ s and `CTL`_\ s. The `CryptoAPI`_ provides interfaces, which allow application and functional clusters to import, export, and manage these lists.

.. sw_req:: CRL and CTL usage
   :id: SWS_CRYPT_20901
   :status: rejected
   :reject_reason: not a valid requirement, too unspecific (general support for this or that is RS level), it is not mentioned what exactly the X509Provider shall do with CRL/CTL (it can do this, it can do that, but shall do nothing)
   :safety_level: QM

   The `X.509 Provider`_ shall support `CRL`_ and `CTL`_. The format of `CRL`_ and `CTL`_ are defined in `DOC_rfc5280`_, `DOC_rfc6518`_, `DOC_rfc8398`_, and `DOC_rfc8399`_ and is not part of this standard. The `X.509 Provider`_ can store the *CRL* and the *CTL* in an own internal used structure. However, the `X.509 Provider`_ can also use the provided information to update the corresponding elements. The update can be either the deletion of the element or setting a mark that the element was revoked.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20901

      <Verification criteria text>

`CRL`_ is a list of digital certificates that have been revoked before their expiration date was reached. This list contains all the serial numbers of the revoked certificates and the revoked data.

.. sw_req:: SWS_CRYPT_20902
   :id: SWS_CRYPT_20902
   :status: rejected
   :reject_reason: how is this even remotely a requirement?
   :safety_level: QM

   Given in `DOC_rfc5280`_ the `CRL`_ can contain two different states:

   #. Revoked: certificates that are irreversibly revoked.
   #. Hold: certificates that are marked as temporally invalid.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20902

      <Verification criteria text>

`CryptoAPI`_ shall provide two ways to get `CRL`_:

#. Offline: An application or functional cluster provides a `CRL`_ to the `X.509 Provider`_.
#. Online: `X.509 Provider`_ opens a secure channel to a backend system. After a successful established connection, the `X.509 Provider`_ gets the matching `CRL`_. The location of the specific backend system can either configured or provided via an application or functional cluster.

.. sw_req:: Import
   :id: SWS_CRYPT_20903
   :status: rejected
   :reject_reason: not a valid requirement, no functional behavior is specified
   :safety_level: QM

   The `X.509 Provider`_ allows to import `SWS_CRYPT_40620.ara::crypto::x509::X509Provider::ImportCrl`_ and update the `CRL`_. These `CRL`_ can be either stored in the `X.509 Provider`_ separately or in combination with the certificate. The application or functional cluster can call the interface ``ImportCrl``, which is provided by the `CryptoAPI`_.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20903

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20904
   :id: SWS_CRYPT_20904
   :status: rejected
   :reject_reason: not a valid requirement, RS level at best, what is the online mode?
   :safety_level: QM

   The `X.509 Provider`_ shall support the online mode to get and update `CRL`_.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20904

      <Verification criteria text>

.. sw_req:: Verify
   :id: SWS_CRYPT_20905
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The function `SWS_CRYPT_40618.ara::crypto::x509::X509Provider::VerifyCert`_ shall verify if a certificate is valid. Therefore, the `X.509 Provider`_ checks additionally if a certificate was revoked, The revocation of the certificate is given via the `CRL`_. This check can either be done via a call by an application or functional cluster (offline mode) or via a connection to a backend (online mode):

   - In offline mode: An application or functional cluster provides the `CRL`_ to the `X.509 Provider`_ via an interface, which is exposed by the *CryptoAPI*.
   - in online mode: The `X.509 Provider`_ uses a provided location to get the `CRL`_. The location was provided by configuration or given in the interface call.

   In both cases, the `X.509 Provider`_ uses the `CRL`_ to check if one of the internal stored certificate is listed. Is a certificate listed the `X.509 Provider`_ revokes the certificate internally.

   (`RS_CRYPTO_02306`_)

   .. verify:: revocation of certificates
      :id: VC_SWS_CRYPT_20905

      import well known root, ca and end entity certificates. import a crl revoking those certificates. check that certificates can be revoked. 

.. sw_req:: SWS_CRYPT_20906
   :id: SWS_CRYPT_20906
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The `X.509 Provider`_ shall support the standard protocol, `ara::crypto::x509::OcspResponse`_ (as defined in `DOC_rfc6960`_\ ) and `OCSP`_ Stapling (as defined in `DOC_rfc6066`_, `DOC_rfc6961`_, and `DOC_rfc8446`_\ ), to check if a certificate is revoked. `OCSP`_ is an alternative to `CRL`_\ s.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20906

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20907
   :id: SWS_CRYPT_20907
   :status: accepted
   :reject_reason: forumlation is horrible and part of the requirment is unnecessary, but there is a funcational part
   :safety_level: QM
   :securityrelevant: False

   The `CryptoAPI`_ provides methods `SWS_CRYPT_40626.ara::crypto::x509::X509Provider::CreateOcspRequest`_, `SWS_CRYPT_40627.ara::crypto::x509::X509Provider::CreateOcspRequest`_ to generate an `ara::crypto::x509::OcspRequest`_ request, which is defined in `DOC_rfc6960`_. The method can be used by an application or functional cluster.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20907

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_20908
   :id: SWS_CRYPT_20908
   :status: rejected
   :reject_reason: borderline requirement, sounds more like RS level, what interface is meant and what request shall be generated?
   :safety_level: QM

   The `X.509 Provider`_ shall support request generation for the revocation of certificates.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20908

      <Verification criteria text>

.. sw_req:: Signalization of revoked certificate by application or functional cluster
   :id: SWS_CRYPT_20909
   :status: rejected
   :reject_reason: not a valid requirement, who are dedicated applications and how do they inform the X509Provider?
   :safety_level: QM

   Dedicated applications are allowed to inform the *X.509 Provider* of a misuse or of the invalidity of certificates. The `X.509 Provider`_ stores this information by revoking internally the specified certificate. This can either be done in the internal structure where certificates are stored or by updating the stored revocation list. When the *X.509 Provider* generates a *CRL*, it uses its internal information.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20909

      <Verification criteria text>

.. sw_req:: Internal signalization of revoked certificate
   :id: SWS_CRYPT_20910
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The *X.509 Provider* shall mark certificates in its internal structure or update the stored revocation list as revoked, when the *X.509 Provider* recognizes that a certificate is not valid anymore and thus shall be revoked. This can occur during `certification path`_ validation or verification of a certificate.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_20910

      <Verification criteria text>

.. sw_req:: Configuration Options
   :id: SWS_CRYPT_40972
   :status: rejected
   :reject_reason: not a valid funcational requirement
   :safety_level: QM

   The FC Crypto shall provide two configuration options. A configuration field contains either the URL or the identifier to specify either the URL for the backend (local / stack usage) or the required service interface.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40972

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40973
   :id: SWS_CRYPT_40973
   :status: rejected
   :reject_reason: not a valid requirement, completely unclear, what online fucntions? how to repor the error?
   :safety_level: QM

   The FC Crypto shall report an error by calling the online functions if the configuration is empty, not performed or the configuration parameter is not a matching combination. This allows the application to react on the existing problem.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40973

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40974
   :id: SWS_CRYPT_40974
   :status: rejected
   :reject_reason: not a valid requirement, what to do for one configuration? what to do for the other? the additional behavior is not specified
   :safety_level: QM

   The FC Crypto shall handle the additional behavior to send or request OCSP tickets via the configured mechanism.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40974

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40975
   :id: SWS_CRYPT_40975
   :status: rejected
   :reject_reason: not a valid requirement, how to do this? return value for which interface?
   :safety_level: QM

   The FC Crypto shall inform the application via an return value that the CRL was updated via configured mechanism.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40975

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40976
   :id: SWS_CRYPT_40976
   :status: rejected
   :reject_reason: not a valid requirement, how to do this? return value for which interface?
   :safety_level: QM

   The FC Crypto shall inform the application via an return value, that the online information was sent to the configured mechanism.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40976

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40977
   :id: SWS_CRYPT_40977
   :status: rejected
   :reject_reason: not a valid requirement, how to do this? return value for which interface?
   :safety_level: QM

   The FC Crypto shall inform the application via an return value, that the validity of a given certificate was checked online via the configured mechanism.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40977

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40978
   :id: SWS_CRYPT_40978
   :status: rejected
   :reject_reason: not a valid requirement, how to do this? return value for which interface?
   :safety_level: QM

   The FC Crypto shall provide a mechanism, which is used via the calling user (FC Crypto itself or application), allowing to get the last received OCSP ticket.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40978

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40979
   :id: SWS_CRYPT_40979
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The FC Crypto shall update the internal state of a certificate, if the certificate was invalidated via a given OCSP ticket and if the certificate is handled via the internal certificates management.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40979

      <Verification criteria text>

.. sw_req:: SWS_CRYPT_40980
   :id: SWS_CRYPT_40980
   :status: rejected
   :reject_reason: borderline understandable, what means point to the successor? in what circumstances?
   :safety_level: QM

   The FC Crypto shall point to the successor of an invalidated certificate, if the OCSP ticket provides a successor.

   (`RS_CRYPTO_02306`_)

   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_40980

      <Verification criteria text>
