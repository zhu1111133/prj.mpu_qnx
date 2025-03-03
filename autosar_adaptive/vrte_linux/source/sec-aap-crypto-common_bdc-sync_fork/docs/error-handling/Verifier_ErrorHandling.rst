Verifier
================

**Error Handling review for Verifier**

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25 25 25
   :stub-columns: 1
   
   *  -  SWS ID
      -  API
      -  DESCRIPTION
      -  REQUEST STATUS
      -  NOTE
      -  STATUS
   *  -  [SWS_CRYPT_01821]
      -  VerifierPublicCtx::SetKey()
      -  shall return kUsageViolation error, if the allowed usage flag kAllowVerification of the provided PublicKey is not set.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_01821]
      -  VerifierPublicCtx::SetKey()
      -  shall return kIncompatibleArguments error, if the provided PublicKey belongs to a different CryptoProvider instance.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_01821]
      -  VerifierPublicCtx::SetKey()
      -  shall return  kIncompatibleArguments error, if the CryptoAlgId of the provided PublicKey is not compatible with the CryptoAlgId used to instantiate this context.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted 
   *  -  [SWS_CRYPT_02417]
      -  VerifierPublicCtx::VerifyPrehashed()
      -  shall return kProcessingNotFinished, if a HashFunctionCtx has been supplied and the hash value computation has not been finished.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_02417]
      -  VerifierPublicCtx::VerifyPrehashed()
      -  shall return kUninitializedContext, if SetKey has not been called before.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_02417]
      -  VerifierPublicCtx::VerifyPrehashed()
      -  shall return kInvalidInputSize, if the supplied ReadOnlyMemRegion parameter hashValue or context or signature is incompatible with the configured signature algorithm.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_02417]
      -  VerifierPublicCtx::VerifyPrehashed()
      -  shall return kInvalidArgument, if the CryptoAlgId of the provided HashFunctionCtx or the directly provided CryptoAlgId is incompatible with the configured signature algorithm.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_02417]
      -  VerifierPublicCtx::VerifyPrehashed()
      -  shall return  kIncompatibleObject, if the CryptoAlgId of this context does not match the CryptoAlgId of signature; or the required CryptoAlgId of the hash is not kAlgIdDefault and the required hash CryptoAlgId of this context does not match hashAlgId or the hash CryptoAlgId of signature.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_02417]
      -  VerifierPublicCtx::VerifyPrehashed()
      -  shall return kIncompatibleArguments, if the provided hash CryptoAlgId is not kAlgIdDefault and the CryptoAlgId of the provided signature object does not match the provided hash CryptoAlgId.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_02417]
      -  VerifierPublicCtx::VerifyPrehashed()
      -  shall return kBadObjectReference, if the provided signature object does not reference the public key loaded to the context, i.e. if the COUID of the public key in the context is not equal to the COUID referenced from the signature object.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_02419]
      -  VerifierPublicCtx::Verify()
      -  shall return kUninitializedContext, if SetKey was not called before.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_02419]
      -  VerifierPublicCtx::Verify()
      -  shall return kInvalidInputSize, if a supplied ReadOnlyMemRegion parameter’s size is incompatible with the configured signature algorithm.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted

