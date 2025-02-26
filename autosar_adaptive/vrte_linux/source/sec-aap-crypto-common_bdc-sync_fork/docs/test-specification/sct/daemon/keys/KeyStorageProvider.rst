KeyStorageProvider
==================

.. test_spec:: SCTDaemonKeyStorageProvider
   :id: TS_SCT_DAEMON_KEYS_KEYSTORAGEPROVIDER
   :status: accepted
   :tests: SC_SVC_KEYS

This component verify that the KeyStorageProvider and its functions properly handle and respond to errors.

| **<Pre-Conditions>**
|   1) KeyStorageProvider instantiated

| **<Configuration>**
|  C1) ara::core::InstanceSpecifier "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_symkey";
|  C2) ara::core::InstanceSpecifier  "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy";
|  C3) ara::core::InstanceSpecifier "an/unknown/keyslot"
|  C4) ara::core::InstanceSpecifier "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile"
|  C5) // EncodedObject to be used
      ara::core::Vector<uint8_t> derEncodedObject1{
        0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B, 0xC7, 0x84, 0x03,
        0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88, 0x01,
        0x0C, 0x89, 0x01, 0x00, 0x8A, 0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73,
        0x20, 0x6D, 0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
|  C6)
   "metadataVersionNumber": 0,
   "mObjectUidQwordMs": 473624536350710007,
   "mObjectUidQwordLs": 139360590778589369,
   "mObjectUidVersionStamp": 0,
   "mObjectSize": 16,
   "mObjectType": "kSymmetricKey",
  -"mAlgId": "AES-128"
   "mContentAllowedUsage": 3,
   "mObjectEncoding": "raw",
   "mSessionFlag": false,
   "mObject": "2b7e151628aed2a6abf7158809cf4f3c"
|  C7)    std::array<uint8_t, 16> buf{0x2b,
                                0x7e,
                                0x15,
                                0x16,
                                0x28,
                                0xae,
                                0xd2,
                                0xa6,
                                0xab,
                                0xf7,
                                0x15,
                                0x88,
                                0x09,
                                0xcf,
                                0x4f,
                                0x3c};
|  C8)  "303e81010082080692a701a617d8f7830801ef1bb80d0be0b98401008501108601018701018801038901008a01"
        "008b102b7e151628aed2a6abf7158809cf4f3c"
|  C9)   "303381010082014783021bc784030115c785011086010187010188010c8901008a01008b105468617473206d79204b756e67204675"

**<SCT1_1_Export_SuccessForValidIO>**

| **<Objective>**
| Verify that ExportFromIOInterface() returning valid Value.

| **<Summary>**

| Create VolatileContainer
| Import to IOInterface with data.
| ExportFromIOInterface to fetch data imported above.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria 
   *  -  [TS1]
      -  Allocate VolatileContainer. 
      -  It should get validIO
   *  -  [TS2]
      -  ImportToIOInterface with above container and  C5 data
      -  It should import successfully
   *  -  [TS3]
      -  ExportFromIOInterface with IO fetched above and with format Serializable::kFormatDerEncoded.
      -  It returns  Result<ara::core::Vector<ara::core::Byte>> type i.e that is data imported in TS1 in byte format and the value retrieved above if converted to Hex shall be equal to value imported in TS2.

**<SCT1_2_Export_FailureForUnknownIO>**

| **<Objective>**
| Verify that ExportFromIOInterface() fails and return errors.

| **<Summary>**

| Verify that ExportFromIOInterface with unknown IOI returns error CryptoErrc::kUnreservedResource

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Construct an IOI with an unknown Id.
      -
   *  -  [TS2]
      -  ExportFromIOInterface with IO in TS1.
      -  It will return error CryptoErrc::kUnreservedResource.

**<SCT1_3_Export_FailureForInvalidIO>**

| **<Objective>**
| Verify that ExportFromIOInterface() fails and return errors.

| **<Summary>**

| Verify that ExportFromIOInterface with invalid IOI returns error CryptoErrc::kModifiedResource

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load a KeySlot using C1
      -  Valid KeySlot is loaded
   *  -  [TS2]
      -  Open the KeySlot from TS1
      -  Valid IOI is returned
   *  -  [TS3]
      -  Alter the Runtime Version of the IOI from TS2
      -
   *  -  [TS4]
      -  ExportFromIOInterface with the IOI from TS3
      -  It will return error CryptoErrc::kModifiedResource.

**<SCT2_1_FindPublicKeyUnreservedResource>**

| **<Objective>**
| Verify that FindPublicKey returning appropriate error on invalid resource.

| **<Summary>**

| To test whether FindPublicKey with dummy ResourceId will return error CryptoErrc::kUnreservedResource. 

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Construct dummy ResourceId
      -
   *  -  [TS2]
      -  FindPublicKey with above ResourceId.
      -  It should return CryptoErrc::kUnreservedResource

**<SCT2_2_FindPublicKeySuccess>**

| **<Objective>**
| Verify that FindPublicKey is able to find public key on given resource.

| **<Summary>**

| . Constructing two dummy contentProps with different mObjectType.
|   create dummy array.
|   perform InsertCryptoObject with above data.
|   performing FindPublicKey  on above ResourceId should be valid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Construct  two dummy content props  but it should have  mObjectType = CryptoObjectType::kPrivateKey  in 1st case and CryptoObjectType::kPublicKey in 2nd case.
      -  It should successfully construct CryptoMaterialContentProps for two dummy content props.
   *  -  [TS2] 
      -  create a array with default value 0 of size 8 byte named buff
      - 
   *  -  [TS3] 
      -  InsertCryptoObject(contentProps, buf.data(), buf.size()) for TS2.
      -  It should be able to insert and return result of resourceID- type.
   *  -  [TS2]
      -  FindPublicKey with TS1 which is having CryptoObjectType::kPublicKey.
      -  It  should return true

**<SCT3_1_getCryptoObjectSuccessForInsertedData>**

| **<Objective>**
| Verify that getCryptoObject() returning valid value for valid resource provided.

| **<Summary>**

| To test whether getCryptoObject() after performing InsertCryptoObject returns valid result as insertion was Successful.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  construct contentProps and array.
      -
   *  -  [TS2]
      -  InsertCryptoObject() with above TS1 .
      -  Insertion should be successful.
   *  -  [TS3]
      -  GetCryptoObjectContentProps with above data.
      - 
   *  -  [TS4]
      -  GetCryptoObjectData with above data.
      -  It should be able to fetch data. 

**<SCT3_2_getCryptoObjecFailureforDummyData>**

| **<Objective>**
| Verify whether getCryptoObject() handles error by returning appropriate error codes.

| **<Summary>**

| To test whether getCryptoObject() handles error by returning appropriate error code CryptoErrc::kUnreservedResource. when wrong resource ID is passed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  GetCryptoObjectData with above dummyResourceId .
      -  It should return CryptoErrc::kUnreservedResource

**<SCT4_1_ReleaseAllObject>**

| **<Objective>**
| Verify that ReleaseAllObject() working and able to decrement ref. count of given resource.

| **<Summary>**

| Perform ReleaseAllObject() after loading some instance .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  load valid Instance Specifier C1.
      -  returned result which has a value which is KeySlotHandleType contains Id and RuntimeVersion.
   *  -  [TS2]
      -  ReleaseKeySlotObject for above TS1 .
      -  It should be able to relese the object by decrementing ref. count.

**<SCT5_1_GetCryptoObjectContentPropsSuccess>**

| **<Objective>**
| Verify that GetCryptoObjectContentProps() returning valid Value for valid data which has been inserted before.

| **<Summary>**

| To test whther  GetCryptoObjectContentProps()  after InsertCryptoObject should returning valid data as Insertion was Successful.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  construct dummy contentprops and array.
      -
   *  -  [TS2]
      -  InsertCryptoObject with above data
      -  Insertion is successful and returns ResourceId.
   *  -  [TS2]
      -  GetCryptoObjectContentProps for TS1.
      -  It should return result of CryptoMaterialContentPropertiesType.

**<SCT5_2_GetCryptoObjectContentPropsFailure>**

| **<Objective>**
| Verify that GetCryptoObjectContentProps() handles error cases correctly.

| **<Summary>**

| To test whether GetCryptoObjectContentProps () handles error by returning appropriate error code.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  GetCryptoObjectContentProps for dummy ResourceId.
      -  It should return error CryptoErrc::kUnreservedResource.

**<SCT6_1_GetAssociatedProviderHandle_Success>**

| **<Objective>**
| Verify that GetAssociatedProviderHandles() returning valid Handle for valid keyslot.

| **<Summary>**

| To test whether GetAssociatedProviderHandles() is Successful for valid keyslot.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria 
   *  -  [TS1]
      -  LoadKeySlot with C1) instance specifier.
      -  returned result which has a value which is KeySlotHandleType contains Id and RuntimeVersion.
   *  -  [TS2]
      -  GetAssociatedProviderHandle with above KeySlot.
      -  It should return ipc::crypto_providers::WOLFCRYPT_PROVIDER

**<SCT6_2_GetAssociatedProviderHandle_Failure>**

| **<Objective>**
| Verify that GetAssociatedProviderHandle() returning appropriate error for invalid keyslot.

| **<Summary>**

| To test whether GetAssociatedProviderHandles() fails with invalid keyslot.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create fakeId of Keyslot by populating invalid value.
      -
   *  -  [TS2]
      -  LoadKeySlot with above fakeId.
      -  It should not be able to load above KeySlot.
   *  -  [TS2]
      -  GetAssociatedProviderHandle with above KeySlot.
      -  It will return error CryptoErrc::kUnreservedResource.

**<SCT7_1_closeIOSuccess>**

| **<Objective>**
| Verify that CloseIOInterface() is successful for valid IO.

| **<Summary>**

| To test if CloseIOInterface() is successful if IO provided is valid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  AllocVolatileContainer with ipc::crypto_providers::WOLFCRYPT_PROVIDER and 0 size.
      -  It will not create volatile container.
   *  -  [TS2]
      -  CloseIOInterface() for above IO.
      -  It should be successfully abe to get ContentPorps by calling this  GetIOInterfaceContentProps method.

**<SCT8_1_IsIOValidSuccess>**

| **<Objective>**
| Verify that IsIOInterfaceValid() not returning error for Valid IO.

| **<Summary>**

| To Test whethervIsIOInterfaceValid() for  valid IO is Successful .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  AllocVolatileContainer with ipc::crypto_providers::WOLFCRYPT_PROVIDER and 0 size.
      -  It will create Volatile container.
   *  -  [TS2]
      -  IsIOInterfaceValid() with above IO is Successful.
      -  true should be returned.

SCT8_2_IOValidUnknownIoi>**

| **<Objective>**
| Verify that IsIOInterfaceValid() returning appropriate error if IO is unknown.

| **<Summary>**

| To test whether  IsIOInterfaceValid() with unknown IO is retuning appropriate error .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  IsIOInterfaceValid() with IOI with unknown Id.
      -  It shall return error CryptoErrc::kUnreservedResource.

**<SCT8_3_IOValidInvalidIoi>**

| **<Objective>**
| Verify that IsIOInterfaceValid() returning appropriate error if IO is invalid.

| **<Summary>**

| To test whether  IsIOInterfaceValid() with invalid IO is retuning appropriate error .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load a KeySlot using C1
      -  Valid KeySlot is loaded
   *  -  [TS2]
      -  Open the KeySlot from TS1
      -  Valid IOI is returned
   *  -  [TS3]
      -  Alter the Runtime Version of the IOI from TS2
      -
   *  -  [TS4]
      -  Call IsIOInterfaceValid() with IOI from TS3.
      -  It shall return error CryptoErrc::kModifiedResource.

**<SCT9_1_SetIOInterfaceDataSuccess>**

| **<Objective>**
| Verify that SetIOInterfaceData() if IO was valid and setting of Data to IO is done successfully.

| **<Summary>**

| Creating volatile container and setting it's data if container created was valid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create IO with AllocVolatileContainer().
      -  Valid IO will be created.
   *  -  [TS2]
      -  SetIOInterfaceData with above TS1,dummyContentProps and dummyCryptoMaterialData
      -  ASSERT for result to not to contain error, but a value of void type

**<SCT9_2_SetIOInterfaceDataFailureUnknownIoi>**

| **<Objective>**
| Verify that SetIOInterfaceData() returning appropriate error for unknown IO.

| **<Summary>**

| To test  SetIOInterfaceData() returning appropriate error for unknown IO .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Construct an IOI with an unknown Id.
      -
   *  -  [TS2]
      -  SetIOInterfaceData the IOI of TS1,dummyContentProps and dummyCryptoMaterialData.
      -  It will return error CryptoErrc::kUnreservedResource.

**<SCT9_3_SetIOInterfaceDataFailureInvalidIoi>**

| **<Objective>**
| Verify that SetIOInterfaceData() returning appropriate error for an invalid IO.

| **<Summary>**

| To test SetIOInterfaceData() returning appropriate error for an invalid IO .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load a KeySlot using C1
      -  Valid KeySlot is loaded
   *  -  [TS2]
      -  Open the KeySlot from TS1
      -  Valid IOI is returned
   *  -  [TS3]
      -  Alter the Runtime Version of the IOI from TS2
      -
   *  -  [TS4]
      -  SetIOInterfaceData with the IOI of TS3, dummyContentProps and dummyCryptoMaterialData.
      -  It will return error CryptoErrc::kModifiedResource.

**<SCT10_1_GetIOInterfaceContentPropsSuccess>**

| **<Objective>**
| Verify that GetIOInterfaceContentProps() is successful if data is set in IO.

| **<Summary>**

| To test GetIOInterfaceContentProps() is able to retreive data from IO if data has already been set using SetIOInterfaceData .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create IO with AllocVolatileContainer()
      -  It will create Valid IO.
   *  -  [TS2]
      -  SetIOInterfaceData with above TS1,dummyContentProps and dummyCryptoMaterialData.
      -  It will set Data into IO.
   *  -  [TS3]
      -  GetIOInterfaceContentProps for above TS2.
      -  It should return result of IOInterfaceHandleType.

**<SCT11_2_GetIOInterfaceContentPropsFailureUnknownIOI>**

| **<Objective>**
| Verify that GetIOInterfaceContentProps()  is able to handle error case by returning appropriate error for unknown IOI.

| **<Summary>**

|  To test whether GetIOInterfaceContentProps() fails for unknown IOI.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Construct an IOI with an unknown Id.
      -
   *  -  [TS2]
      -  GetIOInterfaceContentProps with above TS1.
      -  It should return error CryptoErrc::kUnreservedResource.

**<SCT11_3_GetIOInterfaceContentPropsFailureInValidIOI>**

| **<Objective>**
| Verify that GetIOInterfaceContentProps()  is able to handle error case by returning appropriate error for an invalid IOI.

| **<Summary>**

|  To test whether GetIOInterfaceContentProps() fails for an invalid IOI.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load a KeySlot using C1
      -  Valid KeySlot is loaded
   *  -  [TS2]
      -  Open the KeySlot from TS1
      -  Valid IOI is returned
   *  -  [TS3]
      -  Alter the Runtime Version of the IOI from TS2
      -
   *  -  [TS4]
      -  GetIOInterfaceContentProps with the IOI from TS3
      -  It should return error CryptoErrc::kModifiedResource.

**<SCT12_1_SaveCryptoOjectSuccess>**

| **<Objective>**
| Verify that SaveCryptoObject() is successful for valid  IO and valid Resource.

| **<Summary>**

| To test whether SaveCryptoObject() is successful for valid resource .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create IO with AllocVolatileContainer().
      -  Create Valid IO.
   *  -  [TS2]
      -  IsIOInterfaceValid with TS1.
      -  returns true
   *  -  [TS3]
      -  SaveCryptoObject with above ID and dummy resourceID. 
      -  It should be able to save cryptoObject to IO.

**<SCT12_2_SaveCryptoObjectFailureUnknownIOI>**

| **<Objective>**
| Verify that SaveCryptoObject() is able to handle error case by returning appropriate error code 

| **<Summary>**
| Verify that SaveCryptoObject() returns the appropriate error if IOI is unknown.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Construct an IOI with an unknown Id.
      -
   *  -  [TS2]
      -  Call SaveCryptoObject with the IOI from TS1 and a dummy resourceID.
      -  It should return error CryptoErrc::kUnreservedResource.

**<SCT12_3_SaveCryptoObjectFailureInvalidIOI>**

| **<Objective>**
| Verify that SaveCryptoObject() is able to handle error case by returning appropriate error code 

| **<Summary>**
| Verify that SaveCryptoObject() returns the appropriate error if IOI is invalid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load a KeySlot using C1
      -  Valid KeySlot is loaded
   *  -  [TS2]
      -  Open the KeySlot from TS1
      -  Valid IOI is returned
   *  -  [TS3]
      -  Alter the Runtime Version of the IOI from TS2
      -
   *  -  [TS4]
      -  Call SaveCryptoObject with the IOI from TS3 and a dummy resourceID.
      -  It should return error CryptoErrc::kModifiedResource.

**<SCT13_1_AllocVolatileContainerSuccess>**

| **<Objective>**
| Verify that AllocVolatileContainer() is successfully able to create valid IO.

| **<Summary>**

| To test  AllocVolatileContainer() is  able to create container if valid  size is passed in parameter .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create IO with AllocVolatileContainer() with ipc::crypto_providers::WOLFCRYPT_PROVIDER and 0 size.
      -  it should return result of IOInterfaceHandleType.

**<SCT13_2_AllocVolatileContainerFailure>**

| **<Objective>**
| Verify that AllocVolatileContainer() returning appropriate error if  large size is passed in parameter.

| **<Summary>**

| To test whether  AllocVolatileContainer() returns appropriate error as size passed in parameter exceeds expected size.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create IO with AllocVolatileContainer() with  4kb size.
      -  It  should return error CryptoErrc::kInsufficientCapacity

**<SCT14_1_LoadFromIOInterfaceSuccess>**

| **<Objective>**
| Verify that LoadFromIOInterface()  is successful  if data has already  been imported to IO.

| **<Summary>**

| To Test whether LoadFromIOInterface() is successful if data has been  imported to IO.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create IO with AllocVolatileContainer() with ipc::crypto_providers::WOLFCRYPT_PROVIDER and 0 size.
      -
   *  -  [TS2]
      -  IsIOInterfaceValid for above TS1.
      -  returns true
   *  -  [TS3]
      -  ImportToIOInterface TS1 and srcObject S1).
      -  It should import data into TS1.
   *  -  [TS4]
      -  LoadFromIOInterface for TS1.
      -  It will return result of CryptoObjectHandleType.

**<SCT14_2_LoadFromIOInterfaceFailureUnknownIOI>**

| **<Objective>**
| Verify that LoadFromIOInterface() returning appropriate error for a unknown IO.

| **<Summary>**

| To test whether LoadFromIOInterface() returning appropriate error  for a unknown IO .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  LoadFromIOInterface for dummy IO without importing.
      -  It will return CryptoErrc::kUnreservedResource.

**<SCT14_3_LoadFromIOInterfaceFailureUnknownIOI>**

| **<Objective>**
| Verify that LoadFromIOInterface() returning appropriate error for an invalid IO.

| **<Summary>**

| To test whether LoadFromIOInterface() returning appropriate error for an invalid IO.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load a KeySlot using C1
      -  Valid KeySlot is loaded
   *  -  [TS2]
      -  Open the KeySlot from TS1
      -  Valid IOI is returned
   *  -  [TS3]
      -  Alter the Runtime Version of the IOI from TS2
      -  -
   *  -  [TS4]
      -  Call LoadFromIOInterface with the IOI from TS3
      -  It will return CryptoErrc::kModifiedResource.

**<SCT15_1_ImportToIOInterfaceSuccess>**

| **<Objective>**
| Verify that ImportToIOInterface() is successful if  IO provided to it is valid.

| **<Summary>**

| To test whether ImportToIOInterface() is successful if IO provided is Valid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create IO with AllocVolatileContainer() with ipc::crypto_providers::WOLFCRYPT_PROVIDER and 0 size.
      -  Volatile Conatiner created.
   *  -  [TS2]
      -  IsIOInterfaceValid for above TS1.
      -  returns true
   *  -  [TS3]
      -  ImportToIOInterface TS1 and srcObject S1).
      -  Import should be successful

**<SCT15_2_ImportToIOInterfaceFailureUnknownIOI>**

| **<Objective>**
| Verify that ImportToIOInterface() returning appropriate error if IO is unknown.

| **<Summary>**

| To test whether  ImportToIOInterface() returns appropriate error if IO is unknown.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Construct an IOI with an unknown Id.
      -
   *  -  [TS2]
      -  ImportToIOInterface TS1 and srcObject S1).
      -  It will return error CryptoErrc::kUnreservedResource.

**<SCT15_3_ImportToIOInterfaceFailureInvalidIOI>**

| **<Objective>**
| Verify that ImportToIOInterface() returning appropriate error if IO is invalid.

| **<Summary>**
| Verify whether ImportToIOInterface() returns appropriate error if IOI is invalid .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load a KeySlot using C1
      -  Valid KeySlot is loaded
   *  -  [TS2]
      -  Open the KeySlot from TS1
      -  Valid IOI is returned
   *  -  [TS3]
      -  Alter the Runtime Version of the IOI from TS2
      -
   *  -  [TS4]
      -  ImportToIOInterface with the IOI from TS3 and srcObject S1).
      -  It shall return error CryptoErrc::kModifiedResource.

**<SCT_16_1_InsertCryptoObjectSuccess>**

| **<Objective>**
| Verify that InsertCryptoObject() is successful for valid appropriate contentprops and data.

| **<Summary>**

| To test whether InsertCryptoObject() is successful if data provided is valid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  populate dummy contentprops and data.
      -  contentProps details updated so to insert for particular resourceID.
   *  -  [TS2]
      -  InsertCryptoObject with above TS1.
      -  It will return resourceID.

**<SCT_16_2_InsertCryptoObjectFailure>**

| **<Objective>**
| Verify that InsertCryptoObject() retuns error if size of  data provided in param. of InsertCryptoObject api is too large.

| **<Summary>**

| To test whether InsertCryptoObject() retuns appropriate error for invalid data provided.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  populate dummy contentprops and data and size 4kb.
      -  Invalid IO.
   *  -  [TS2]
      -  InsertCryptoObject with above TS1.
      -  It will return error CryptoErrc::kInsufficientCapacity.

**<SCT17_1_ExportCryptoObjectSuccess>**

| **<Objective>**
| Verify that ExportCryptoObject()  is successful if contentprops and data provided are valid.

| **<Summary>**

| To test proper encoded value for ExportCryptoObject  is retrived

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  populate dummy contentprops with C6.
      -
   *  -  [TS2]
      -  InsertCryptoObject with above TS1 contentprops and buffdata C7.
      -  Return resourceID for which contentProps and buffdata populated.
   *  -  [TS2]
      -  ExportCryptoObject with TS1 retrieved Resource and Serializable::kFormatDerEncoded format.
      -  Output of ExportCryptoObject shall be converted  toHex and matched against C8 and should be equal.

**<SCT17_2_ExportCryptoObjectFailure>**

| **<Objective>**
| Verify that ExportCryptoObject() not working if data has not been inserted .

| **<Summary>**

| To test whether ExportCryptoObject() returns appropriate error .

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  ExportCryptoObject with invalid Resource and Serializable::kFormatPemEncoded format.
      -  It will return error CryptoErrc::kUnsupportedFormat.
