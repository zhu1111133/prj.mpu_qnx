CryptoProvider
==============

**Error Handling review for CryptoProvider**

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25 25 25
   :stub-columns: 1

   *  -  SWS ID
      -  API
      -  DESCRIPTION
      -  REQUEST STATUS
      -  STATUS
      -  NOTE
   *  -  [SWS_CRYPT_00500]
      -  CryptoProvider::CreateRandomGeneratorCtx()
      -  kUnknownIdentifier, if the provided CryptoAlgId is not supported or equals kAlgIdDefault but the ara::crypto::cryp::CryptoProvider does not support random number generation
      -  valid requirements - wrong implementation
      -  Accepted
      -  second condition not checked(algId==kAlgIdDefault but crypto provider doesn't support rng)
   *  -  [SWS_CRYPT_00500]
      -  CryptoProvider::CreateRandomGeneratorCtx()
      -  kBusyResource, if seeding is requested but cannot be provided.
      -  valid requirements - wrong implementation
      -  Accepted
      -  should happen only when seeding is requested and not global rng
   *  -  [SWS_CRYPT_00500]
      -  CryptoProvider::CreateRandomGeneratorCtx()
      -  kInvalidArgument, if the provided CryptoAlgId is supported but does not refer to random number generation
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_00601]
      -  CryptoProvider::CreateKeyDerivationFunctionCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_00901]
      -  CryptoProvider::CreateHashFunctionCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40960]
      -  CryptoProvider::CreateHashDigest()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_01200]
      -  CryptoProvider::CreateMessageAuthnCodeCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40963]
      -  CryptoProvider::CreateSymmetricBlockCipherCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40964]
      -  CryptoProvider::CreateStreamCipherCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_01806]
      -  CryptoProvider::CreateAuthCipherCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40965]
      -  CryptoProvider::CreateSymmetricKeyWrapperCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_02400]
      -  CryptoProvider::CreateVerifierPublicCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_02408]
      -  CryptoProvider::CreateSignerPrivateCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_02409]
      -  CryptoProvider::CreateSigEncodePrivateCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_02410]
      -  CryptoProvider::CreateMsgRecoveryPublicCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40966]
      -  CryptoProvider::CreateEncryptorPublicCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40967]
      -  CryptoProvider::CreateKeyEncapsulatorPublicCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40968]
      -  CryptoProvider::CreateKeyDecapsulatorPrivateCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40961]
      -  CryptoProvider::CreateSignature()
      -
      -  valid requirements - missing implementation
      -  Accepted
      -  only kUnknownIdentifier is implemented correctly
   *  -  [SWS_CRYPT_40969]
      -  CryptoProvider::CreateKeyAgreementPrivateCtx()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40971]
      -  CryptoProvider::ConvertToAlgName()
      -
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40962]
      -  CryptoProvider::GeneratePrivateKey()
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  kUnknownIdentifier - implemented, kInvalidArgument - not implemented
   *  -  [SWS_CRYPT_40962]
      -  CryptoProvider::Generate*()
      -  kUnknownIdentifier, if the provided CryptoAlgId is not supported.
      -  valid requirements - correct implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40962]
      -  CryptoProvider::Generate*()
      -  kInvalidArgument, if the provided CryptoAlgId is supported but does not refer to primitive that the interfaces shall generate.
      -  valid requirements - wrong implementation
      -  Accepted
      -  each method check the algId but returns kUnexpectedValue if not supported, also not sure all algIds from those switches are correct and need to be reviewed
   *  -  [SWS_CRYPT_04200]
      -  CryptoProvider::Load*()
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  some of the specified errors are checked(in API and in backend) but some aren't fully implemented and some extra ones are present
   *  -  [SWS_CRYPT_04202]
      -  CryptoProvider::ExportSecuredObject(CryptoObject)
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  not implemented: kIncompatibleObject if the flag kAllowKeyExporting of the SymmetricKey set in the provided SymmetricKeyWrapperCtx is not set to TRUE
   *  -  [SWS_CRYPT_04213]
      -  CryptoProvider::ExportSecuredObject(IOInterface)
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  not implemented: kIncompatibleObject if the flag kAllowKeyExporting of the SymmetricKey set in the provided SymmetricKeyWrapperCtx is not set to TRUE
   *  -  [SWS_CRYPT_04203]
      -  CryptoProvider::ExportPublicObject()
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  not implemented: kUnexpectedValue if the underlying resource this IOInterface points contains a RestrictedUseObject -> only Signature doesn't inherit from RestrictedUseObject, does this error mean that only Signature can be exported with this function?
   *  -  [SWS_CRYPT_04204]
      -  CryptoProvider::ImportSecuredObject()
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  not implemented: kIncompatibleObject if the flag kAllowKeyExporting of the SymmetricKey set in the provided SymmetricKeyWrapperCtx is not set to TRUE
   *  -  [SWS_CRYPT_04205]
      -  CryptoProvider::ImportPublicObject()
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  not implemented: kInsufficientCapacity, implemented but wrong(done correctly on backend side): kUnexpectedValue
   *  -  [SWS_CRYPT_04207]
      -  CryptoProvider::GetPayloadStorageSize()
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  kUnknownIdentifier: the kAlgIdUndefined case not checked; kIncompatibleArguments: not implemented
   *  -  [SWS_CRYPT_04208]
      -  CryptoProvider::AllocVolatileContainer(size_t)
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  kUnreservedResource instead of kInsufficientResource
   *  -  [SWS_CRYPT_40959]
      -  CryptoProvider::AllocVolatileContainer(std::pair<AlgId, CryptoObjectType>)
      -
      -  valid requirements - missing implementation
      -  Accepted
      -  n.a.
   *  -  [SWS_CRYPT_40959]
      -  CryptoProvider::GenerateSymmetricKey()
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  not implemented: kIncompatibleArguments error, if allowedUsage is incompatible with target algorithm specified by ara::crypto::CryptoAlgId.
