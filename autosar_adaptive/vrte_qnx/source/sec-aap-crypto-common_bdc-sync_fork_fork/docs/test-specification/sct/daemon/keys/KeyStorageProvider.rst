KeyStorageProvider
==================

.. test_spec:: DaemonKeyStorageProvider
   :id: TS_SCT_DAEMON_KEYS_KEYSTORAGEPROVIDER
   :status: accepted
   :tests: SC_SVC_KEYS, SWS_CRYPT_EXT_00008, SWS_CRYPT_EXT_00009, SWS_CRYPT_EXT_00010

This component verify that the KeyStorageProvider and its functions properly handle and respond to errors.

| **<Pre-Conditions>**
|   1) KeyStorageProvider instantiated

| **<Configuration>**
|  C1) ara::core::InstanceSpecifier "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_aes128_1_symkey";
|  C2) ara::core::InstanceSpecifier  "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_aes128_1_copy";
|  C3) ara::core::InstanceSpecifier "an/unknown/keyslot"
|  C4) ara::core::InstanceSpecifier "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_EmptyFile"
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
|  C10) ara::core::InstanceSpecifier "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_HW_SymKeySlot"
|  C11) Hardware key slot file content:
   "metadataVersionNumber": 0,
   "mObjectUidQwordMs": 6,
   "mObjectUidQwordLs": 5,
   "mObjectUidVersionStamp": 0,
   "mObjectSize": 16,
   "mObjectType": "kSymmetricKey",
   "mAlgId": "AES-128"
   "mContentAllowedUsage": 3,
   "mObjectEncoding": "custom",
   "mSessionFlag": false,
   "mObject": "2b7e151628aed2a6abf7158809cf4f3c"
|  C12)Dynamic provider Lib ID  const ipc::crypto_providers::CryptoProviderId SAMPLE_PROVIDER_1 = 5U;
|  C13) "303381010082014783021bc784030115c785011086010187010188010c8901018a01008b105468617473206d79
        "204b756e67204675" the same as C16 with mObjectEncoding set to DER
|  C14)"303381010082014783021bc784030115c785011086010187010188010c8901038a01008b105468617473206d79
        "204b756e67204675" the same as C16 with mObjectEncoding set to CUSTOM
|  C15) ara::core::InstanceSpecifier HwInstanceClearKeySlot{
        "CryptoCTProcess/CryptoCTExecutable/RSCP_CryptoCTUser/RP_HW_SymKeySlot_Copy"};
|  C16) Custom Encoded object to be used 
      ara::core::Vector<uint8_t> der{0x30, 0x33, 0x81, 0x01, 0x00, 0x82, 0x01, 0x47, 0x83, 0x02, 0x1B,
                                     0xC7, 0x84, 0x03, 0x01, 0x15, 0xC7, 0x85, 0x01, 0x10, 0x86, 0x01,
                                     0x01, 0x87, 0x01, 0x01, 0x88, 0x01, 0x0C, 0x89, 0x01, 0x03, 0x8A,
                                     0x01, 0x00, 0x8B, 0x10, 0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D,
                                     0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
.. code-block:: json

   {
      "metadataVersionNumber": 0,
      "mObjectUidQwordMs": 71,
      "mObjectUidQwordLs": 7111,
      "mObjectUidVersionStamp": 71111,
      "mObjectSize": 16,
      "mObjectType": "kSymmetricKey",
      "mAlgId": "aes-128",
      "mContentAllowedUsage": 12,
      "mObjectEncoding": "custom",
      "mSessionFlag": false,
      "mObject": "5468617473206d79204b756e67204675"
   }

DER Encoded Object version with mObjectEncoded attribute set to CUSTOM format

.. code-block:: raw

   "303381010082014783021bc784030115c785011086010187010188010c8901038a01008b105468617473206d79204b756e67204675"

DER Encoded Object version with mObjectEncoded attribute set to DER format

.. code-block:: raw

   "303381010082014783021bc784030115c785011086010187010188010c8901018a01008b105468617473206d79204b756e67204675"

**<EphemeralKeyStorageImpl behavior from Dynamic Provider>**

| **<Description>**
| EphemeralKeyStorageImpl in the Dynamic Provider implement the interface EphemeralKeyStorage to handle all the 
| Runtime crypto objects which have RT_Hardware deployment only.

| **<Behavior>**
| EphemeralKeyStorageImpl has a static CryptoObject which simulate a behavior of Ephemeral Slot called mEphemeralObj
| and it's used in every operation involving the EphemeralKeyStorageImpl from KSP side and it will act as follows:
| - When creating an Ephemeral Slot , Copying or just importing to the Ephemeral slot, the incoming data will be set inside
|  mEphemeralObj.
| - When trying to export the content of the Ephemeral slot it will return the content stored inside mEphemeralObj and 
|  set the format attribute to be DER when Plain text format requested and CUSTOM when CUSTOM format is requested.
| - When clearing the content of the Ephemeral slot it will clear the content of the mEphemeralObj.
| - Other behavior like getting the content Props or checking if the Ephemeral slot is empty are not yet implemented
|  and they have no effect on mEphemeralObj.
| Based on this behavior, we can verify the if the KSP calls are correctly routed to the EphemeralKeyStorageImpl interface of
| the dynamic provider library.

**<PersistentKeyStorageImpl behavior from Dynamic Provider>**

| **<Description>**
| PersistentKeyStorageImpl in the Dynamic Provider implement the interface of PersistentKeyStorage to handle all the 
| key slots that have Hardware deployment and has a physical Hardware slot.

| **<Behavior>**
| PersistentKeyStorageImpl depend on the another stub called HardwareKeyStorageImpl to simulate the behavior of a real
| Hardware key slot through a static object from HardwareKeyStorageImpl created inside PersistentKeyStorageImpl.
| the behavior of the PersistentKeyStorageImpl
| - When Updating, Copying or importing to the Hardware key slot it will forward the incoming key slot data to
|  HardwareKeyStorageImpl and set the empty state of the key slot to be false.
| - When Checking for the empty state of the key slot, HardwareKeyStorageImpl will return the empty state of the key slot
|  through an interface called IsKeySlotEmpty().
| - When trying to clear the content of the key slot, an interface called clearKeySlotContent() from HardwareKeyStorageImpl
|  will clear the key slot content.
| - When exporting the content of the key slot, two interface from HardwareKeyStorageImpl called getKeySlotContentProps() and 
|  getKeySlotData() will return the content of the key slot and PersistentKeyStorageImpl will set the format of data to be 
|  RAW always in case of Plain text format requested and CUSTOM if requested format is CUSTOM.
| - When getting content props of the key slot, GetContentProps() interface will be called from HardwareKeyStorageImpl to get
|  key slot content props.
| Based on this behavior we can verify the KSP calls are correctly routed to the PersistentKeyStorageImpl interface 
| of the dynamic provider library when dealing with Hardware deployment key slots.

**<HardwareKeyStorageImpl from Dynamic Provider>**

| **<Description>**
| HardwareKeyStorageImpl is implemented to simulate the behavior of Hardware key slot in order to aid in evaluation of 
| PersistentKeyStorageImpl from the dynamic Provider.

| **<Behavior>**
| HardwareKeyStorageImpl use an CryptoObject instance as internal implementation of the key slot and implements interfaces
| that deals with setting, getting and clearing the content of that CryptoObject also has additional interface that return
| empty state of the key slot.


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

**<SCT1_4_ExportFromIOInterface_DynamicProvider_VolatileContainer_PlainTextFormat>**

| **<Objective>**
| Verify that ExportFromIOInterface() will work with the Runtime Hardware deployment and dynamic provider.

| **<Summary>**

| To test That ExportFromIOInterface() Will export content of a volatile Container requested in Plain text format.
| and also to check the calling sequence until reach the dynamic provider lib C12.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  create IO using AllocVolatileContainer with Provider ID C12, Deployment Type to be RT_Hardware and size 0.
      -  It will return the IOHandle for the Allocated Container.
   *  -  [TS2]
      -  Import to the created volatile container encoded object C12 using ImportToIOInterface().
      -  Returns Result object that has value of void.
   *  -  [TS3]
      -  Export the content of IO using ExportFromIOInterface() with the requested format to be DER.
      -  Output of the ExportFromIOInterface() shall be converted to hex and compared to C13.

**<SCT1_5_ExportFromIOInterface_DynamicProvider_VolatileContainer_CustomFormat>**

| **<Objective>**
| Use ExportFromIOInterface() to export custom encoding object with RT_Hardware deployment from its related
| Ephemeral storage in the Dynamic provider.

| **<Summary>**
| To test if the ExportFromIOInterface() will export encoded object using the Dynamic provider lib.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create IO using AllocVolatileContainer with Provider ID C12, Deployment Type to be RT_Hardware and size 0.
      -  It will return the IOHandle for the Allocated Container.
   *  -  [TS2]
      -  Import to the created volatile container encoded object C5 using ImportToIOInterface(). 
      -  Returns Result object that has value of void.
   *  -  [TS3]
      -  Export the content of IOHandle using ExportFromIOInterface() with the requested format to be CUSTOM.
      -  Output of the ExportFromIOInterface() shall be converted to hex and compared to C14.

**<SCT1_6_ExportFromIOInterface_DynamicProvider_KeySlot_PlainTextFormat>**

| **<Objective>**
| Use ExportFromIOInterface() to export the content of keyslot that has Hardware Deployment in RAW format.

| **<Summary>**
| To test if the ExportFromIOInterface() will export keyslot content using the Dynamic provider lib.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load the  Key slot specified in C10 using LoadKeySlot().
      -  It will return the KeySlot Handle ID for this key slot.
   *  -  [TS2]
      -  Open the KeySlot for write access using OpenKeySlot().
      -  it will return the IO interface handle for this key slot.
   *  -  [TS3]
      -  Check if the Returned IO interface for the Key slot valid or not.
      -  Returns true.
   *  -  [TS4]
      -  Import the Crypto object specified in C12 to the Key slot IO interface using ImportToIOInterface().
      -  Expect the import result to be true.
   *  -  [TS5]
      -  Export the content of IO interface using ExportFromIOInterface() with the requested format to be RAW.
      -  Output of the ExportFromIOInterface() shall be converted to hex and compared to C9.

**<SCT1_7_ExportFromIOInterface_DynamicProvider_KeySlot_CustomFormat>

| **<Objective>**
| Export the content of Hardware key slot registered for Dynamic Provider Lib 
| in a custom format encoding through ExportFromIOInterface().

| **<Summary>**
| To test if the ExportFromIOInterface() will get the content of the Hardware key slot using Dynamic Provider.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load the  Key slot specified in C10 using LoadKeySlot().
      -  It will return the KeySlot Handle ID for this key slot.
   *  -  [TS2]
      -  Open the KeySlot for write access using OpenKeySlot().
      -  it will return the IO interface handle for this key slot.
   *  -  [TS3]
      -  Check if the Returned IO interface for the Key slot valid or not.
      -  Returns true.
   *  -  [TS4]
      -  Import the Crypto object specified in C12 to the Key slot IO interface using ImportToIOInterface().
      -  Expect the import result to be true.
   *  -  [TS5]
      -  Export the content of IO interface using ExportFromIOInterface() with the requested format to be CUSTOM.
      -  Output of the ExportFromIOInterface() shall be converted to hex and compared to C14.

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

**<SCT3_3_GetCryptoObjectData_DynamicProvider_CustomFormat>**

| **<Objective>**
| Verify that GetCryptoObjectData() working with the HardwareEphemeralObject for RT_Hardware deployment.

| **<Summary>**
| To test GetCryptoObjectData() returns the Object Data from HardwareEphemeralObject instance.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a dummy content Props with RT_Hardware deployment , CUSTOM format and Provider C12.
      -  No Verification Criteria
   *  -  [TS2]
      -  InsertCryptoObject() using TS1 and C7.
      -  Insertion should be successful and returns resource ID.
   *  -  [TS3]
      -  GetCryptoObjectData() with the obtained resource ID.
      -  a valid object data should be returned successfully.
   *  -  [TS4]
      -  Compare the obtained data from TS3 and C7.
      -  They should be identical.




**<SCT3_4_GetCryptoObjectData_DynamicProvider_PlainTextFormat>**

| **<Objective>**
| Verify that GetCryptoObjectData() working with the HardwareEphemeralObject for RT_Hardware deployment and RAW format.

| **<Summary>**
| To test GetCryptoObjectData() returns the Object Data from HardwareEphemeralObject instance.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a dummy content Props with RT_Hardware deployment , RAW format and Provider C12.
      -  No Verification Criteria
   *  -  [TS2]
      -  InsertCryptoObject() using TS1 and C7.
      -  Insertion should be successful and returns resource ID.
   *  -  [TS3]
      -  GetCryptoObjectData() with the obtained resource ID.
      -  A valid object data should be returned successfully.
   *  -  [TS4]
      -  Compare the obtained data from TS3 and C7.
      -  They should be identical.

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
      -  It should be able to release the object by decrementing ref. count.

**<SCT4_2_ReleaseAllObject_HardwareDeployment>**

| **<Objective>**
| Verify ReleaseKeySlotObject() will remove the Hardware key slot entry 
| and destroy the HardwareRuntime Object.

| **<Summary>**
| To test if ReleaseKeySlotObject() will a valid Hardware Key slot.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  LoadKeySlot() using C10.
      -  It should return a valid Key slot Handle.
   *  -  [TS2]
      -  ReleaseKeySlotObject() with key slot handle from TS1.
      -  
   *  -  [TS3]
      -  OpenKeySlot() with the Key slot handle from TS1.
      -  It should fail to find the key slot.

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

**<SCT5_3_GetCryptoObjectContentProps_DynamicProvider_CustomFormat>**

| **<Objective>**
| Verify that GetCryptoObjectContentProps() will return the Content Props of Crypto Object
| using HardwareEphemeralObjectManager and HardwareEphemeralObject with RT_Hardware deployment.

| **<Summary>**
| To test that GetCryptoObjectContentProps() will obtain the content Props from HardwareEphemeralObject.

.. list-table::
   :header-rows: 1 
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create dummy CryptoObjectContentProps with RT_Hardware deployment, CUSTOM format and Provider C12.
      -  
   *  -  [TS2]
      -  InsertCryptoObject() with TS1 and C7.
      -  It should return valid Resource ID.
   *  -  [TS3]
      -  GetCryptoObjectContentProps() using Resource ID from TS2.
      -  It should return Content Props of that Resource ID.
   *  -  [TS4]
      -  Compare the returned and Obtained ContentProps.
      -  They should be equal.

**<SCT5_4_GetCryptoObjectContentProps_DynamicProvider_PlainTextFormat>**

| **<Objective>**
| Verify that GetCryptoObjectContentProps() will return the Content Props of Crypto Object
| using HardwareEphemeralObjectManager and HardwareEphemeralObject with RT_Hardware deployment.

| **<Summary>**
| To test that GetCryptoObjectContentProps() will obtain the content Props from HardwareEphemeralObject.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  InsertCryptoObject() with C7 and dummy CryptoObjectContentProps with RT_Hardware deployment, CUSTOM format and Provider C12.
      -  Insertion should be successful and returns Resource ID.
   *  -  [TS2]
      -  GetCryptoObjectContentProps() using Resource ID from TS1.
      -  It should return content Props of the Resource ID.
   *  -  [TS3]
      -  Compare the Obtained Content Props with the actual one from TS1
      -  They should be equal.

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
      -  It should return ipc::crypto_providers::DEFAULT_PROVIDER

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

**<SCT6_3_GetAssociatedProviderHandle_DynamicProvider>**

| **<Objective>**
| Verify that GetAssociatedProviderHandle() will get the ID of the dynamic provider.

| **<Summary>**
| To test GetAssociatedProviderHandle() will return the associated Dynamic provider with HW key slot.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  LoadKeySlot() with C10.
      -  It should return a valid key slot Handle.
   *  -  [TS2]
      -  GetAssociatedProviderHandle() with the Key slot handle from TS1.
      -  It should return the associated provider for the key slot.
   *  -  [TS3]
      -  Compare the retrieved provider ID with C12.
      -  They should be equal.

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
      -  AllocVolatileContainer with ipc::crypto_providers::DEFAULT_PROVIDER and 0 size.
      -  It will not create volatile container.
   *  -  [TS2]
      -  CloseIOInterface() for above IO.
      -  It should be successfully abe to get ContentPorps by calling this  GetIOInterfaceContentProps method.

**<SCT7_2_closeIOSuccess_DynamicProvider_RTHardwareDeployment>**

| **<Objective>**
| Verify that closing a certain volatile container will delete its respective EphemeralKeyStorage from dynamic provider library side
| and HardwareEphemeralObject inside the RuntimeKeyContainer.

| **<Summary>**
| To test if CloseIOInterface() will be successful if the IO is created by dynamic provider library.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a Crypto container props with RT_Hardware deployment and target provider to be as in C12.
      -  
   *  -  [TS2]
      -  Allocate a Volatile Container using the created container props in TS1 and size 0.
      -  It should return the IO interface for the created Volatile Container.
   *  -  [TS3]
      -  Check the validity of the created IO interface using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS4]
      -  Import to IO interface the Object in C5 using ImportToIOInterface().
      -  It should return true and import should be successful.
   *  -  [TS5]
      -  Close the IO interface using CloseIOInterface() and check the if the closing was successful by calling GetIOInterfaceContentProps().
      -  It should return false.

**<SCT7_3_closeIOSuccess_DynamicProvider_KeySlot_HardwareDeployment>**

| **<Objective>**
| Verify closing the IO interface for Hardware key slot created by the Dynamic provider library.

| **<Summary>**
| To test if CloseIOInterface() will be successful for Hardware key slot created by dynamic provider library.


.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  load the Hardware Key slot specified in C10.
      -  It should return key slot handle.
   *  -  [TS2]
      -  Create an IO itnterface handle using the Key slot handle obtained from TS1 and check it's validity.
      -  It should return true for a valid IO interface.
   *  -  [TS3]
      -  Close the IO interface using CloseIOInterface() and check the if the closing was successful by calling GetIOInterfaceContentProps().
      -  It should return false.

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
      -  AllocVolatileContainer with ipc::crypto_providers::DEFAULT_PROVIDER and 0 size.
      -  It will create Volatile container.
   *  -  [TS2]
      -  IsIOInterfaceValid() with above IO is Successful.
      -  true should be returned.

**<SCT8_2_IOValidUnknownIoi>**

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

**<SCT9_4_SetIOInterfaceDataSuccess_DynamicProvider_VolatileContainer_RTHardwareDeployment>**

| **<Objective>**
| Verify SetIOInterfaceData() to set the data of a volatile container with RT_Hardware Deployment
| and interactions with the dynamic provider library.

| **<Summary>**
| To test the SetIOInterfaceData() interactions with the dynamic provider library and handling of RT_Hardware deployment objects.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a crypto container props with RT_Hardware Deployment and target provider to be C12.
      -  
   *  -  [TS2]
      -  Allocate a Volatile Container with Container props created in TS1 and size 0.
      -  It should return the Value of IO interface of the volatile container.
   *  -  [TS3]
      -  Check the Validity of the IO interface obtained using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS4]
      -  Create a crypto Object with dummy data and use the same container props in TS1.
      -  
   *  -  [TS5]
      -  Assign the crypto Object to the Volatile Container using SetIOInterfaceData().
      -  It should return a result object that has true value.
   *  -  [TS6]
      -  Call GetIOInterfaceContentProps() to make sure that IO interface data has been updated.
      -  It should return a result object that has value.

**<SCT9_5_SetIOInterfaceDataSuccess_DynamicProvider_KeySlot_HardwareDeployment>**

| **<Objective>**
| Verify the usage SetIOInterfaceData() with a HW key slot assigned for dynamic provider library.

| **<Summary>**
| To test the interaction between SetIOInterfaceData() and dynamic provider library specifically for HW key slot.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load the Hardware key slot specified in C10.
      -  It should return the value of key slot Handle.
   *  -  [TS2]
      -  Open the key slot for write access using OpenKeySlot().
      -  It should return the IO interface for the HW key slot.
   *  -  [TS3]
      -  Check the validity of the IO interface obtained using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS4]
      -  Create a Crypto object using Data specified C7 and dummy content Props that has Target Provider to be C12 and Hardware deployment.
      -  
   *  -  [TS5]
      -  Assign the crypto Object to the Volatile Container using SetIOInterfaceData().
      -  It should return a result object that has true value.
   *  -  [TS6]
      -  Call GetIOInterfaceContentProps() to make sure that IO interface data has been updated.
      -  It should return a result object that has value.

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

**<SCT11_4_GetIOInterfaceContentProps_DynamicProvider_KeySlot>**

| **<Objective>**
| Test retrieving the content Pros of Hardware key slot managed by the Dynamic provider Library through PersistentKeyStorage APIs.

| **<Summary>**
| Test GetIOInterfaceContentProps() interactions with the dynamic provider library.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load the Hardware key slot specified in C10.
      -  It should return the Key slot Handle.
   *  -  [TS2]
      -  Open the Key slot loaded in TS1 for write access.
      -  It should return IO interface for the key slot.
   *  -  [TS3]
      -  Get the Content Props of the Key slot using IO interface obtained in TS3.
      -  It should return Result object contains the Content Props.
   *  -  [TS4]
      -  Compare the content of the Key slot with the C11.
      -  they should be equal.

**<SCT11_5_GetIOInterfaceContentProps_DynamicProvider_VolatileContainer>**

| **<Objective>**
| Test retrieving the content Pros of  Volatile Container with RT_Hardware deployment 
| managed by the Dynamic provider Library through EphemeralKeyStorage APIs.

| **<Summary>**
| Test GetIOInterfaceContentProps() interactions with the dynamic provider library.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a Crypto Container props with RT_Hardware deployment, CUSTOM format and Target provider to be C12.
      -  
   *  -  [TS2]
      -  Allocate a volatile container using Container Props created in TS1.
      -  It should return Valid IO interface.
   *  -  [TS3]
      -  Check the validity of IO interface using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS4]
      -  Import to the obtained IO interface the crypto object specified in C14.
      -  Import result should be successful.
   *  -  [TS5]
      -  Get the content Props of IO interface using GetIOInterfaceContentProps().
      -  It should retrieve successfully the content Props of Volatile Container.
   *  -  [TS6]
      -  Compare the content Props obtained with the actual Content Props of the Crypto Object.
      - they should be equal.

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

**<SCT12_4_SaveCryptoObject_DynamicProvider_RTHardwareDeployment>**

| **<Objective>**
| Verify that SaveCryptoObject is successful with RT_Hardware deployment and dynamic provider.

| **<Summary>**
| To test that SaveCryptoObject is successful with RT_Hardware deployment and dynamic provider.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a CryptoObjectContainerProps with RT_Hardware deployment, RAW format and dynamic provider library specified in C12.
      -  
   *  -  [TS2]
      -  Allocate a Volatile Container using TS1 and size 0.
      -  Is should return a valid IOI.
   *  -  [TS3]
      -  Check the validity of the returned IOI using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS4]
      -  Create a dummy content Props with RT_Hardware deployment, RAW format and Provider C12.
      -  
   *  -  [TS5]
      -  InsertCryptoObject() using C7 and TS4.
      -  It should return a valid resource ID.
   *  -  [TS6]
      -  SaveCryptoObject() with TS2 IOI and resourceID from TS5.
      -  It should be able to save crypto object in IOI.
   *  -  [TS7]
      -  Export the content of volatile container using ExportFromIOInterface() and IOI from TS2.
      -  It should retrieve the content successfully.
   *  -  [TS8]
      -  Compare the IOI content with C8.
      -  They should be identical.

**<SCT12_5_SaveCryptoObject_DynamicProvider_HardwareDeployment>**

| **<Objective>**
| Verify that SaveCryptoObject is successful with Hardware deployment and dynamic provider.

| **<Summary>**
| To test that SaveCryptoObject is successful with Hardware deployment and dynamic provider.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a dummyContentProps with Hardware deployment , RAW format and Target provider to be C12.
      -  
   *  -  [TS2]
      -  InsertCryptoObject() with TS1 and any dummyCryptoObjectData of size 16.
      -  It should return Resource ID.
   *  -  [TS3]
      -  LoadKeySlot() with C10.
      -  It should return Key slot handle.
   *  -  [TS4]
      -  Open the key slot with write access using OpenKeySlot().
      -  It should return a valid IOI for the key slot.
   *  -  [TS5]
      -  Check the validity of the obtained IOI from TS4 using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS6]
      -  SaveCryptoObject() using IOI and Resource ID from TS2.
      -  It should save the Crypto object to the key slot.
   *  -  [TS7]
      -  Export the content of key slot using ExportFromIOInterface() and IOI from TS4.
      -  It should retrieve the content successfully.
   *  -  [TS8]
      -  Compare the IOI content with C8.
      -  They should be identical.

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
      -  Create IO with AllocVolatileContainer() with ipc::crypto_providers::DEFAULT_PROVIDER and 0 size.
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

**<SCT13_3_AllocVolatileContainer_DynamicProvider_RTHardwareDeployment>**

| **<Objective>**
| Verify that AllocVolatileContainer() is successfully able to create valid IO with RT_Hardware deployment and dynamic provider.

| **<Summary>**
| To test AllocVolatileContainer() can allocate a volatile container with RT_Hardware deployment and interacting with the dynamic provider.

.. list-table:: 
   :header-rows: 1
   :stub-columns: 1
   :widths: 5 25 25

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create IO using AllocVolatileContainer() with RT_Hardware deployment and Provider to be C12.
      -  It should return a valid IOI for the allocated container.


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
      -  Create IO with AllocVolatileContainer() with ipc::crypto_providers::DEFAULT_PROVIDER and 0 size.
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

**<SCT14_4_LoadFromIOInterface_DynamicProvider_KeySlot_HWDeployment>**

| **<Objective>**
| Verify the loading of IO interface content to RuntimeKeyContainer and its related
| key handler from the Dynamic Provider library.

| **<Summary>**
| to test the handling between the LoadFromIOInterface() and Dynamic Provider library when loading 
| HW key slot has Hardware deployment type.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load the HW key slot C10 using LoadKeySlot().
      -  It will return KeySlot Handle for loaded key slot.
   *  -  [TS2]
      -  Using the Key slot Handle obtained in TS2, create an IO interface and check its Validity.
      -  Use IsIOInterfaceValid() to check the IO interface and it should return true.
   *  -  [TS3]
      -  Using the IO interface obtained in TS2, load the Key slot using LoadFromIOInterface().
      -  It should load the Key slot successfully.

**<SCT14_5_LoadFromIOInterface_VolatileContainer_RTHardwareDeployment>**

| **<Objective>**
| Test Loading from IO interface for Hardware key slot content registered for Dynamic provider.

| **<Summary>**
| Verify the loading of the content Hardware key slot and its interaction with the dynamic provider 
| specifically the PersistentKeyStorage.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a crypto container props with RT_Hardware deployment, RAW format and target provide is set to C12.
      -  
   *  -  [TS2]
      -  Allocate a volatile container using container Props created in TS1 and size 0.
      -  It should return IO interface of the created container.
   *  -  [TS3]
      -  Check the validity of the returned IO interface using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS4]
      -  Import to IO interface the object specified in C5.
      -  it should return true.
   *  -  [TS5]
      -  Load the content of IO interface using LoadFromIOInterface().
      -  It should return Runtime Instance of the loaded IOI.
   *  -  [TS6]
      -  Compare the returned Runtime Instance with the one inside IO interface.
      -  they should be equal.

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
      -  Create IO with AllocVolatileContainer() with ipc::crypto_providers::DEFAULT_PROVIDER and 0 size.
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

**<SCT15_4_ImportToIOInterface_DynamicProvider_VolatileContainer_CustomFormat>**

| **<Objective>**
| Import Custom encoded Crypto object to a volatile container which its target provider is C12 
| using ImportToIOInterface().

| **<Summary>**
| To verify that ImportToIOInterface() will import using the Dynamic provider related key handler.

.. list-table:: 
   :header-rows: 
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Allocate a volatile Container with RT_Hardware deployment, CUSTOM format and its target provider is C12.
      -  It will return IO interface of the volatile Container.
   *  -  [TS2]
      -  Check if the returned IO interface from TS1 is valid or not using IsIOInterfaceValid().
      -  It will return true for valid IO interface handle.
   *  -  [TS3]
      -  Import to the obtained IO interface the Crypto object C14.
      -  Import result should be true.

**<SCT15_5_ImportToIOInterface_DynamicProvider_VolatileContainer_PlainTextFormat>**

| **<Objective>**
| To verify the import process of a crypto Object with RT_Hardware deployment, RAW format and its
| Target Provider is the dynamic provider lib in C12 and usage of the HardwareEphemeralObject.

| **<Summary>**
| to test ImportToIOInterface for RT_Hardware deployment Object and the handling of the EphemeralKeyStorage 
| of the Dynamic provider.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Allocate a volatile Container with RT_Hardware deployment, RAW format and its target provider is C12.
      -  It will return IO interface of the volatile Container.
   *  -  [TS2]
      -  Check if the returned IO interface from TS1 is valid or not using IsIOInterfaceValid().
      -  It will return true for valid IO interface handle.
   *  -  [TS3]
      -  Import the Crypto object C5 to the obtained IO interface.
      -  Import result should be true.

**<SCT15_6_ImportToIOInterface_DynamicProvider_KeySlot>**

| **<Objective>**
| To verify the import functionaliy for Hardware key slot from Dynamic provider and 
| usage of PersistentKeyStorage to modify the content of the key slot.

| **<Summary>**
| to test ImportToIOInterface() handling for HW key slot and Dynamic provider lib.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Load the HW key slot C10 using LoadKeySlot().
      -  It will return KeySlot Handle for loaded key slot.
   *  -  [TS2]
      -  Open the Key slot for write access modification using OpenKeySlot().
      -  It will return the IO interface for the KeySlot.
   *  -  [TS3]
      -  Check the validity of the obtained IO interface from TS2 using IsIOInterfaceValid().
      -  It will return true.
   *  - [TS4]
      - Import the Crypto object C12 to the obtained IO interface for the HW key slot.
      - Import result should be true.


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

**<SCT_16_3_InsertCryptoObject_DynamicProvider_RTHardwareDeployment>**

| **<Objective>**
| Verify that InsertCryptoObject() is successful in inserting crypto object with RT_Hardware deployment and target provider is
| dynamic provider library.

| **<Summary>**
| To test if the InsertCryptoObject() is successful with RT_Hardware deployment crypto object and interacting with dynamic provider.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a dummy CryptoMaterialContentPropertiesType with RT_Hardware deployment and Dynamic provider specified in C12.
      -  
   *  -  [TS2]
      -  Create a dummy dummyCryptoObjectData 
      -  
   *  -  [TS3]
      -  InsertCryptoObject() using TS1 and TS2.
      -  It should return resource ID.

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

**<SCT17_3_ExportCryptoObject_RTHardwareDeployment_PlaintextFormat>**

| **<Objective>**
| Verify ExportCryptoObject() will export a crypto object with RT_Hardware deployment and interacting
| with the Dynamic Provider through the EphemeralKeyStorage.

| **<Summary>**
| to test that ExportCryptoObject() interaction with the dynamic provider and HardwareEphemeralObject.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Creating a dummy Crypto Content Props with RT_Hardware deployment, CUSTOM format, provider C12 and using C6.
      -  
   *  -  [TS2]
      -  InsertCryptoObject() using TS1 and C7.
      -  IT should return a resource ID for the inserted object.
   *  -  [TS3]
      -  ExportCryptoObject() with resource ID from TS2 and request DER format.
      -  Exporting the object should be successful.
   *  -  [TS4]
      -  Convert the exported object to hex and compare it with C13.
      -  They should be equal.

**<SCT17_4_ExportCryptoObject_RTHardwareDeployment_CustomFormat>**

| **<Objective>**
| Verify ExportCryptoObject() will export a crypto object with RT_Hardware deployment and interacting
| with the Dynamic Provider through the EphemeralKeyStorage.

| **<Summary>**
| to test that ExportCryptoObject() interaction with the dynamic provider and HardwareEphemeralObject.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Creating a dummy Crypto Content Props with RT_Hardware deployment, RAW format, provider C12 and using C6.
      -  
   *  -  [TS2]
      -  InsertCryptoObject() using TS1 and C7.
      -  IT should return a resource ID for the inserted object.
   *  -  [TS3]
      -  ExportCryptoObject() with resource ID from TS2 and request DER format.
      -  Exporting the object should be successful.
   *  -  [TS4]
      -  Convert the exported object to hex and compare it with C14.
      -  They should be equal.

**<SCT18_1_GetKeySlotContentProps_HardwareDeployment>**

| **<Objective>**
| To Verify that GetKeySlotContentProps() will get the content Props from HardwareRuntimeObject.

| **<Summary>**
| To test GetKeySlotContentProps() will return a valid content Props for HW key slot.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  LoadKeySlot() with C10 to load the HW key slot.
      -  It should return key slot handle.
   *  -  [TS2]
      -  GetKeySlotContentProps() with the obtained key slot handle from TS1.
      -  It should retreive Content Props successfully.

**<SCT19_1_SaveCopyToKeySlot_DynamicProvider_CustomFormat>**

| **<Objective>**
| Verify that SaveCopyToKeySlot() will update a HW key slot using Dynamic provider and PersistentKeyStorage.

| **<Summary>**
| To Test if SaveCopyToKeySlot() will save a crypto Object in to Hardware key slot registered in dynamic Provider lib.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a Crypto container Props with Hardware deployment, CUSTOM format and Provider C12.
      -  
   *  -  [TS2]
      -  AllocVolatileContainer() using the container Props from TS1.
      -  It should return a valid IOI for the created volatile container.
   *  -  [TS3]
      -  Check the validity of the obtained IOI using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS4]
      -  ImportToIOInterface() using C12 and IOI from TS2.
      -  Import should be successful.
   *  -  [TS5]
      -  LoadKeySlot() with C10.
      -  It should return key slot handle.
   *  -  [TS6]
      -  SaveCopyToKeySlot() using the key slot handle and IOI from TS2.
      -  Copying should be successful.
   *  -  [TS7]
      -  Create an IOI using the obtained key slot handle and check it using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS8]
      -  ExportFromIOInterface() using the created IOI in TS7 request CUSTOM format.
      -  It should export the content of the key slot successfully.
   *  -  [TS9]
      -  Convert the exported content to hex and compare it with C14.
      -  They should be equal.

**<SCT19_2_SaveCopyToKeySlot_DynamicProvider_PlainTextFormat>**

| **<Objective>**
| Verify that SaveCopyToKeySlot() will update a HW key slot using Dynamic provider and PersistentKeyStorage.

| **<Summary>**
| To Test if SaveCopyToKeySlot() will save a crypto Object in to Hardware key slot registered in dynamic Provider lib.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a Crypto container Props with Hardware deployment, RAW format and Provider C12.
      -  
   *  -  [TS2]
      -  AllocVolatileContainer() using the container Props from TS1.
      -  It should return a valid IOI for the created volatile container.
   *  -  [TS3]
      -  Check the validity of the obtained IOI using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS4]
      -  ImportToIOInterface() using C12 and IOI from TS2.
      -  Import should be successful.
   *  -  [TS5]
      -  LoadKeySlot() with C10.
      -  It should return key slot handle.
   *  -  [TS6]
      -  GetAssociatedProviderHandle() for the slotId loaded in TS5.
      -  It should return C12.
   *  -  [TS7]
      -  SaveCopyToKeySlot() using the key slot handle and IOI from TS2.
      -  Copying should be successful.
   *  -  [TS8]
      -  Create an IOI using the obtained key slot handle and check it using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS9]
      -  ExportFromIOInterface() using the created IOI in TS8 and request RAW format.
      -  It should export the content of the key slot successfully.
   *  -  [TS10]
      -  Convert the exported content to hex and compare it with C8.
      -  They should be equal.     

**<SCT19_3_SaveCopyToKeySlotFailure_RT_HardwareDeployment>**

| **<Objective>**
| Verify SaveCopyToKeySlot() will fails with RT_Hardware deployment Crypto Object.

| **<Summary>**
| To test if the SaveCopyToKeySlot() will fails for invalid deployment type.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a Crypto container Props with RT_Hardware deployment, CUSTOM format and Provider C12.
      -  
   *  -  [TS2]
      -  AllocVolatileContainer() using the container Props from TS1.
      -  It should return a valid IOI for the created volatile container.
   *  -  [TS3]
      -  Check the validity of the obtained IOI using IsIOInterfaceValid().
      -  It should return true.
   *  -  [TS4]
      -  ImportToIOInterface() using C12 and IOI from TS2.
      -  Import should be successful.
   *  -  [TS5]
      -  LoadKeySlot() with C10.
      -  It should return key slot handle.
   *  -  [TS6]
      -  SaveCopyToKeySlot() using the key slot handle and IOI from TS2.
      -  It should fails due to incompatible source deployment type.

**<SCT20_1_ClearKeySlot_DynamicProvider>**

| **<Objective>**
| Verify that ClearKeySlot() will clear the content and bin file of hardware key slot
| assigned for dynamic provider.

| **<Summary>**
| To test ClearKeySlot() working with a valid key slot handle.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  LoadKeySlot() using C15.
      -  It should return the key slot handle
   *  -  [TS2]
      -  ClearKeySlot() using the obtained key slot handle from TS1.
      -  It should clear key slot successful.
   *  -  [TS3]
      -  OpenKeySlot() with the cleared key slot handled.
      -  It should fails to open the key slot.

**<SCT23_1_LoadAllKeySlots_DynamicProvider>**

| **<Objective>**
| Verify LoadAllKeySlots() will load all the key slot associated with the dynamic provider C12.

| **<Summary>**
| To test key slot loading for dynamic Provider library.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  LoadAllKeySlots() with provider ID in C12.
      -  Loading result should be successful.
