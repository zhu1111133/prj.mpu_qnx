StreamCipher
================

**Error Handling review for StreamCipher**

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
   *  -  [SWS_CRYPT_01659]
      -  StreamCipher::SetKey()
      -  shall return a kIncompatibleObject error if the provided SymmetricKey belongs to a different CryptoProvider instance
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_01659]
      -  StreamCipher::SetKey()
      -  shall return kUsageViolation error if the provided transformation direction (kEncrypt or kDecrypt) does not match the AllowedUsageFlags (kAllowDataEncryption or kAllowDataDecryption) of the provided SymmetricKey.
      -  valid requirements
      -  Wrong implementation
      -  n/a
   *  -  [SWS_CRYPT_01660]
      -  StreamCipher::GetTransformation()
      -  shall return kUninitializedContext error if StreamCipherCtx::SetKey was never called
      -  valid requirements
      -  Correct implementation
      -  n/a
   *  -  [SWS_CRYPT_01653]
      -  StreamCipher::Seek()
      -  shall return kUnsupported error, if this context does not support seeking.
      -  valid requirements
      -  Correct implementation
      -  n/a
   *  -  [SWS_CRYPT_01653]
      -  StreamCipher::Seek()
      -  shall return kProcessingNotStarted error if processing was not started by successfully calling Start or has already been terminated by successfully calling FinishBytes.
      -  valid requirements
      -  Wrong implementation
      -  Only Start() is checked.
   *  -  [SWS_CRYPT_01653]
      -  StreamCipher::Seek()
      -  shall return kBelowBoundary error, if the absolute seek position is negative
      -  valid requirements
      -  Correct implementation
      -  n/a
   *  -  [SWS_CRYPT_01653]
      -  StreamCipher::Seek()
      -  shall return kInvalidArgument error, if the interface StreamCipherCtx::IsBytewiseMode returns FALSE and the offset is not aligned on the block boundary
      -  valid requirements
      -  Wrong implementation
      -  n/a
   *  -  [SWS_CRYPT_01654]
      -  StreamCipher::Start()
      -  shall return kUninitializedContext error if SetKey was never called on this context
      -  valid requirements
      -  Correct implementation
      -  n/a
   *  -  [SWS_CRYPT_01654]
      -  StreamCipher::Start()
      -  shall return kInvalidInputSize error, if not enough initialization data has been provided
      -  valid requirements
      -  Correct implementation 
      -  The subsequent calls to validate this error might not be implemented
   *  -  [SWS_CRYPT_01654]
      -  StreamCipher::Start()
      -  shall return kUnsupported error, if the algorithm selected during context creation does not support initialization but initialization data has been provided nonetheless
      -  valid requirements
      -  Correct implementation
      -  The subsequent calls to validate this error might not be implemented
   *  -  [SWS_CRYPT_01654]
      -  StreamCipher::Start()
      -  shall return kUsageViolation error, if the transformation direction provided by a call to StreamCipherCtx::SetKey (kEncrypt or kDecrypt) does not match the AllowedUsageFlags (kAllowDataEncryption or kAllowDataDecryption) of the provided SecretSeed
      -  valid requirements
      -  Wrong implementation
      -  n/a
   *  -  [SWS_CRYPT_01655]
      -  StreamCipher::ProcessBlocks()
      -  shall return kInvalidUsageOrder error, if this interface is called after StreamCipherCtx::ProcessBytes has been called
      -  valid requirements
      -  Missing implementation
      -  n/a
   *  -  [SWS_CRYPT_01655]
      -  StreamCipher::ProcessBlocks()
      -  shall return kInvalidInputSize error, if the size of the input buffer is not a multiple of the block-size.
      -  valid requirements
      -  Correct implementation
      -  n/a
   *  -  [SWS_CRYPT_01655]
      -  StreamCipher::ProcessBlocks()
      -  shall return kProcessingNotStarted error, if processing was not started by successfully calling Start or has already been terminated by successfully calling FinishBytes.
      -  valid requirements
      -  Wrong implementation
      -  Only Start is checked.
   *  -  [SWS_CRYPT_01656]
      -  StreamCipher::ProcessByets()
      -  shall return kProcessingNotStarted error, if processing was not started by successfully calling Start or has already been terminated by successfully calling FinishBytes.
      -  valid requirements
      -  Wrong implementation
      -  n/a
   *  -  [SWS_CRYPT_01657]
      -  StreamCipher::FinishBytes()
      -  shall return kProcessingNotStarted error, if processing was not started by successfully calling Start or has already been terminated by successfully calling FinishBytes.
      -  valid requirements
      -  Wrong implementation
      -  n/a                                                               