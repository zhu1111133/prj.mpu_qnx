MsgRecovery
================

**Error Handling review for MsgRecovery**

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
   *  -  [SWS_CRYPT_01823]
      -  MsgRecoveryPublicCtx::SetKey()
      -  shall return kUsageViolation, if the allowed usage flag kAllowVerification of the provided PublicKey is not set.
      -  valid requirements - wrong implementation
      -  Error is checked in wrong order
      -  Accepted
   *  -  [SWS_CRYPT_01823]
      -  MsgRecoveryPublicCtx::SetKey()
      -  shall return kIncompatibleObject if the provided PublicKey belongs to a different CryptoProvider instance.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_01823]
      -  MsgRecoveryPublicCtx::SetKey()
      -  shall return IncompatibleObject if the CryptoAlgId of the provided PublicKey is not compatible with the CryptoAlgId used to instantiate this context.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted 
   *  -  [SWS_CRYPT_02422]
      -  MsgRecoveryPublicCtx::DecodeAndVerify()
      -  shall return kInvalidInputSize, if the provided signature data is incomplete. Note: the configured context CryptoAlgId expects more data than provided.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_02422]
      -  MsgRecoveryPublicCtx::DecodeAndVerify()
      -  shall return kUninitializedContext, if MsgRecoveryPublicCtx::SetKey has not been called before.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_02422]
      -  MsgRecoveryPublicCtx::DecodeAndVerify()
      -  shall return  kAuthTagNotValid, if decoded message could not be verified.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted

