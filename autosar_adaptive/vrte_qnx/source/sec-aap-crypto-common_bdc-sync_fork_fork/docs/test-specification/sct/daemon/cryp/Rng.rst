Rng
===

.. test_spec:: SctDaemonCrypRng
    :id: TS_SCT_DAEMON_CRYPT_RNG
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the Rng interfaces.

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

**<SCT2_RngClientRequests>**

| **<Objective>**
| Verify if the client requests are handled properly.

| **<Summary>**
| Call handleClientRequest() with the specific req ids.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::RngInit
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::RngGlobalInit
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::RngGenerate
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kRuntimeFault
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::RngFree
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::RngSeedROM
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kBusyResource
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::RngSeed
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kUnsupported
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kUnsupported
   *  -  [TS8]
      -  Call handleClientRequest() with ReqID::RngAddEntropy
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kUnsupported
