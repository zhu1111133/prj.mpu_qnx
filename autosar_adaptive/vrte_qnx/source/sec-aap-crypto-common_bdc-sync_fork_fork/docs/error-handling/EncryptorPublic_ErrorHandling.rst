EncryptorPublic
================

**Error Handling review for EncryptorPublic**

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25 25
   :stub-columns: 1
   
   *  -  SWS ID
      -  API
      -  DESCRIPTION
      -  REQUEST STATUS
      -  STATUS
   *  -  [SWS_CRYPT_02701]
      -  CryptoProvider::CreateEncryptorPublicCtx()
      -  shall return  kUnknownIdentifier, if the provided CryptoAlgId is not supported.
      -  valid requirements - correct implementation
      -  Accepted
   *  -  [SWS_CRYPT_02701]
      -  CryptoProvider::CreateEncryptorPublicCtx()
      -  shall return  kInvalidArgument, if the provided CryptoAlgId is supported but does not refer assymetric encryption hashing.
      -  valid requirements - correct implementation
      -  Accepted
   *  -  [SWS_CRYPT_02702]
      -  EncryptorPublic::SetKey()
      -  shall return a kUsageViolation error, if the allowed-usage flags of the key parameter provided, kAllowDataEncryption, is not set.
      -  valid requirements - correct implementation
      -  Accepted
   *  -  [SWS_CRYPT_02726]
      -  EncryptorPublic::ProcessBlock()
      -  shall return a kUninitializedContext error, , if SetKey was not called before.
      -  valid requirements - correct implementation
      -  Accepted
   *  -  [SWS_CRYPT_02726]
      -  EncryptorPublic::ProcessBlock()
      -  shall return a kInvalidInputSize error, if suppressPadding is set to TRUE and the user provided insufficient data.
      -  valid requirements - wrong implementation (it is tested only when data size is 0).
      -  Accepted
