KeyStorageProvider Handler
===========================

.. test_spec:: SCTDaemonKSPHandler
   :id: TS_SCT_DAEMON_KEYS_KEYSTORAGEPROVIDER_HANDLER
   :status: accepted
   :tests: SC_SVC_KEYS,SWS_CRYPT_EXT_00011,SWS_CRYPT_EXT_00012
   :tags: test_req_based


..
   Please note that, the tag added for this spec is not complete, added only for additional tests and after tags field was introduced in the process work instructions.
   more tags may be applicable. remove this comment once applicable tags for all the tests are added.

This component handling client requests by ReqId and load a key into specific key slot in KeyStorageProvider.

| **<Pre-Conditions>**
|   1) Instantiate KeyStorageProvider handler class with the ipc::CryptoDataType mShmObj
|   2) KeyStorageProviderFactory instantiated

| **<Configuration>**
|  C1) ara::core::InstanceSpecifier "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_importTestKey"
|  C2) ara::core::InstanceSpecifier "an/unknown/keyslot"
|  C3) ara::core::InstanceSpecifier "CryptoCTCorrectAcessProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_CorrectAccess"
|  C4) ara::core::InstanceSpecifier "CryptoCTWrongAccessProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_WrongAccess"
|  C5) user ID  5001

**<SCT1_UnsupportedRequest>**

| **<Objective>**
| Verify that an invalid request is handled correctly by returning an appropriate error.


| **<Summary>**
| Pass a Wrong ReqId.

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

**<SCT2_UnsupportedInstanceSpecifier>**

| **<Objective>**
| Verify an InstanceSpecifier to mShmObj should be filled with Wrong InstanceSpecifier in mShmObj->buffType.

| **<Summary>**
| Pass a Correct ReqID and Wrong InstanceSpecifier.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::KeySlotLoad and Call LoadKeySlot() with C2)
      -  The returned result contain mShmObj.ErrorCode == CryptoErrc::kUnreservedResource (deviation from Autosar)
  
      
**<SCT3_supportedCall>**

| **<Objective>**
| Verify an InstanceSpecifier behavior to filled mShmObj with valid InstanceSpecifier in mShmObj->buffType.

| **<Summary>**
| Call handleClientRequest() with ReqID::KeySlotLoad and InstanceSpecifier.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::KeySlotLoad and Call LoadKeySlot() with C1)
      -  Return code == IPCReturnCode::NO_ERROR and mShmObj.ErrorCode == CryptoErrc::kNoError


**<SCT4_LoadKeySlotAccessCheckSuccess>**

| **<Objective>**
| To check handleClientRequest() succeeds in case of correct access during LoadKeySlot operation.

| **<Summary>**
| Call handleClientRequest() with ReqID::KeySlotLoad and an instance specifier which is mapped to a correct UID.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Construct handlers::KeyStorageProvider with C5), Call handleClientRequest() with ReqID::KeySlotLoad with C3) copied in the buffer.
      -  Return code == IPCReturnCode::NO_ERROR and mShmObj.ErrorCode == CryptoErrc::kNoError


**<SCT5_LoadKeySlotAccessCheckFailure>**

| **<Objective>**
| To check handleClientRequest() returns correct error code in case of access violation during LoadKeySlot operation.

| **<Summary>**
| Call handleClientRequest() with ReqID::KeySlotLoad and an instance specifier which is mapped to a different UID than one used in the test.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Construct handlers::KeyStorageProvider with C5),Call handleClientRequest() with ReqID::KeySlotLoad  with C4) copied in the buffer.
      -  Return code == IPCReturnCode::NO_ERROR and mShmObj.ErrorCode == CryptoErrc::kAccessViolation

