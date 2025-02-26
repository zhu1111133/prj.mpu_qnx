KeyDecapsulator
================

**Error Handling review for KeyDecapsulator**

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
   *  -  [SWS_CRYPT_03003]
      -  KeyDecapsulatorPrivateCtx::DecapsulateKey()
      -  shall return kUninitializedContext,  if KeyDecapsulatorPrivateCtx::SetKey has not been called successfully before.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_03003]
      -  KeyDecapsulatorPrivateCtx::DecapsulateKey()
      -  shall return kInvalidArgument, if the provided KeyDerivationFunctionCtx or CryptoAlgId are incompatible with the configured CryptoAlgId of this context.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_03003]
      -  KeyDecapsulatorPrivateCtx::DecapsulateKey()
      -  shall return kInvalidInputSize, if the size of the provided ReadOnlyMemRegion is not supported by the configured CryptoAlgId of this context.
      -  valid requirements - wrong implementation
      -  Wrong implementation because of how we check the size of the corresponding configured CryptoAlgId of the context. 
      -  Accepted
   *  -  [SWS_CRYPT_03004]
      -  KeyDecapsulatorPrivateCtx::DecapsulateSeed()
      -  shall return kUninitializedContext, if KeyDecapsulatorPrivateCtx::SetKey has not been called successfully before.
      -  valid requirements - correct implementation
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
      -  Accepted
   *  -  [SWS_CRYPT_03004]
      -  KeyDecapsulatorPrivateCtx::DecapsulateSeed()
      -  shall return  kInvalidInputSize, if the size of the provided ReadOnlyMemRegion is not supported by the configured CryptoAlgId of this context.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_03005]
      -  KeyDecapsulatorPrivateCtx::SetKey()
      -  shall return kUsageViolation, if the allowed usage flag kAllowKeyImporting of the provided PrivateKey is not set.
      -  valid requirements - wrong implementation
      -  Error is checked in wrong order
      -  Accepted
   *  -  [SWS_CRYPT_03005]
      -  KeyDecapsulatorPrivateCtx::SetKey()
      -  shall return kIncompatibleObject if the provided PrivateKey belongs to a different CryptoProvider instance.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_03005]
      -  KeyDecapsulatorPrivateCtx::SetKey()
      -  shall return IncompatibleObject if the CryptoAlgId of the provided PrivateKey is not compatible with the CryptoAlgId used to instantiate this context.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
