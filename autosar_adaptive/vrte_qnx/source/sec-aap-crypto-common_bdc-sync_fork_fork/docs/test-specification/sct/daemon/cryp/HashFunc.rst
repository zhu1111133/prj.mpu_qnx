HashFunc
========

.. test_spec:: SctDaemonCrypHashFunc
    :id: TS_SCT_DAEMON_CRYPT_HASH_FUNC
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the HashFunc interfaces.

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

**<SCT2_FullUsecase>**

| **<Objective>**
| Verify full usecase for hashing.

| **<Summary>**
| Call Start, Update, Finish, GetDigest and Compare.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set SHA-1 in algId field and also set the input buffer size(e.g. 64) in shared memory
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::HashInit
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Set SHA-1 in algId field in shared memory and add EXPECT_CALL for ksp.GetCryptoObjectData to repeatedly return some buffer
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::HashInitWithSeed
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Set the input buffer size(e.g. 64) in shared memory
      -
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::HashUpdate
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::HashUpdateWithKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS8]
      -  Call handleClientRequest() with ReqID::HashFinish
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS9]
      -  Set first 20 bytes(i.e. SHA-1 digest size) of the output buffer
      -
   *  -  [TS10]
      -  Call handleClientRequest() with ReqID::HashDigest
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS11]
      -  Check that the first 20 bytes of the output buffer are different than 0
      -  Bytes not 0
   *  -  [TS12]
      -  Copy digest from output resulted from TS10 into input buffer
      -
   *  -  [TS13]
      -  Call handleClientRequest() with ReqID::HashCompare
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS14]
      -  Check if comparison is ok
      -  flag_1 from shared memory is true
