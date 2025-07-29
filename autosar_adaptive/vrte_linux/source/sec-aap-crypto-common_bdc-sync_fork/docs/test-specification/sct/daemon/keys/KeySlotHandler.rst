keyslot Handler
==================

.. test_spec:: SCTDaemonKeySlotHandler
   :id: TS_SCT_DAEMON_KEYS_KEYSLOT_HANDLER
   :status: accepted
   :tests: SC_SVC_KEYS

This component handling client requests by ReqId and utilizing a KeyStorageProvider to securely manage the client's keys.

| **<Pre-Conditions>**
|   1) Create ipc::CryptoDataType mShmObj with entries and instantiate keyslot handler class with the created mShmObj.
|   2) KeyStorageProviderFactory instantiated

**<SCT1_UnsupportedRequest>**

| **<Objective>**
| Verify that an invalid request is handled correctly by returning an appropriate error.


| **<Summary>**
| Provide an incorrect ReqID as input to the handleClientRequest function.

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

      
**<SCT2_supportedRequest>**

| **<Objective>**
| mShmObj should be filled with valid entries in mShmObj->KeyHandleId and mShmObj->Id_1

| **<Summary>**
| Verify the correct behavior of handleClientRequest function when handling requests with a specific ReqID.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::KeySlotClear
      -  Return code == IPCReturnCode::NO_ERROR and it update mShmObj with ErrorCode == CryptoErrc::kNoError
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotOpen
      -  Return code == IPCReturnCode::NO_ERROR and it update mShmObj with KeyHandleId,Id_1 and ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::KeySlotDecrementRefCount
      -  Return code == IPCReturnCode::NO_ERROR and it update mShmObj with ErrorCode == CryptoErrc::kNoError  
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::KeySlotSaveCopy
      -  Return code == IPCReturnCode::NO_ERROR and it update mShmObj with Id_1,Id_3 and ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::KeySlotIsEmpty
      -  Return code == IPCReturnCode::NO_ERROR and it update mShmObj with flag_1 as a isEmpty Value
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::KeySlotContentProps
      -  Return code == IPCReturnCode::NO_ERROR and it copied contentProps in mShmObj->buffType
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::KeySlotPrototypeProps
      -  Return code == IPCReturnCode::NO_ERROR and it copied Props in mShmObj->buffType          

   
**<SCT3_getContentPropsSuccessForValidKeySlot>**

| **<Objective>**
| To verify whether the handler for KeySlotContentProps is successful with proper key slot passed via Instance Specifier loaded to application. 

| **<Summary>**
| handler function for ReqID::KeySlotContentProps should return CryptoErrc::kNoError for valid keyslot. 

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot updated in application and populate KeySlotContentProps member variable with value as in arxml of keyslot which was during loading ks.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotContentProps.
      -  Return code == CryptoErrc::kNoError and compare each element against each element in shm.

**<SCT4_getContentPropskunreservedResourceForInvalidKeySlot>**

| **<Objective>**
| To verify whether the handler for KeySlotContentProps  handles invalid key slot correctly by returning an error code. 

| **<Summary>**
| handler function for ReqID::KeySlotContentProps request should provide an appropriate error code to indicate the nature of the failure. 


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  modify shm variable(KeyHandleId) to some invalid number.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotContentProps.  
      -  Return CryptoErrc::kUnreservedResource

**<SCT5_getPrototypePropsSuccessforValidKs>**

| **<Objective>**
| To verify whether the handler for KeySlotPrototypeProps is successful with proper key slot passed via Instance Specifier loaded to application. 

| **<Summary>**
| handler function for ReqID::KeySlotPrototypeProps should return CryptoErrc::kNoError for valid keyslot. 

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot updated in application andpopulate KeySlotPrototypeProps member variable with value as in arxml of keyslot which was during loading ks.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotPrototypeProps.
      -  Return code == CryptoErrc::kNoError and compare each variable against every element of prototypeprops in shm.

**<SCT6_getPrototypePropsKUnresrevedResourceForInvalidKeySlot>**

| **<Objective>**
| To verify whether the handler for KeySlotPrototypeProps handles invalid key slot correctly by returning an error code. 

| **<Summary>**
| handler function for ReqID::KeySlotPrototypeProps request should provide an appropriate error code to indicate the nature of the failure. 


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  modify shm variable(KeyHandleId) to some invalid number.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotPrototypeProps.  
      -  Return CryptoErrc::kUnreservedResource

**<SCT7_SaveCopySuccess>**

| **<Objective>**
| To verify whether the handler for KeySlotSaveCopy is successful with proper key slot passed via Instance Specifier loaded to application. 

| **<Summary>**
| handler function for ReqID::KeySlotSaveCopy should return CryptoErrc::kNoError for valid keyslot. 

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot updated in application and put value of KeyHandleId to local variable.
   *  -  [TS2]
      -  loadkeyslot using singleton object for another valid Instance Specifier.
      -  proper keyslot updated in application and put value of KeyHandleId to local variable.

   *  -  [TS3]
      -  Handle the  ReqID::KeySlotOpen to get proper IO.
      -  update shm.RefkeyHandleid with IO recieved here and shm.keyHandleId with local variable in TS1.
      
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::KeySlotSaveCopy.
      -  Return code == CryptoErrc::kNoError 

**<SCT8_SaveCopy_contentRestriction>**

| **<Objective>**
| Verify that SaveCopy does not allow to save to a KeySlot, if it the source object does not match the type restrictions of the KeySlot


| **<Summary>**
| Load a KeySlot with a defined instance specifier
| AllocVolatileContainer to allocate container for IO
| import data to IO
| Attempt to Save the contents of the IO the KeySlot via SaveCopyToKeySlot
| Verify, that the expected error is returned.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot loaded to application and populate ks to local variable

   *  -  [TS2]
      -  call AllocVolatileContainer with pararm  ipc::crypto_providers::WOLFCRYPT_PROVIDER and size 0 to generate valid IO.
      -  Returns IOInterfaceHandleType.

   *  -  [TS4]
      -  ImportToIOInterface with TS2.
      -  Import Successful and pouplate shm variable for ks and IO.

   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::KeySlotSaveCopy
      -  returned CryptoErrc::kcontentRestriction


**<SCT9_SaveCopy_InCompatible>**

| **<Objective>**
| Verify that SaveCopy does not allow to save to a KeySlot when session is already set

| **<Summary>**
| Load a KeySlot with a empty instance specifier
| AllocVolatileContainer to allocate container for IO
| import data to IO
| Attempt to Save the contents of the IO the KeySlot via SaveCopyToKeySlot
| Verify, that the expected error is returned.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot loaded to application and populate ks to local variable

   *  -  [TS2]
      -  call AllocVolatileContainer with pararm  ipc::crypto_providers::WOLFCRYPT_PROVIDER and size 0 to generate valid IO.
      -  Returns IOInterfaceHandleType.

   *  -  [TS4]
      -  ImportToIOInterface with TS2.
      -  Import Successful and pouplate shm variable for ks and IO.

   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::KeySlotSaveCopy
      -  returned CryptoErrc::kIncompatibleObject

**<SCT10_SaveCopy_kBusyResource>**

| **<Objective>**
| Verify that a KeySlot cannot be cleared via the KeySlot instance, if a writeable IOInterface is associated with the KeySlot.

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| AllocVolatileContainer to allocate container for IO
| import data to IO
| Open the KeySlot writeable
| Savecopy  on the KeySlot returns the appropriate error

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot loaded to application and populate ks to local variable

   *  -  [TS2]
      -  call AllocVolatileContainer with pararm  ipc::crypto_providers::WOLFCRYPT_PROVIDER and size 0 to generate valid IO.
      -  Returns IOInterfaceHandleType.

   *  -  [TS3]
      -  Import to IO for TS2.
      -  Import Successful.

   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::KeySlotOpen
      -  keyslot opened

   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::KeySlotSaveCopy
      -  returned error CryptoErrc::kBusyResource.

**<SCT11_SaveCopy_kEmpty>**

| **<Objective>**
| Verify that SaveCopy does not allow to save to a KeySlot when it is empty Container



| **<Summary>**
| Load a KeySlot with a empty instance specifier
| AllocVolatileContainer to allocate container for IO
| Attempt to Save the contents of the IO the KeySlot via SaveCopyToKeySlot
| Verify, that the expected error is returned.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot loaded to application and populate ks to local variable

   *  -  [TS2]
      -  call AllocVolatileContainer with pararm  ipc::crypto_providers::WOLFCRYPT_PROVIDER and size 0 to generate valid IO.
      -  Returns IOInterfaceHandleType.

   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::KeySlotSaveCopy
      -  returned CryptoErrc::kBusyResource.

   
**<SCT12_OpenSuccessWhenKeySlotValid>**

| **<Objective>**
| To verify whether the handler for KeySlotOpen is successful with proper key slot passed via Instance Specifier loaded to application. 

| **<Summary>**
| handler for ReqID::KeySlotOpen request should return CryptoErrc::kNoError for valid keyslot. 

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot updated in application.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotOpen
      -  Return code == CryptoErrc::kNoError

**<SCT13_OpenKeySlotFailure_Busy_Resource>**

| **<Objective>**
| Verify that Open KeySlot returns an error, if we attempt to open it writeable multiple times. 

| **<Summary>**
| Load a KeySlot with a correctly configured instance specifier, and open it with Writeable flag as true.
| | Attempt to open it writeable a second time and verify that the appropriate error is returned. 


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot loaded to application.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotOpen
      -  keyslot is opened

   
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::KeySlotOpen
      -  return CryptoErrc::kBusyResource

**<SCT14_OpenErrorHandle_kModifiedResource>**

| **<Objective>**
| Verify that Open KeySlot returns an error, if we attempt to open modified keyslot 

| **<Summary>**
| Load a KeySlot with a correctly configured instance specifier.
| Modifed the runtime version to get kModified erroc code 


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot loaded to application and populate ks to local variable

   *  -  [TS2]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot loaded to application and populate ks to local variable

   *  -  [TS3]
      -  call AllocVolatileContainer with pararm  ipc::crypto_providers::WOLFCRYPT_PROVIDER and size 0 to generate valid IO.
      -  Returns IOInterfaceHandleType.

   *  -  [TS4]
      -  ImportToIOInterface with KeySlot(anyone out of 2 generated in TS1) with TS2.
      -  Import Successful.

   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::KeySlotSaveCopy
      -  save happened and by opening keyslot

   
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::KeySlotOpen
      -  return CryptoErrc::kModifiedResource

**<SCT15_OpenUnresrvedResourceForInvalidKeySlot>**

| **<Objective>**
| To verify whether the handler for KeySlotOpen handles invalid key slot correctly by returning an error code. 

| **<Summary>**
| handler function for ReqID::KeySlotOpen request should provide an appropriate error code to indicate the nature of the failure. 


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  modify shm variable(KeyHandleId) to some invalid number.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotOpen
      -  Return CryptoErrc::kUnreservedResource

**<SCT16_DecrementRefCountSuccessforValidKeyslot>**

| **<Objective>**
| To verify whether the handler for KeySlotDecrementRefCount is successful with proper key slot passed via Instance Specifier loaded to application. 

| **<Summary>**
| handler function for ReqID::KeySlotDecrementRefCount should return CryptoErrc::kNoError for valid keyslot. 

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot updated in application.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotDecrementRefCount  
      -  Return code == CryptoErrc::kNoError


**<SCT17_DecrementRefCountForInvalidKeySlot>**

| **<Objective>**
| Verify the call to KeySlotDecrementRefCount with an unknown KeySlot Id.

| **<Summary>**
| Handler function for ReqID::KeySlotDecrementRefCount request should handle the error condition silently. 


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  modify shm variable(KeyHandleId) to some invalid number.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotDecrementRefCount  
      - 


**<SCT18_getEmptySuccessforNonEmptyfile>**

| **<Objective>**
| To verify whether the handler for KeySlotIsEmpty is successful with proper key slot passed via Instance Specifier loaded to application. 

| **<Summary>**
| handler function for ReqID::KeySlotIsEmpty should return CryptoErrc::kNoError for valid keyslot. 

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot updated in application.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotIsEmpty 
      -  Return code == CryptoErrc::kNoError

**<SCT19_getEmptyUnreservedResourceForInvalidKeySlot>**

| **<Objective>**
| To verify whether the handler for KeySlotIsEmpty  handles invalid key slot correctly by returning an error code. 

| **<Summary>**
| handler function for ReqID::KeySlotIsEmpty  request should provide an appropriate error code to indicate the nature of the failure. 


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  modify shm variable(KeyHandleId) to some invalid number.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotIsEmpty.  
      -  Return CryptoErrc::kUnreservedResource


**<SCT20_clearFailureKUnreservedResourceForInvalidKeySlot>**

| **<Objective>**
| To verify whether the handler for KeySlotClear handles invalid key slot correctly by returning an error code. 

| **<Summary>**
| handler function for ReqID::KeySlotClear request should provide an appropriate error code to indicate the nature of the failure. 


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  modify shm variable(KeyHandleId) to some invalid number.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotClear.  
      -  Return CryptoErrc::kUnreservedResource

**<SCT21_SaveCopyFailureForInvalidKS>**

| **<Objective>**
| To verify whether the handler for KeySlotSaveCopy handles invalid key slot correctly by returning an error code. 

| **<Summary>**
| handler function for ReqID::KeySlotSaveCopy request should provide an appropriate error code to indicate the nature of the failure. 


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  modify shm variable(KeyHandleId) to some invalid number.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotSaveCopy.  
      -  Return CryptoErrc::kUnreservedResource.

**<SCT22_ClearSuccess>**

| **<Objective>**
| To verify whether the handler for KeySlotClear is successful with proper key slot passed via Instance Specifier loaded to application. 

| **<Summary>**
| handler function for ReqID::KeySlotClear should return CryptoErrc::kNoError for valid keyslot. 

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria

   *  -  [TS1]
      -  loadkeyslot using singleton object for valid Instance Specifier.
      -  proper keyslot updated in application.


   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeySlotClear.
      -  Return code == CryptoErrc::kNoError
