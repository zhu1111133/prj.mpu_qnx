KeySlot
=======

.. test_spec:: KeySlot
   :status: accepted
   :id: TS_BT_KeySlot
   :links: TC_FLATCFG_KEYSTORE, TC_KEYS_ImportData
   :tests:
      SB_LIB_ARA_CRYPTO,
      SB_EXE_CRYPTO_DAEMON,
      SWS_CRYPT_10003,
      SWS_CRYPT_30400,
      SWS_CRYPT_30401,
      SWS_CRYPT_30402,
      SWS_CRYPT_30404,
      SWS_CRYPT_30407,
      SWS_CRYPT_30408,
      SWS_CRYPT_30409,
      SWS_CRYPT_30403,  
      SWS_CRYPT_EXT_00001,
      SWS_CRYPT_EXT_00002,
      SWS_CRYPT_EXT_00003,
      TPS_MANI_03271,
      PUB_KEYSLOT
   :tags: test_req_based

..
   Please note that, the tag added for this spec is not complete, added only for additional tests and after tags field was introduced in the process work instructions.
   More tags may be applicable. Remove this comment once applicable tags for all the tests are added.

Qualification tests in this test specification verify the API requirements for the implementation of the abstract class KeySlot.

| **<Pre-Conditions>**
|   1) Unmodified configuration as per test specification is deployed on the system
|   2) ECU started and AP machine booted with all configured apps running
|   3) KeyStorageProvider instantiated

| **<Configuration>**
|   C1) :ref:`TC_FLATCFG_KEYSTORE KeySlot Private Key`
|   C2) :ref:`TC_FLATCFG_KEYSTORE KeySlot Empty`
|   C3) :ref:`TC_FLATCFG_KEYSTORE KeySlot For Modifications`
|   C4) ara::core::InstanceSpecifier "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|   C5) :ref:`TC_KEYS_ImportData Session Object`
|   C6) :ref:`TC_KEYS_ImportData Symmetric Key`
|   C7) :ref:`TC_KEYS_ImportData Public Key`
|   C8) :ref:`TC_KEYS_ImportData Symmetric Key Extended Usage Flags`
|   C9) AlgId = "EDDSA/ED25519"
|   C10) Message = "AF82"
|   C11) Signature = "6291D657DEEC26024827E69C3ABE01A30CE548A284743A445E3680D7DB5AC3AC20FF9B538D16F290AE67F760984DC6594A7C15E9716ED28DC027BECEEA1EC40A"
|   C12) :ref:`TC_KEYS_ImportData Symmetric Key Different AlgID`
|   C13) :ref:`TC_FLATCFG_KEYSTORE KeySlot MachineType for ComSecOcToCryptoKeySlotMapping`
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
      "mObjectEncoding": "raw",
      "mSessionFlag": true,
      "mObject": "5468617473206d79204b756e67204675"
   }

| **<Current Limitations>**
|   1) Access control on KeySlots is not implemented. Thus kAccessViolation cannot be returned in such cases.
|   2) At the modification of a KeySlot, the KeySlot object on the library is not updated and thus will not reflect the latest status of the underlying KeySlot via the KeySlot::IsEmpty and KeySlot::GetContentProps APIs. In order to get the latest status, the KeySlot needs to be reloaded.

**<QT-1 : Load well-known KeySlot>**

| **<Objective>**
| Check the correct behavior of a loaded KeySlot object

| **<Summary>**
| Load an existing KeySlot and verify the properties of the KeySlot object. As well as the fit of the contents to perform a cryptographic operation.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C1 InstanceSpecifier
      -  Valid KeySlot is returned via unique_ptr
      -  SWS_CRYPT_30400, SWS_CRYPT_30402
   *  -  [TS2]
      -  Call GetPrototypedProps on the KeySlot
      -  Returned Result contains KeySlotPrototypeProps matching C1 PrototypeProps
      -  SWS_CRYPT_30407
   *  -  [TS3]
      -  Call IsEmpty on the KeySlot
      -  Shall return false
      -  SWS_CRYPT_30404
   *  -  [TS4]
      -  Call GetContentProps on the KeySlot
      -  Returned Result contains KeySlotContentProps matching C2 ContentProps
      -  SWS_CRYPT_30408
   *  -  [TS5]
      -  Load the key in a CryptoProvider according to C4. Create a SignerPrivateCtx according to C9. Use the loaded key and C10 to generate a signature.
      -  The returned signature shall match C11
      -  -    

**<QT-2 : Load empty KeySlot>**

| **<Objective>**
| Check the correct behavior of a loaded empty KeySlot object

| **<Summary>**
| Load an existing empty KeySlot and verify the properties of the KeySlot object.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C2 InstanceSpecifier
      -  Valid KeySlot is returned via unique_ptr
      -  SWS_CRYPT_30400, SWS_CRYPT_30402
   *  -  [TS2]
      -  Call GetPrototypedProps on the KeySlot
      -  Returned Result contains KeySlotPrototypeProps matching C2 InstanceSpecifier
      -  SWS_CRYPT_30407
   *  -  [TS3]
      -  Call IsEmpty on the KeySlot
      -  Shall return true
      -  SWS_CRYPT_30404
   *  -  [TS4]
      -  Call GetContentProps on the KeySlot
      -  An kEmptyContainer error shall be returned
      -  SWS_CRYPT_30408

**<QT-3 : Opening a well-known KeySlot>**

| **<Objective>**
| Check the correct behavior to open a well-known KeySlot

| **<Summary>**
| Load an existing KeySlot and open it

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C1 InstanceSpecifier
      -  Valid KeySlot is returned via unique_ptr
      -  -
   *  -  [TS2]
      -  Call Open on the KeySlot with default parameter
      -  Returned Result contains and IOInterface
      -  SWS_CRYPT_30409

**<QT-4 : Opening a KeySlot and subscribing for Update with no registered Observer**

| **<Objective>**
| Verify, that when a KeySlot is opened and subscribing for updates is active but no observer was registered an error shall be returned.

| **<Summary>**
| Load a KeySlot with a defined instance specifier, and open it with subscribeForUpdates flag as true.
| Verify if the generated errors are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C1 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Call Open API with subscribeForUpdates flag as true on the created KeySlot
      -  It shall return kInvalidUsageOrder
      -  SWS_CRYPT_30409

**<QT-5 : Opening a KeySlot multiple times writeable>**

| **<Objective>**
| Verify that Open KeySlot returns an error, if we attempt to open it writeable multiple times.

| **<Summary>**
| Load a KeySlot with a defined instance specifier, and open it with Writeable flag as true.
| Attempt to open it writeable a second time and verify if the generated errors are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C1 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Call Open API with writeable flag as true on the KeySlot
      -  It shall return a valid IOInterface.
      -  SWS_CRYPT_30409
   *  -  [TS3]
      -  Call Open API again with writeable flag as true on the KeySlot
      -  It shall return kBusyResource since the KeySlot is already opened writable.
      -  SWS_CRYPT_30409, SWS_CRYPT_EXT_00001

**<QT-6 : Opening a KeySlot which was modified>**

| **<Objective>**
| Verify that Open KeySlot returns an error, the KeySlot was modified after it was Loaded and before it was opened.

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Load a second KeySlot object with the same instance specifier
| Call Clear on the second KeySlot object
| Attempt to open the first KeySlot object and verify if the generated errors are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier 
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load a second instance of the KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlotObject is returned
      -  -
   *  -  [TS3]
      -  Call Clear on the KeySlot instance of TS2
      -  Result without error is returned
      -  -
   *  -  [TS4]
      -  Call Open on the KeySlot instance of TS1
      -  It shall return kModifiedResource
      -  SWS_CRYPT_30409

**<QT-7 : Clearing a KeySlot>**

| **<Objective>**
| Verify that KeySlot can be cleared.

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Call Clear on the KeySlot
| Check the state of the KeySlot via IsEmpty

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Call Clear on the KeySlot
      -  Result without error is returned
      -  SWS_CRYPT_EXT_00002
   *  -  [TS3]
      -  Call IsEmpty on the KeySlot
      -  True shall be returned
      -  -
   *  -  [TS4]
      -  Destroy the existing KeySlot instance and repeat TS1
      -  Valid KeySlot Object is returned
      -  SWS_CRYPT_30401
   *  -  [TS5]
      -  Repeat TS3 with the new KeySlot object.
      -  True shall be returned
      -  SWS_CRYPT_EXT_00002

**<QT-8 : Attempting to clear a KeySlot which is busy>**

| **<Objective>**
| Verify that a KeySlot cannot be cleared via the KeySlot instance, if a writeable IOInterface is associated with the KeySlot.

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Open the KeySlot writeable
| Verify, that Clear on the KeySlot returns the appropriate error

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C2 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Call Open on the KeySlot with the writable flag set to True
      -  Result containing a IOInterface shall be returned.
      -  -
   *  -  [TS3]
      -  Call Clear on the KeySlot
      -  A result containing a kBusyResource error shall be returned.
      -  SWS_CRYPT_EXT_00002, SWS_CRYPT_EXT_00001

**<QT-9 : Saving from a VolatileTrustedContainer to a KeySlot via SaveCopy>**

| **<Objective>**
| Verify that the content of a VolatileTrustedContainer can be saved to a KeySlot.

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Create a VolatileTrustedContainer and Import well-known data
| Save the contents of the VolatileTrustedContainer to the KeySlot via SaveCopy
| Verify, that KeySlot contains the expected content

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load a CryptoProvider as per C4. Allocate a VolatileTrustedContainer via the CryptoProvider. Import in the VolatileTrustedContainer C6 ASN
      -  Import shall return a Result without an error.
      -  -
   *  -  [TS3]
      -  Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2.
      -  A Result without error shall be returned.
      -  SWS_CRYPT_EXT_00003
   *  -  [TS4]
      -  Get the GetContentProps of the KeySlot via GetContentProps and compare them to C6
      -  The ContentProps shall match 
      -  SWS_CRYPT_EXT_00003

**<QT-10 : Saving from a KeySlot to another KeySlot via SaveCopy>**

| **<Objective>**
| Verify that the content of a KeySlot can be saved to another KeySlot.

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Open a second KeySlot with well-known data
| Save the contents of the second KeySlot to the first KeySlot via SaveCopy
| Verify, that KeySlot contains the expected content

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C1 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load KeySlot according to C2 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS3]
      -  Open the KeySlot from TS1.
      -  A Result containing a IOInterface shall be returned.
      -  -
   *  -  [TS4]
      -  Call SaveCopy on the KeySlot from TS2 with the IOInterface of TS3.
      -  A Result without error shall be returned.
      -  SWS_CRYPT_EXT_00003
   *  -  [TS5]
      -  Get the GetContentProps of the KeySlot from TS2 via GetContentProps and compare them to C2 ContentProps
      -  The ContentProps shall match 
      -  SWS_CRYPT_EXT_00003

**<QT-11 : Attempt to save from an empty container to a KeySlot via SaveCopy>**

| **<Objective>**
| Verify that the content of a VolatileTrustedContainer can be saved to a KeySlot.

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Open the KeySlot writeable
| Verify, that Clear on the KeySlot returns the appropriate error

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load a CryptoProvider as per C4. Allocate a VolatileTrustedContainer via the CryptoProvider.
      -  Allocate call shall return a Result containing a VolatileTrustedContainer
      -  -
   *  -  [TS3]
      -  Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2.
      -  A Result with a kEmptyContainer error shall be returned.
      -  SWS_CRYPT_EXT_00003

**<QT-12 : Attempt to save to a busy KeySlot via SaveCopy>**

| **<Objective>**
| Verify that SaveCopy does not allow to save to a KeySlot, if it is already associated with a writeable IOInterface.

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Create a VolatileTrustedContainer and Import well-known data
| Open the KeySlot writeable.
| Attempt to Save the contents of the VolatileTrustedContainer to the KeySlot via SaveCopy
| Verify, that the expected error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load a CryptoProvider as per C4. Allocate a VolatileTrustedContainer via the CryptoProvider. Import in the VolatileTrustedContainer C6
      -  Import shall return a Result without an error.
      -  -
   *  -  [TS3]
      -  Call Open on the KeySlot with the writable flag set to true.
      -  A Result with a IOInterface shall be returned
      -  -
   *  -  [TS4]
      -  Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2.
      -  A Result with a kBusyResource error shall be returned.
      -  SWS_CRYPT_EXT_00003, SWS_CRYPT_EXT_00001

**<QT-13 : Attempt to save a session object to a KeySlot via SaveCopy>**

| **<Objective>**
| Verify that SaveCopy does not allow to save to a KeySlot, if it the source contains a session object.

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Create a VolatileTrustedContainer and Import well-known data marked as session
| Attempt to Save the contents of the VolatileTrustedContainer to the KeySlot via SaveCopy
| Verify, that the expected error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load a CryptoProvider as per C4. Allocate a VolatileTrustedContainer via the CryptoProvider. Import in the VolatileTrustedContainer C5.
      -  Import shall return a Result without an error.
      -  -
   *  -  [TS3]
      -  Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2.
      -  A Result with a kIncompatibleObject error shall be returned.
      -  SWS_CRYPT_EXT_00003

**<QT-14 : Attempt to save a object to a KeySlot which does not allow the type via SaveCopy>**

| **<Objective>**
| Verify that SaveCopy does not allow to save to a KeySlot, if it the source object does not match the type restrictions of the KeySlot

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Create a VolatileTrustedContainer and Import well-known data typing the object incompatible with the KeySlot
| Attempt to Save the contents of the VolatileTrustedContainer to the KeySlot via SaveCopy
| Verify, that the expected error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load a CryptoProvider as per C4. Allocate a VolatileTrustedContainer via the CryptoProvider. Import in the VolatileTrustedContainer C7.
      -  Import shall return a Result without an error.
      -  -
   *  -  [TS3]
      -  Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2.
      -  A Result with a kContentRestrictions error shall be returned.
      -  SWS_CRYPT_EXT_00003

**<QT-15 : Saving an object to a KeySlot which does not allow the usageFlags via SaveCopy>**

| **<Objective>**
| Verify that SaveCopy does allow to save to a KeySlot, even if source object does not match the usageFlags restrictions of the KeySlot

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Create a VolatileTrustedContainer and Import well-known data with usageFlags incompatible with the KeySlot
| Attempt to Save the contents of the VolatileTrustedContainer to the KeySlot via SaveCopy
| Verify that no error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load a CryptoProvider as per C4. Allocate a VolatileTrustedContainer via the CryptoProvider. Import in the VolatileTrustedContainer C8.
      -  Import shall return a Result without an error.
      -  -
   *  -  [TS3]
      -  Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2.
      -  SaveCopy shall return a Result without an error
      -  SWS_CRYPT_EXT_00003

**<QT-16 : Saving an object to a KeySlot with different AlgId via SaveCopy>**

| **<Objective>**
| Verify that SaveCopy does allow to save to a KeySlot, even if source object does not match the AlgID of the KeySlot

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Create a VolatileTrustedContainer and Import well-known data with a different AlgID to the KeySlot
| Attempt to Save the contents of the VolatileTrustedContainer to the KeySlot via SaveCopy
| Verify that no error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load a CryptoProvider as per C4. Allocate a VolatileTrustedContainer via the CryptoProvider. Import in the VolatileTrustedContainer C12.
      -  Import shall return a Result without an error.
      -  -
   *  -  [TS3]
      -  Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2.
      -  SaveCopy shall return a Result without an error
      -  SWS_CRYPT_EXT_00003

**<QT-17 : Saving an object to a KeySlot with CryptoProvider fetched from MyProvider API>**

| **<Objective>**
| Verify whether MyProvider API of KeySlot returns a valid provider with which SaveCopy operation is perfomed for the KeySlot

| **<Summary>**
| Load a KeySlot with a defined instance specifier
| Create a VolatileTrustedContainer and Import well-known data with a different AlgID to the KeySlot
| Load the Crypto Provider with MyProvider API from the loaded KeySlot
| Attempt to Save the contents of the VolatileTrustedContainer to the KeySlot via SaveCopy
| Verify that no error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C3 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  -
   *  -  [TS2]
      -  Load a CryptoProvider with MyProvider API for the previously loaded KeySlot. Allocate a VolatileTrustedContainer via the CryptoProvider. Import in the VolatileTrustedContainer C12.
      -  Import shall return a Result without an error.
      -  SWS_CRYPT_10003, SWS_CRYPT_30403  
   *  -  [TS3]
      -  Call SaveCopy on the KeySlot with the IOInterface of the VolatileTrustedContainer from TS2.
      -  SaveCopy shall return a Result without an error
      -  SWS_CRYPT_EXT_00003

**<QT-18 : Loading a Machine type KeySlot>**

| **<Objective>**
| Verify whether LoadKeySlot operation on Machine type KeySlot is successful

| **<Summary>**
| Load a KeySlot with a defined machine type instance specifier
| Verify that Valid KeySlot Object is returned

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load KeySlot according to C13 InstanceSpecifier
      -  Valid KeySlot Object is returned
      -  TPS_MANI_03271

**<QT-19 : Attempt to save to a KeySlot more times than allowed via SaveCopy>**

| **<Objective>**
| Verify, that the number of updates allowed on a KeySlot is limited.

| **<Summary>**
| This test case is already defined as part of the :ref:`QT FlatCfg KeyStore` QT-10 : KeyStorageProvider - Modify a KeySlot in persistent Storage - Limited Number of Allowed Updates.
