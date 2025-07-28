RandomGeneratorCtx
================

**Error Handling review for RandomGeneratorCtx**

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
   *  -  [SWS_CRYPT_00507]
      -  RandomGeneratorCtx::Generate()
      -  shall return kBusyResource when Generate() of a global-state RandomGeneratorCtx cannot be served with the requested number of random bytes
      -  valid requirements
      -  Correct implementation
      -  n/a
   *  -  [SWS_CRYPT_00508]
      -  RandomGeneratorCtx::Generate()
      -  shall return kUninitializedContext when Generate() of a local-state RandomGeneratorCtx cannot be served with the requested number of random bytes
      -  valid requirements
      -  Correct implementation
      -  n/a       