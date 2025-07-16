BlockCipher
===================

**Error Handling review for BlockCipher**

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
   *  -  [SWS_CRYPT_01502]
      -  SymmetricBlockCipherCtx::SetKey()
      -  shall return a kIncompatibleObject error if the provided SymmetricKey belongs to a different CryptoProvider instance has already been called
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01502]
      -  SymmetricBlockCipherCtx::SetKey()
      -  shall return a kUsageViolation error if the provided transformation direction (CryptoTransform::kEncrypt or CryptoTransform::kDecrypt) does not match the AllowedUsageFlags (kAllowDataEncryption or kAllowDataDecryption) of the provided SymmetricKey
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01508]
      -  SymmetricBlockCipherCtx::GetTransformation()
      -  shall return a kUninitializedContext error if SymmetricBlockCipherCtx::SetKey was never called
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01503]
      -  SymmetricBlockCipherCtx::ProcessBlock()
      -  shall return a CryptoErrorDomain::kUninitializedContext error if SymmetricBlockCipherCtx::SetKey() was never called
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
   *  -  [SWS_CRYPT_01503]
      -  SymmetricBlockCipherCtx::ProcessBlock()
      -  shall return a kInvalidInputSize error if the size of the input buffer is not equal to the block-size
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01504]
      -  SymmetricBlockCipherCtx::ProcessBlocks()
      -  shall return a kUninitializedContext error if SymmetricBlockCipherCtx::SetKey was never called
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7
   *  -  [SWS_CRYPT_01504]
      -  SymmetricBlockCipherCtx::ProcessBlocks()
      -  shall return a kInvalidInputSize error if the size of the input buffer is not a multiple of the block-size
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
