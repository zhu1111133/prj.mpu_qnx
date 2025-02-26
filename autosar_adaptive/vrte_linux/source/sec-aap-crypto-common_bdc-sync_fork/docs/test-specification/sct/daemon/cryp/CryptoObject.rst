CryptoObject
============

.. test_spec:: SctDaemonCrypCryptoObject
    :id: TS_SCT_DAEMON_CRYPT_CRYPTO_OBJECT
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the CryptoObject interfaces.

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

**<SCT2_IncrementAndDecrementRefCount>**

| **<Objective>**
| Verify increment and decrement refcount.

| **<Summary>**
| Set a initial refcount, call increment then decrement and check if the refcount value is as expected for each operation.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Define a initial refcount and set it to a refcount variable
      -
   *  -  [TS2]
      -  Define the behaviour of ksp.IncrementRefCountCryptoObject using gmock's EXPECT_CALL(it should increment the refcount variable defined in TS1)
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::CryptoObjectIncrementRefCount
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS4]
      -  Check if refcount is equal to initial refcount + 1
      -  Equal values
   *  -  [TS5]
      -  Define the behaviour of ksp.DecrementRefCountCryptoObject using gmock's EXPECT_CALL(it should decrement the refcount variable defined in TS1)
      -
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::CryptoObjectDecrementRefCount
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS7]
      -  Check if refcount is equal to initial refcount
      -  Equal values

**<SCT3_ExportPublicly>**

| **<Objective>**
| Verify export publicly interface.

| **<Summary>**
| Call exportPublicly() and check that the returned data is as expected.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set Serializable::kFormatDefault into the proper shm field
      -
   *  -  [TS2]
      -  Make ksp.GetCryptoObjectContentProps return CryptoObjectType::kSignature using gmock's EXPECT_CALL
      -
   *  -  [TS3]
      -  Make ksp.GetCryptoObjectData return a dummy buffer(e.g. constexpr uint8_t signature[16]{42};) using gmock's EXPECT_CALL
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::ExportPublicly
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Check that th shm output buffer is equal to the buffer from TS3
      -  Equal values

**<SCT4_Save>**

| **<Objective>**
| Verify save interface.

| **<Summary>**
| Call save() and check that no errors happen.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::CryptoObjectSave
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
