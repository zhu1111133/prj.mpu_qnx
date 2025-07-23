AuthCipher
================

**Error Handling review for AuthCipher**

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
   *  -  [SWS_CRYPT_01800]
      -  AuthCipherCtx::UpdateAssociatedData(ReadOnlyMemRegion)
      -  shall return a kInvalidUsageOrder error if ProcessConfidentialData has already been called
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to handling more errors that were specified in chapter 7
   *  -  [SWS_CRYPT_01800]
      -  AuthCipherCtx::UpdateAssociatedData(RestrictedUseObject)
      -  shall return a kInvalidUsageOrder error if ProcessConfidentialData has already been called
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to handling more errors that were specified in chapter 7
   *  -  [SWS_CRYPT_01800]
      -  AuthCipherCtx::UpdateAssociatedData(unit8_t)
      -  shall return a kInvalidUsageOrder error if ProcessConfidentialData has already been called
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to handling more errors that were specified in chapter 7
   *  -  [SWS_CRYPT_01805]
      -  AuthCipherCtx::ProcessConfidentialData()
      -  shall return a kAuthTagNotValid error if the calculated MAC does not match the provided expectedTag
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to handling more errors that were specified in chapter 7
   *  -  [SWS_CRYPT_01807]
      -  AuthCipherCtx::SetKey()
      -  shall return a kUsageViolation error if kAllowDataEncryption is not set and the transformation direction is CryptoTransform::kEncrypt
      -  valid requirements - wrong implementation
      -  Accepted
      -  SWS doesn't specify what should happen when SetKey is called with a crypto transform other than kEncrypt or kDecrypt.  In our implementation, it is possible to call SetKey(key, kWrap) and if the key has kAllowKeyExporting set, no error will happen.
   *  -  [SWS_CRYPT_01807]
      -  AuthCipherCtx::SetKey()
      -  shall return a kUsageViolation error if kAllowDataDecryption is not set and the transformation direction is CryptoTransform::kDecrypt
      -  valid requirements - wrong implementation
      -  Accepted
      -  SWS doesn't specify what should happen when SetKey is called with a crypto transform other than kEncrypt or kDecrypt.  In our implementation, it is possible to call SetKey(key, kWrap) and if the key has kAllowKeyExporting set, no error will happen.
   *  -  [SWS_CRYPT_01808]
      -  AuthCipherCtx::Start(SecretSeed), AuthCipher::Start(ReadOnlyMemRegion)
      -  shall return a kUninitializedContext error if AuthCipherCtx::SetKey() has not been called before
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
   *  -  [SWS_CRYPT_01808]
      -  AuthCipherCtx::Start(SecretSeed), AuthCipher::Start(ReadOnlyMemRegion)
      -  shall return  a kInvalidInputSize error if the provided data is insufficient
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01808]
      -  AuthCipherCtx::Start(SecretSeed), AuthCipher::Start(ReadOnlyMemRegion)
      -  shall return a kUnsupported error if the AlgId specified does not support an IV or a Nonce
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01808]
      -  AuthCipherCtx::Start(SecretSeed)
      -  shall return a kUsageViolation error if a SecretSeed instance has been provided as the IV or Nonce and its allowed usage flags (kAllowDataEncryption or kAllowDataDecryption) do not match the transformation direction set by the AuthCipherCtx::SetKey() function kEncrypt or kDecrypt
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
