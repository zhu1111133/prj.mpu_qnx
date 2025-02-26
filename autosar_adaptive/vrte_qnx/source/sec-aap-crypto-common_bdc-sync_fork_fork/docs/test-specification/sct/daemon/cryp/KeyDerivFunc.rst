KeyDerivFunc
============

.. test_spec:: SctDaemonCrypKeyDerivFunc
    :id: TS_SCT_DAEMON_CRYPT_KEY_DERIV_FUNC
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the KeyDerivFunc interfaces.

| **<Common test steps>**
|  CTS1) Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid source key material

| **<Configuration>**

| C1) Symmetric Key

.. code-block::

   50617353578f726450432353553f524470617373776f7264

| C2) Salt

.. code-block::

   73313c7453414c9473611c7453414c5473616c7453414c54a3f16c7453414cd473316c74

| C3) Iteration

.. code-block::

   uint32_t Iterations = 4096;

| C4) AlgId

.. code-block::

   SHA_384

| C5) AlgId

.. code-block::

   AES-128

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

**<SCT2_KeyDerivation>**

| **<Objective>**
| Verify a Key Derivation.

| **<Summary>**
| Set a source key material, and derive a SymmetricKey.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Follow CTS1 according to C1 (EXPECT_CALL will return C1)
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KDFSetSourceKeyMaterial
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Set algId = C5 hint : (mShmObj->Id_1)
      -
   *  -  [TS4]
      -  Set keySize = AES_MAX_KEY_SIZE hint : (mShmObj->KeySz_1)
      -
   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::KDFInit
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS6]
      -  Copy block to input buffer the salt from C2 hint : shm.buffType.inOut_1 = salt
      -
   *  -  [TS7]
      -  Set saltSize = C2.Size() hint : (mShmObj->buffType.inOutSz_1)
      -
   *  -  [TS8]
      -  Call handleClientRequest() with ReqID::KDFAddSalt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS9]
      -  Set iteration = C3 hint : (ipc::CryptoDataType.iteration = C3)
      -
   *  -  [TS10]
      -  Call handleClientRequest() with ReqID::KDFConfigIterations
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS11]
      -  Set algId = 1 hint : (ipc::CryptoDataType.algId = 1)
      -
   *  -  [TS12]
      -  Set dataWrapper algId = C4 hint : (kdfDataWrap->SetAlgId(C4))
      -
   *  -  [TS13]
      -  Call handleClientRequest() with ReqID::KDFDerive
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT3_SeedDerivation>**

| **<Objective>**
| Verify a Key Derivation.

| **<Summary>**
| Set a source key material, and derive a SecretSeed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::KDFSetSourceKeyMaterial
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS2]
      -  Set algId = C5 hint : (mShmObj->Id_1)
      -
   *  -  [TS3]
      -  Set keySize = AES_MAX_KEY_SIZE hint : (mShmObj->KeySz_1)
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::KDFInit
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Follow CTS1 according to C2 (EXPECT_CALL will return C2)
      -
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::KDFAddSecretSalt
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS7]
      -  Set iteration = C3 hint : (ipc::CryptoDataType.iteration = C3)
      -
   *  -  [TS8]
      -  Call handleClientRequest() with ReqID::KDFConfigIterations
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS9]
      -  Set algId = 1 hint : (ipc::CryptoDataType.algId = 1)
      -
   *  -  [TS10]
      -  Set dataWrapper algId = C4 hint : (kdfDataWrap->SetAlgId(C4))
      -
   *  -  [TS11]
      -  Call handleClientRequest() with ReqID::KDFDerive
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
