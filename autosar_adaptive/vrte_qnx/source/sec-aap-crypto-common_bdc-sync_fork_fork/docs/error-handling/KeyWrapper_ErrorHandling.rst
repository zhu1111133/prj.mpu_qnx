SymmetricKeyWrapper
================

**Error Handling review for SymmetricKeyWrapperCtx**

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
   *  -  [SWS_CRYPT_02122]
      -  SymmetricKeyWrapperCtx::SetKey()
      -  shall return kIncompatibleObject if the provided PublicKey belongs to a different CryptoProvider instance.
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_02122]
      -  SymmetricKeyWrapperCtx::SetKey()
      -  shall return kUsageViolation error, if the provided transformation direction(kEncrypt or kDecrypt) does not match the AllowedUsageFlags (kAllowKeyExporting or kAllowKeyImporting) of the provided SymmetricKey
      -  valid requirements
      -  Wrong implementation
      -  kEncrypt ->  kAllowKeyExporting; kDecrypt -> kAllowKeyImporting        
   *  -  [SWS_CRYPT_02105]
      -  SymmetricKeyWrapperCtx::WrapKeyMaterial()
      -  shall return kInvalidInputSize error if the length of the provided RestrictedUseObject is unsupported by the algorithm specified during context creation
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_02105]
      -  SymmetricKeyWrapperCtx::WrapKeyMaterial()
      -  shall return kUninitializedContext error, if SetKey() was never called.
      -  valid requirements
      -  Correct implementation
      -  n/a
   *  -  [SWS_CRYPT_02105]
      -  SymmetricKeyWrapperCtx::WrapKeyMaterial()
      -  shall return kUsageViolation error, if the kAllowExport flag is not set in the AllowedUsageFlags of the provided RestrictedUseObject, or if the kAllowKeyExporting flag of the AllowedUsageFlags is not set for the SymmetricKey specified in the SetKey call.
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_02109]
      -  SymmetricKeyWrapperCtx::UnwrapKey()
      -  shall return kInvalidInputSize error, if the length of the provided ReadOnlyMemRegion is unsupported by the algorithm specified during context creation.
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_02109]
      -  SymmetricKeyWrapperCtx::UnwrapKey()
      -  shall return return a kUninitializedContext error, if SetKey() was never called.
      -  valid requirements
      -  Correct implementation
      -  Wrong order
   *  -  [SWS_CRYPT_02109]
      -  SymmetricKeyWrapperCtx::UnwrapKey()
      -  shall return kUsageViolation error if the kAllowKeyImporting flag of the AllowedUsageFlags is not set for the SymmetricKey specified in the SetKey call.
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_02109]
      -  SymmetricKeyWrapperCtx:::UnwrapSeed()
      -  shall return kInvalidInputSize error, if the length of the provided ReadOnlyMemRegion is unsupported by the algorithm specified during context creation.
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_02109]
      -  SymmetricKeyWrapperCtx:::UnwrapSeed()
      -  shall return return a kUninitializedContext error, if SetKey() was never called.
      -  valid requirements
      -  Correct implementation
      -  Wrong order
   *  -  [SWS_CRYPT_02109]
      -  SymmetricKeyWrapperCtx:::UnwrapSeed()
      -  shall return kUsageViolation error if the kAllowKeyImporting flag of the AllowedUsageFlags is not set for the SymmetricKey specified in the SetKey call.
      -  valid requirements
      -  Missing implementation
      -  n/a                     
