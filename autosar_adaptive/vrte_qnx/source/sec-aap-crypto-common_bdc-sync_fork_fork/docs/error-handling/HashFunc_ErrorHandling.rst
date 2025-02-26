HashFunc
===================

**Error Handling review for HashFunction**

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
   *  -  [SWS_CRYPT_00902]
      -  HashFunctionCtx::Start()
      -  shall return a  kInvalidInputSize error if the size of the provided IV is not supported by the configured context AlgId
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_00902]
      -  HashFunctionCtx::Start()
      -  shall return a kUnsupported error if the configured context AlgId does not support an IV
      -  valid requirements - wrong implementation
      -  Accepted
      -  We should check if AlgId supports or not an IV. The current implementation checks only if IV it`s empty and if it`s not we generate kUnsupported error. (VALID ONLY FOR SHA)
   *  -  [SWS_CRYPT_00902]
      -  HashFunctionCtx::Start()
      -  a kMissingArgument error if the configured context AlgId expected an IV but none was provided
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_00909]
      -  HashFunctionCtx::Update()
      -  shall return a kProcessingNotStarted error if Start has not been called before
      -  valid requirements - correct implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_00906]
      -  HashFunctionCtx::Finish()
      -  shall return a kProcessingNotStarted error if Start has not been successfully called before
      -  valid requirements - correct implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_00906]
      -  HashFunctionCtx::Finish()
      -  shall return kInvalidUsageOrder error if Update has not been called successfully after the last call to Start
      -  valid requirements - correct implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_00919]
      -  HashFunctionCtx::GetDigest()
      -  shall return a kProcessingNotStarted error if HashFunctionCtx::Finish() has not been called for the current hash value calculation
      -  valid requirements - correct implementation
      -  Accepted
      -  n/a
