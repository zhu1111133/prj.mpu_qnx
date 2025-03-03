SigEncode
==============

**Error Handling review for SigEncode**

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
   *  -  [SWS_CRYPT_01822]
      -  SigEncodePrivateCtx::SetKey()
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  not implemented: kIncompatibleObject errors, there's one implemented but it is wrong
   *  -  [SWS_CRYPT_02420]
      -  SigEncodePrivateCtx::SignAndEncode()
      -
      -  valid requirements - wrong implementation
      -  Accepted
      -  not implemented: kInvalidInputSize, kAuthTagNotValid
