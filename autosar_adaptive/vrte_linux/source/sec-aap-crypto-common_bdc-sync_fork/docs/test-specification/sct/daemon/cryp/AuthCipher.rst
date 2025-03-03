AuthCipher
===========

.. test_spec:: SctDaemonCrypAuthCipher
    :id: TS_SCT_DAEMON_CRYPT_AUTH_CIPHER
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the AuthCipher interfaces.

| **<Common test steps>**
|  CTS1) Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key

| **<Configuration>**

| C1) Symmetric key

.. code-block::

   feffe9928665731c6d6a8f9467308308

| C2) IV

.. code-block::

   cafebabefacedbaddecaf888

| C3) Asocciated Data With Key Data

.. code-block::

   3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b1cd7f598ece23881b00e3ed0306887b0c785e27e8ad3f8223207104725dd4

| C4) Asocciated Wihtout Key Data

.. code-block::

   3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b1cd7f598ece23881b00e3ed030688

| C5) Asocciated Key Data

.. code-block::

   7b0c785e27e8ad3f8223207104725dd4

| C6) Tag

.. code-block::

   64c0232904af398a5b67c10b53a5024d

| C7) PlainText

.. code-block::

   d9313225f88406e5a55909c5f5269a86a7a9531534f7da2e4c303d8a318a721c3c0c95956809532fcf0e2449a6b525b16aedf5aa0de657ba637b391aafd255

| C8) CipherText

.. code-block::

   42831ec2217774244b7221b784d0d49ce3aa212f2c02a4e035c17e2329aca12e21d514b25466931c7d8f6a5aac84aa051ba30b396a0aac973d58e091473f5985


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

**<SCT2_AuthenticatedDataEncryption>**

| **<Objective>**
| Verify an Authenticated Data Encryption.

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
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy to the input buffer(Hint -> inOut_1) the IV from C2 and set the size according to C2 -> Hint inOutSz_1 = C2.size()
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::Start
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Copy to the input buffer(Hint -> inOut_1) the AssociatedData from C4 and set the size according to C4 -> Hint inOutSz_1 = C4.size()
      -
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::Update
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Use EXPECT_CALL for ksp.GetCryptoObjectData to return valid AssociatedKeyData according to C5
      -
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::UpdateWithRestrictedObj
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS8]
      -  Copy to the input buffer(Hint -> inOut_1) the PlainText from C7 and set the size according to C7 -> Hint inOutSz_1 = C7.size()
      -
   *  -  [TS9]
      -  Call handleClientRequest() with ReqID::Encrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS10]
      -  Verify if the plaintext from the output buffer matches the plain text from C7
      -  Plain text from the output buffer must be equal with C7
   *  -  [TS11]
      -  Call handleClientRequest() with ReqID::GetDigest
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS12]
      -  Verify if the digest from the output buffer matches the tag from C6
      -  Digest from the output buffer must be equal with C6
   *  -  [TS13]
      -  Copy to the output buffer(Hint -> inOut_1) the AuthTag from C6 and set the size according to C6 -> Hint inOutSz_2 = C6.size()
      -
   *  -  [TS14]
      -  Call handleClientRequest() with ReqID::Compare
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoErro
   *  -  [TS15]
      -  Verify if flag_1 from the shared memory is set to true
      -  mShmObj->flag_1 must be set to TRUE

**<SCT3_AuthenticatedDataDecryption>**

| **<Objective>**
| Verify an Authenticated Data Decryption.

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
      -  Set CryptoTransform::kDecrypt into shm.offset and after that follow CTS1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy to the input buffer(Hint -> inOut_1) the IV from C2 and set the size according to C2 -> Hint inOutSz_1 = C2.size()
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::Start
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Copy to the input buffer(Hint -> inOut_1) the AssociatedData from C3 and set the size according to C3 -> Hint inOutSz_1 = C3.size()
      -
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::Update
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS7]
      -  Copy to the input buffer(Hint -> inOut_1) the CipherText from C8 and set the size according to C8 -> Hint inOutSz_1 = C8.size()
      -
   *  -  [TS8]
      -  Copy to the output buffer(Hint -> inOut_2) the AuthTag from C6 and set the size according to C6 -> Hint inOutSz_1 = C6.size()
      -
   *  -  [TS9]
      -  Call handleClientRequest() with ReqID::Decrypt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS10]
      -  Verify if the plaintext from the output buffer matches the plain text from C7
      -  Plain text from the output buffer must be equal with C7
