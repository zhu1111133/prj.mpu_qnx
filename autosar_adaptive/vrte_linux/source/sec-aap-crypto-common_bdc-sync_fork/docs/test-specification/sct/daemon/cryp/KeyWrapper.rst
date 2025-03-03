KeyWrapper
==========

.. test_spec:: SctDaemonCrypKeyWrapper
    :id: TS_SCT_DAEMON_CRYPT_KEY_WRAPPER
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the KeyWrapper interfaces.

| **<Configuration>**
| C1) Key Encryption Key

.. code-block::

   000102030405060708090A0B0C0D0E0F

| C2) Symmetric Key to wrap

.. code-block::

   00112233445566778899AABBCCDDEEFF

| C3) Wrap key

.. code-block::

   1FA68B0A8112B447AEF34BD8FB5A7B829D3E862371D2CFE5

**<SCT1_UnsupportedRequest>**

| **<Objective>**
| Verify if unsupported request is handled properly.

| **<Summary>**
| Pass a unsupported request.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::GmacSetKey
      -  Return code == IPCReturnCode::DAEMON_UNKNOWN_REQ

**<SCT2_Wrap>**

| **<Objective>**
| Verify key wrapping.

| **<Summary>**
| Wrap a key and verify if the output is as expected.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::KeyWrapSetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS2]
      -  Add EXPECT_CALL to return C1 and C2 when ks.GetCryptoObjectData is called for kek and key
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::KeyWrapAes
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS4]
      -  Check if shm output buffer is equal to C3
      -  Equal bytes

**<SCT3_Unwrap>**

| **<Objective>**
| Verify key and seed unwrapping.

| **<Summary>**
| Unwrap a key and a seed and verify if the output is as expected.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::KeyWrapSetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS2]
      -  Add EXPECT_CALL to return C1 when ks.GetCryptoObjectData is called
      -
   *  -  [TS3]
      -  Copy C3 to shm input buffer
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::KeyUnwrapAes
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS5]
      -  Check if shm output buffer is equal to C2
      -  Equal bytes
   *  -  [TS6]
      -  Repeat TS4 with ReqID::KeyUnwrapAesSeed
      -
   *  -  [TS7]
      -  Repeat TS5
      -
