KeyStorageProvider Handler
===========================

.. test_spec:: SCTDaemonKSPHandler
   :id: TS_SCT_DAEMON_KEYS_KEYSTORAGEPROVIDER_HANDLER
   :status: accepted
   :tests: SC_SVC_KEYS

This component handling client requests by ReqId and load a key into specific key slot in KeyStorageProvider.

| **<Pre-Conditions>**
|   1) Instantiate KeyStorageProvider handler class with the ipc::CryptoDataType mShmObj
|   2) KeyStorageProviderFactory instantiated

| **<Configuration>**
|  C1) ara::core::InstanceSpecifier "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey"
|  C2) ara::core::InstanceSpecifier "an/unknown/keyslot"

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