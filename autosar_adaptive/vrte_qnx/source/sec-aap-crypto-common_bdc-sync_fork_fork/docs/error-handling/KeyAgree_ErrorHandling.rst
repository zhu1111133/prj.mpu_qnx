KeyAgree
================

**Error Handling review for KeyAgree**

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
   *  -  [SWS_CRYPT_03312]
      -  KeyAgree::SetKey()
      -  shall return a kUsageViolation error, if the allowed usage flag kAllowKeyAgreement of the provided PrivateKey is not set.
      -  valid requirements - correct implementation
      -  missing implementation do to not coverage for all the errors from requirements
      -  Accepted
   *  -  [SWS_CRYPT_03312]
      -  KeyAgree::SetKey()
      -  shall return a kIncompatibleObject, if the provided PrivateKey belongs to a different CryptoProvider instance.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_03312]
      -  KeyAgree::SetKey()
      -  shall return a  kIncompatibleObject, if the CryptoAlgId of the provided PrivateKey is not compatible with the CryptoAlgId used to instantiate this context.
      -  valid requirements - missing implementation
      -  missing implementation; ErrorHandlerKeyAgreementPrivateCtx::ValidateSetKey() should call ValidateAlgId(). 
      -  Accepted
   *  -  [SWS_CRYPT_03301]
      -  KeyAgree::AgreeSeed()
      -  shall return a  kUninitializedContext, if KeyAgreementPrivateCtx::SetKey was not successfully called before.
      -  valid requirements - correct implementation
      -  missing implementation do to not coverage for all the errors from requirements
      -  Accepted
   *  -  [SWS_CRYPT_03301]
      -  KeyAgree::AgreeSeed()
      -  shall return a  kIncompatibleObject, if the provided PublicKey belongs to a different CryptoProvider instance.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_03301]
      -  KeyAgree::AgreeSeed()
      -  shall return a  kIncompatibleObject, if the CryptoAlgId of the provided PublicKey is not compatible with the CryptoAlgId used to instantiate this context.
      -  valid requirements - correct implementation
      -  missing implementation do to not coverage for all the errors from requirements
      -  Accepted
   *  -  [SWS_CRYPT_03302]
      -  KeyAgree::AgreeKey()
      -  shall return a  kUninitializedContext, if KeyAgreementPrivateCtx::SetKey was not successfully called before.
      -  valid requirements - correct implementation
      -  missing implementation do to not coverage for all the errors from requirements.
      -  Accepted
   *  -  [SWS_CRYPT_03302]
      -  KeyAgree::AgreeKey()
      -  shall return a  kIncompatibleObject, if the provided PublicKey belongs to a different CryptoProvider instance.
      -  valid requirements - missing implementation
      -  n/a
      -  Accepted
   *  -  [SWS_CRYPT_03302]
      -  KeyAgree::AgreeKey()
      -  shall return a  kIncompatibleObject, if the CryptoAlgId of the provided PublicKey is not compatible with the CryptoAlgId used to instantiate this context.
      -  valid requirements - correct implementation
      -  missing implementation do to not coverage for all the errors from requirements.
      -  Accepted
