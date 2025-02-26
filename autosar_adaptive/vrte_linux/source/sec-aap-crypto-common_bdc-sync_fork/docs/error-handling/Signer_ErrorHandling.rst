Signer
================

**Error Handling review for SignerPrivateCtx**

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25 25 25
   :stub-columns: 1
   
   *  -  SWS ID
      -  API
      -  DESCRIPTION
      -  REQUEST STATUS
      -  STATUS
      -  Note
   *  -  [SWS_CRYPT_01820]
      -  SignerPrivateCtx::SetKey()
      -  shall return  kUsageViolation error if the allowed usage flag kAllowSignature of the provided PrivateKey is not set
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandeld errors. [SWS_CRYPT_01820]{DRAFT} The interface ara::crypto::cryp::VerifierPublicCtx::SetKey -> should be ara::crypto::cryp::SignerPrivateCtx::SetKey
   *  -  [SWS_CRYPT_01820]
      -  SignerPrivateCtx::SetKey()
      -  shall return  kIncompatibleArguments error if the provided PrivateKey belongs to a different CryptoProvider instance 
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01820]
      -  SignerPrivateCtx::SetKey()
      -  shall return   kIncompatibleArguments error, if the ara::crypto::CryptoAlgId of the provided PrivateKey is not compatible with the CryptoAlgId used to instantiate this context
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_02415]
      -  SignerPrivateCtx::SignPreHashed(HashFunctionCtx)
      -  shall return  ProcessingNotFinished  if a HashFunctionCtx has been supplied and the hash value computation has not been finished
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandeld errors (kInvalidArgument) and wrong implementation of kInvalidInputSize error
   *  -  [SWS_CRYPT_02415]
      -  SignerPrivateCtx::SignPreHashed(HashFunctionCtx), SignPreHashed(AlgId Hash, ReadOnlyMemRegion)
      -  shall return  UninitializedContext if SignerPrivateCtx::SetKey was not called before 
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandeld errors (kInvalidArgument) and wrong implementation of kInvalidInputSize error
   *  -  [SWS_CRYPT_02415]
      -  SignerPrivateCtx::SignPreHashed(HashFunctionCtx), SignPreHashed(AlgId Hash, ReadOnlyMemRegion)
      -  shall return kInvalidInputSize , if the supplied ReadOnlyMemRegion parameter hashValue or context is incompatible with the configured signature algorithm
      -  invalid requirements - wrong implementation
      -  Accepted
      -   More information is needed about the ReadOnlyMemRegion context received as a parameter. What shold we do with that parameter? Is that needed for a specific AlgId? If yes for which AlgIds? Should this parameter be optional? Because the current implementation throws kIvalindInputSize if context.empty() == true. We can not call SinPreHashed() with an empty ReadOnlyMemRegion context even if this parameter is an optional one and the declaration of this method provides a default ReadyOnlyMemRegion().
   *  -  [SWS_CRYPT_02415]
      -  SignerPrivateCtx::SignPreHashed(HashFunctionCtx), SignPreHashed(AlgId Hash, ReadOnlyMemRegion)
      -  shall return  kInvalidArgument if the CryptoAlgId of the provided HashFunctionCtx or the directly provided CryptoAlgId is incompatible with the configured signature algorithm.
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_02416]
      -  SignerPrivateCtx::Sign()
      -  kUninitializedContext if SignerPrivateCtx::SetKey was not called before
      -  valid requirements - correct implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_02416]
      -  SignerPrivateCtx::Sign()
      -   kInvalidInputSize if a supplied ReadOnlyMemRegionparameter’s size is incompatible with the configured signature algorithm
      -  valid requirements - correct implementation
      -  Accepted
      -  Current implementation throws kInvalidInputSize if the ReadOnylMemRegion value is empty, besides that more information is needed about the ReadOnlyMemRegion context received as a parameter. What shold we do with that parameter? In the current implementation of Sing() the ReadOnlyMemRegion context is never used even if the user provides one. Should we use that context value for a specific AlgId if the user provides one ? If yes for which AlgIds ? Should we throw kInvalidIputSize if a specific AlgId requires a ReadOnlyMemRegion context but the user does not provides one ?
