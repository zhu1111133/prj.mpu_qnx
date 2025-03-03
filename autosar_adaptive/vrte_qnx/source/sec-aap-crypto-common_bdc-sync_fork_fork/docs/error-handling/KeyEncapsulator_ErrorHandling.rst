KeyEncapsulator
================

**Error Handling review for KeyEncapsulator**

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
   *  -  [SWS_CRYPT_03000]
      -  KeyEncapsulatorPublicCtx::AddKeyingData()
      -  shall return kUsageViolation, if the allowed usage flag kAllowExport of the provided RestrictedUseObject is not set.
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_03000]
      -  KeyEncapsulatorPublicCtx::AddKeyingData()
      -  shall return IncompatibleObject, if the provided RestrictedUseObject belongs to a different CryptoProvider instance.
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_03000]
      -  KeyEncapsulatorPublicCtx::AddKeyingData()
      -  shall return kInvalidInputSize, if the size of the provided RestrictedUseObject is not supported by the configured CryptoAlgId of this context
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_03002]
      -  KeyEncapsulatorPublicCtx::Encapsulate()
      -  shall return UninitializedContext, if SetKey() and AddKeyingData() have not been called successfully before.
      -  valid requirements
      -  Wrong implementation
      -  Currently the check is applied only for SetKey()
   *  -  [SWS_CRYPT_03002]
      -  KeyEncapsulatorPublicCtx::Encapsulate()
      -  shall return  kInvalidArgument, if the provided KeyDerivationFunctionCtx or CryptoAlgId are incompatible with the configured CryptoAlgId of this context.
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_03006]
      -  KeyEncapsulatorPublicCtx::SetKey()
      -  shall return kUsageViolation, if the allowed usage flag kAllowKeyExporting of the provided PublicKey is not set.
      -  valid requirements
      -  Wrong implementation
      -  Error is checked in wrong order
   *  -  [SWS_CRYPT_03006]
      -  KeyEncapsulatorPublicCtx::SetKey()
      -  shall return kIncompatibleObject if the provided PublicKey belongs to a different CryptoProvider instance.
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_03006]
      -  KeyEncapsulatorPublicCtx::SetKey()
      -  shall return IncompatibleObject if the CryptoAlgId of the provided PublicKey is not compatible with the CryptoAlgId used to instantiate this context
      -  valid requirements
      -  Missing implementation
      -  n/a                
