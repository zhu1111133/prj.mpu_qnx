EncryptorPublic
===============

.. test_spec:: SctDaemonCrypEncryptorPublic
    :id: TS_SCT_DAEMON_CRYPT_ENCRYPTOR_PUBLIC
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the EncryptorPublic interfaces.

| **Configuration**
|  C1) public key

.. code-block::

   30820122300d06092a864886f70d01010105000382010f003082010a0282010100e0b14b99cd61cd3db9c2076668841324fa3174f33ce66ffd514394d34178d29a49493276b6777233e7d46a3e68bc7ca7e899e901d54f6dee0749c3e48ddf68685867ee2ae66df88eb563f6db137a9f6b175a112e0eda8368e88e45efe1ce14bc6016d52639627066af1872c72f60b9161c1d237eeb34b0f841b3f0896f9fe0e16b0f74352d101292cc464a7e7861bbeb86f6df6151cb265417c66c565ed8974bd8fc984d5ddfd4eb91a3d5234ce1b5467f3ade375f802ec07293f1236efa3068bc91b158551c875c5dc0a9d6fa321bf9421f08deac910e35c1c28549ee8eed8330cf70595ff70b94b49907e27698a9d911f7ac0706afcb1a4a39feb38b0a80490203010001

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

**<SCT2_SetKeyAndEncrypt>**

| **<Objective>**
| Verify encryption with padding.

| **<Summary>**
| Set a key, encrypt with padding some input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Add EXPECT_CALL for ksp.GetCryptoObjectData to return the key from C1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::RsaEncryptSetPublicKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Set padding flag to true and input size to 256 in shared memory and set first 256 bytes of the output buffer to 0
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::RsaEncryptor
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Verify that the size of the output buffer is 256 and that the first 256 bytes are different than 0
      -  Bytes different than 0
