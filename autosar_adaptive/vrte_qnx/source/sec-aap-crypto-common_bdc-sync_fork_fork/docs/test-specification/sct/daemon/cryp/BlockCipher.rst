BlockCipher
===========

.. test_spec:: SctDaemonCrypBlockCipher
    :id: TS_SCT_DAEMON_CRYPT_BLOCK_CIPHER
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the BlockCipher interfaces.

| **<Common test steps>**
|  CTS1) Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key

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

**<SCT2_EncryptBlock>**

| **<Objective>**
| Verify single block encryption.

| **<Summary>**
| Set a key, pass a single block as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set CryptoTransform::kEncrypt into shm.offset
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::AesEcbKeyEncrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy block to input buffer and set first 16 bytes of the output buffer to 0
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::AesEcbEncryptBlock
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Verify that the first 16 bytes of the output buffer are different than 0
      -  Bytes different than 0

**<SCT3_DecryptBlock>**

| **<Objective>**
| Verify single block decryption.

| **<Summary>**
| Set a key, pass a single block as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set CryptoTransform::kDecrypt into shm.offset
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::AesEcbKeyDecrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy block to input buffer and set first 16 bytes of the output buffer to 0
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::AesEcbDecryptBlock
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Verify that the first 16 bytes of the output buffer are different than 0
      -  Bytes different than 0

**<SCT4_EncryptBlocks>**

| **<Objective>**
| Verify multiple block encryption.

| **<Summary>**
| Set a key, pass multiple blocks as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set CryptoTransform::kEncrypt into shm.offset
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::AesEcbKeyEncrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy multiple blocks to input buffer and set first 16*numBlocks bytes of the output buffer to 0
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::AesEcbEncrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Verify that the first 16*numBlocks bytes of the output buffer are different than 0
      -  Bytes different than 0

**<SCT5_DecryptBlocks>**

| **<Objective>**
| Verify multiple block decryption.

| **<Summary>**
| Set a key, pass multiple blocks as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set CryptoTransform::kDecrypt into shm.offset
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::AesEcbKeyDecrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy multiple blocks to input buffer and set first 16*numBlocks bytes of the output buffer to 0
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::AesEcbDecrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Verify that the first 16*numBlocks bytes of the output buffer are different than 0
      -  Bytes different than 0
