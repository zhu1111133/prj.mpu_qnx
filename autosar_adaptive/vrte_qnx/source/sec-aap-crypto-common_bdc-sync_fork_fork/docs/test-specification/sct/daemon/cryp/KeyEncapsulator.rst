KeyEncapsulator
===============

.. test_spec:: SctDaemonCrypKeyEncapsulator
    :id: TS_SCT_DAEMON_CRYPT_KEY_ENCAPSULATOR
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the KeyAgreement interfaces.

| **<Common test steps>**
|  CTS1) Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key

| **<Configuration>**

| C1) Public Key

.. code-block::

   "30820122300d06092a864886f70d01010105000382010f003082010a0282010100e0b14b99cd61cd3db9c20766
   68841324fa3174f33ce66ffd514394d34178d29a49493276b6777233e7d46a3e68bc7ca7e899e901d54f6dee07
   49c3e48ddf68685867ee2ae66df88eb563f6db137a9f6b175a112e0eda8368e88e45efe1ce14bc6016d5263962
   7066af1872c72f60b9161c1d237eeb34b0f841b3f0896f9fe0e16b0f74352d101292cc464a7e7861bbeb86f6df
   6151cb265417c66c565ed8974bd8fc984d5ddfd4eb91a3d5234ce1b5467f3ade375f802ec07293f1236efa3068
   bc91b158551c875c5dc0a9d6fa321bf9421f08deac910e35c1c28549ee8eed8330cf70595ff70b94b49907e276
   98a9d911f7ac0706afcb1a4a39feb38b0a80490203010001"

| C2) Keying Data

.. code-block::

   823fa3ef1690aabf84b3b6d16d5d47e3

| C3) Salt

.. code-block::

   73616c7453414c5473616c7453414c5473616c7453414c5473616c7453414c5473616c74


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

**<SCT2_KeyEncapsulation>**

| **<Objective>**
| Verify a key encapsulation mechanism(KEM).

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
      -  Set CryptoTransform::kEncrypt into shm.offset and after that follow CTS1
      -
   *  -  [TS2]
      -  Set Ctx Key Id = 1 -> Hint : KeyHandleId = 1
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::KeyEncapsulateSetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS4]
      -  Set Ctx Key Id = 2 -> Hint : KeyHandleId = 2
      -
   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::KeyEncapsulateAddKeyingData
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS6]
      -  Set Key size = 3 -> Hint : KeySz_1 = 3
      -
   *  -  [TS7]
      -  Add a new kdf instance with Id = 1 into datastore
      -
   *  -  [TS8]
      -  Set kdf salt according to C3 hint :  Kdf.Get(kdfId)->SetSalt(C3.data(), C3.size());
      -
   *  -  [TS8]
      -  Set kdf AlgId = PBKDF2_SHA_224 :  Kdf.SetAlgId(PBKDF2_SHA_224);
      -
   *  -  [TS10]
      -  Set kdf iterations = 9 :  Kdf.Get(kdfId)->SetIterations(9);
      -
   *  -  [TS11]
      -  Set kdf keySize = 16 :  Kdf.Get(kdfId)->SetKeySize(16);
      -
   *  -  [TS12]
      -  Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid data -> hint if resourceId == 1 return C1, if resourceId == 2 return C2
      -
   *  -  [TS13]
      -  Set first 256 bytes of the output buffer to 0
      -
   *  -  [TS14]
      -  Call handleClientRequest() with ReqID::KeyEncapsulateWrapMaterial
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS15]
      -  Verify that the first 256 bytes of the output buffer are different than 0
      -  Bytes different than 0
