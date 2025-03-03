StreamCipher
============

.. test_spec:: SctDaemonCrypStreamCipher
    :id: TS_SCT_DAEMON_CRYPT_STREAM_CIPHER
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the StreamCipher interfaces.

| **<Common test steps>**
|  CTS1) Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key according to C1

| **<Configuration>**

| C1) Symmetric key

.. code-block::

   2b7e151628aed2a6abf7158809cf4f3c

| C2) IV

.. code-block::

   000102030405060708090a0b0c0d0e0f

| C3) Plain Text

.. code-block::

   f866ae4a8c37ce71c0e047ecdf0b6bd07f8b11adbd92f363ca245536a7cbe8242c8ded754f1b9d95a34bc91f1fc8be
   3a21086b28b27fc61c0c136b4c5acf8648bedbf48a98aca54e067845a4a7ed1bc3a52231a0f2ceb5bfd1b89f49996e
   9460b53a0aaff052ae45f04f02a3ffe04b1312c0aa3c03e589f422fb3855ec10d813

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
      -  Call handleClientRequest() with ReqID::INVALID_REQ_ID
      -  Return code == IPCReturnCode::DAEMON_UNKNOWN_REQ

**<SCT2_CtrEncrypt>**

| **<Objective>**
| Verify an Ecryption process using StreamCipher with AES_CTR.

| **<Summary>**
| Set a key, pass a block of data as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::AesCtrKeyEncrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS2]
      -  Copy to the input buffer(Hint -> inOut_1) the IV from C2 and set the size according to C2 -> Hint inOutSz_1 = C2.size()
      -
   *  -  [TS3]
      -  Follow CTS1
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::AesCtrKeyEncrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Copy to the input buffer(Hint -> inOut_1) the message from C3 and set the size according to C3 -> Hint inOutSz_1 = C3.size()
      -
   *  -  [TS6]
      -  Set first 256 bytes of the output buffer to 0 (hint shm.buffType.inOut_2)
      -
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::AesCtrEncrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS8]
      -  Verify that the first 256 bytes of the output buffer are different than 0
      -  Bytes are different than 0

**<SCT3_CtrDecrypt_Seed>**

| **<Objective>**
| Verify an Decryption process using StreamCipher with AES_CTR.

| **<Summary>**
| Set a key, pass a block of data as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::AesCtrKeyDecrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS2]
      -  Follow CTS1 -> add an EXPECT_CALL that wil repeatedly return a valid key according to C1
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::AesCtrSetSeedIV
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS4]
      -  Copy to the input buffer(Hint -> inOut_1) the message from C3 and set the size according to C3 -> Hint inOutSz_1 = C3.size()
      -
   *  -  [TS5]
      -  Set first 256 bytes of the output buffer to 0 (hint shm.buffType.inOut_2)
      -
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::AesCtrDecrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS7]
      -  Verify that the first 256 bytes of the output buffer are different than 0
      -  Bytes are different than 0
   *  -  [TS8]
      -  Set CryptoDataType.I64 = 9 -> Hint : shm.i64_1 = 9;
      -
   *  -  [TS9]
      -  Set CryptoDataType.flag_1 = true -> Hint : shm.flag_1 = true;
      -
   *  -  [TS10]
      -  Call handleClientRequest() with ReqID::AesCtrSeek
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT4_CbcEncrypt>**

| **<Objective>**
| Verify an Ecryption process using StreamCipher with AES_CBC.

| **<Summary>**
| Set a key, pass a block of data as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::AesCbcKeyEncrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS2]
      -  Copy to the input buffer(Hint -> inOut_1) the IV from C2 and set the size according to C2 -> Hint inOutSz_1 = C2.size()
      -
   *  -  [TS3]
      -  Follow CTS1
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::AesCbcSetIV
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Copy to the input buffer(Hint -> inOut_1) the message from C3 and set the size according to C3 -> Hint inOutSz_1 = C3.size()
      -
   *  -  [TS6]
      -  Set first 256 bytes of the output buffer to 0 (hint shm.buffType.inOut_2)
      -
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::AesCbcEncrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS8]
      -  Verify that the first 256 bytes of the output buffer are different than 0
      -  Bytes are different than 0

**<SCT5_CbcDecrypt_Seed>**

| **<Objective>**
| Verify an Decryption process using StreamCipher with AES_CBC.

| **<Summary>**
| Set a key, pass a block of data as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::AesCbcKeyDecrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS2]
      -  Follow CTS1 -> add an EXPECT_CALL that wil repeatedly return a valid key according to C1
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::AesCbcSetSeedIV
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS4]
      -  Copy to the input buffer(Hint -> inOut_1) the message from C3 and set the size according to C3 -> Hint inOutSz_1 = C3.size()
      -
   *  -  [TS5]
      -  Set first 256 bytes of the output buffer to 0 (hint shm.buffType.inOut_2)
      -
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::AesCbcSetSeedIV
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS7]
      -  Verify that the first 256 bytes of the output buffer are different than 0
      -  Bytes are different than 0
