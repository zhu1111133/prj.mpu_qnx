KeyDeriveFunc
================

**Error Handling review for KeyDerivationFunction**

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
   *  -  [SWS_CRYPT_00608]
      -  KeyDerivationFunctionCtx::AddSalt()
      -  shall return a kInvalidInputSize error if the size of the provided salt is not supported by the CryptoAlgId used to instantiate this context
      -  valid requirements - wrong implementation
      -  Accepted
      -  The current implementation returns kInvalidArgument instead of KInvalidInputSize if the provided salt is empty, besides that there are handled more errors than are specified in chapter 7
   *  -  [SWS_CRYPT_00609]
      -  KeyDerivationFunctionCtx::AddSecretSalt()
      -  shall return a kInvalidInputSize error if the size of the provided secret salt is not supported by the CryptoAlgId used to instantiate this context
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_00611]
      -  KeyDerivationFunctionCtx::DeriveKey(), KeyDerivationFunctionCtx::DeriveSeed()
      -  shall return kUninitializedContext if the configured key derivation algorithm requires more context configuration than provided
      -  valid requirements - correct implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_40944]
      -  KeyDerivationFunctionCtx::SetSourceKeyMaterial()
      -  shall return  kUsageViolation error if the allowed usage flagkAllowKdfMaterial of the provided RestrictedUseObject is not set
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
   *  -  [SWS_CRYPT_40944]
      -  KeyDerivationFunctionCtx::SetSourceKeyMaterial()
      -  shall return a IncompatibleObject error if the provided RestrictedUseObject belongs to a different CryptoProvider instance
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_40944]
      -  KeyDerivationFunctionCtx::SetSourceKeyMaterial()
      -  shall return a BruteForceRisk error if the provided source material is below a implementation defined size
      -  valid requirements - missing implementation
      -  Accepted
      -  More information is needed in order to handle this error
   *  -  [SWS_CRYPT_40945]
      -  KeyDerivationFunctionCtx::Init()
      -  shall return a UsageViolation error if a RestrictedUseObject has been provided as source key material and its allowed usage flags are more restrictive than the allowed usage flags provided by this interface
      -  valid requirements - wrong implementation
      -  Accepted
      -  Should we check if SetSourceKeyMaterial() was called before and if it was not called, do we need to throw an error? In case an error it is needed, which one it should be? Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
   *  -  [SWS_CRYPT_40945]
      -  KeyDerivationFunctionCtx::Init()
      -  shall return a IncompatibleArguments error if the provided targetAlgId is incompatible with the size of the key material derived by the configured key derivation algorithm
      -  valid requirements - missing implementation
      -  Accepted
      -  More information is needed in order to handle this error
