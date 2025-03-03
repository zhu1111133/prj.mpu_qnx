IOInterface
===========

.. test_spec:: IOInterface
	:id: TS_BT_IOInterface
	:status: accepted
	:tests: SB_LIB_ARA_CRYPTO,SB_EXE_CRYPTO_DAEMON,SWS_CRYPT_40947, SWS_CRYPT_40948, SWS_CRYPT_40949, SWS_CRYPT_40950, SWS_CRYPT_40951, SWS_CRYPT_40952, SWS_CRYPT_40953, SWS_CRYPT_40954, SWS_CRYPT_40955, SWS_CRYPT_40956, SWS_CRYPT_40957, SWS_CRYPT_10819, SWS_CRYPT_10813, SWS_CRYPT_10812, SWS_CRYPT_10817, SWS_CRYPT_10822, SWS_CRYPT_10818, SWS_CRYPT_10816, SWS_CRYPT_10815, SWS_CRYPT_10814, SWS_CRYPT_10823, SWS_CRYPT_10821, SWS_CRYPT_10811, SWS_CRYPT_10851, SWS_CRYPT_10853, SWS_CRYPT_04208, SWS_CRYPT_20730, SWS_CRYPT_04204, SWS_CRYPT_30115

Qualification tests in this test specification verify the functional requirements for IOInterface.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|  C2) :ref:`KeySlot-1`
|  C3) :ref:`KeySlot-2`
|  C4) :ref:`KeyData-21`
|  C5) :ref:`KeyData-27`
|  C6) :ref:`KeySlot-3`
|  C7) CryptoAlgId = “KEYWRAP/AES-128”

| **<Common test steps>**
|  CTS1) Load crypto provider using InstanceSpecifier from C1)
|  CTS2) Load key storage provider
|  CTS3) LoadKeySlot from C2), open it and load the SymmetricKey from it
|  CTS4) CreateSymmetricKeyWrapperCtx with C7) using CryptoProvider from CTS1)
|  CTS5) SetKey() from CTS3) to SymmetricKeyWrapperCtx from CTS4)

**<QT-1 : empty IOInterface>**

| **<Objective>**
| Verify correct behaviour of empty IOInterface.

| **<Summary>**
| Load and open an empty keyslot, then check if all IOInterface properties have the expected values.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  AllocVolatileContainer() with capacity=1024 using CryptoProvider from CTS1)
      -  No errors and valid VolatileTrustedContainer instance returned
      -  SWS_CRYPT_04208
   *  -  [TS2]
      -  GetIOInterface() from VolatileTrustedContainer from [TS1]
      -  No errors and valid IOInterface instance returned
      -  SWS_CRYPT_10853
   *  -  [TS3]
      -  Call GetAllowedUsage() on IOInterface from [TS2]
      -  kAllowPrototypedOnly returned
      -  SWS_CRYPT_10819, SWS_CRYPT_40947
   *  -  [TS4]
      -  Call GetCapacity() on IOInterface from [TS2]
      -  capacity from [TS1] returned
      -  SWS_CRYPT_10813, SWS_CRYPT_40948
   *  -  [TS5]
      -  Call GetCryptoObjectType() on IOInterface from [TS2]
      -  CryptoObjectType::kUndefined returned
      -  SWS_CRYPT_10812, SWS_CRYPT_40949
   *  -  [TS6]
      -  Call GetPayloadSize() on IOInterface from [TS2]
      -  0 returned
      -  SWS_CRYPT_10817, SWS_CRYPT_40950
   *  -  [TS7]
      -  Call GetPrimitiveId() on IOInterface from [TS2]
      -  kAlgIdUndefined returned
      -  SWS_CRYPT_10822, SWS_CRYPT_40951
   *  -  [TS8]
      -  Call GetTypeRestriction() on IOInterface from [TS2]
      -  CryptoObjectType::kUndefined returned
      -  SWS_CRYPT_10818, SWS_CRYPT_40952
   *  -  [TS9]
      -  Call IsObjectSession() on IOInterface from [TS2]
      -  false returned
      -  SWS_CRYPT_10815, SWS_CRYPT_40954
   *  -  [TS10]
      -  Call IsValid() on IOInterface from [TS2]
      -  true returned
      -  SWS_CRYPT_10823, SWS_CRYPT_40955
   *  -  [TS11]
      -  Call IsVolatile() on IOInterface from [TS2]
      -  true returned
      -  SWS_CRYPT_10814, SWS_CRYPT_40956
   *  -  [TS12]
      -  Call IsWritable() on IOInterface from [TS2]
      -  true returned
      -  SWS_CRYPT_10821, SWS_CRYPT_40957
   *  -  [TS13]
      -  Let the volatile container go out of scope
      -  The destructor of VolatileTrustedContainer is called.
      -  SWS_CRYPT_10851

**<QT-2 : IOInterface from VolatileTrustedContainer>**

| **<Objective>**
| Verify correct behaviour of a IOInterface created from a VolatileTrustedContainer.

| **<Summary>**
| ImportSecuredobject() into a IOInterface created from a VolatileTrustedContainer and check that the IOInterface has all expected properties.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  AllocVolatileContainer() with capacity=1024 using CryptoProvider from CTS1)
      -  No errors and valid VolatileTrustedContainer instance returned
      -  SWS_CRYPT_04208
   *  -  [TS2]
      -  GetIOInterface() from VolatileTrustedContainer from [TS1]
      -  No errors and valid IOInterface instance returned
      -  SWS_CRYPT_10853
   *  -  [TS3]
      -  ImportSecuredObject() using IOInterface from [TS2], secured data from C4) and SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_20730, SWS_CRYPT_04204
   *  -  [TS4]
      -  Call GetAllowedUsage() on IOInterface from [TS2]
      -  Value of mContentAllowedUsage from C4) returned
      -  SWS_CRYPT_10819, SWS_CRYPT_40947
   *  -  [TS5]
      -  Call GetCapacity() on IOInterface from [TS2]
      -  capacity from [TS1] returned
      -  SWS_CRYPT_10813, SWS_CRYPT_40948
   *  -  [TS6]
      -  Call GetCryptoObjectType() on IOInterface from [TS2]
      -  Value of mObjectType from C4) returned
      -  SWS_CRYPT_10812, SWS_CRYPT_40949
   *  -  [TS7]
      -  Call GetPayloadSize() on IOInterface from [TS2]
      -  Value of mObjectSize from C4) returned
      -  SWS_CRYPT_10817, SWS_CRYPT_40950
   *  -  [TS8]
      -  Call GetPrimitiveId() on IOInterface from [TS2]
      -  Value of mAlgId from C4) returned(Hint: see ConvertToAlgId/ConvertToAlgName)
      -  SWS_CRYPT_10822, SWS_CRYPT_40951
   *  -  [TS9]
      -  Call GetTypeRestriction() on IOInterface from [TS2]
      -  CryptoObjectType::kUndefined returned
      -  SWS_CRYPT_10818, SWS_CRYPT_40952

**<QT-3 : IOInterface from KeySlot>**

| **<Objective>**
| Verify correct behaviour of a IOInterface created from a KeySlot.

| **<Summary>**
| ImportSecuredobject() into a IOInterface created from a KeySlot and check that the IOInterface has all expected properties.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  LoadKeySlot() using KeyStorageProvider from CTS2) and InstanceSpecifier from C3) keyslot
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30115
   *  -  [TS2]
      -  Clear() the keyslot from [TS1] to make it empty
      -  No errors
      -
   *  -  [TS3]
      -  Open() keyslot from [TS1] with subscribeForUpdates = false and writeable = true
      -  No errors and valid IOInterface instance returned
      -
   *  -  [TS4]
      -  Call GetAllowedUsage() on IOInterface from [TS3]
      -  kAllowPrototypedOnly returned
      -  SWS_CRYPT_10819, SWS_CRYPT_40947
   *  -  [TS5]
      -  Call GetCapacity() on IOInterface from [TS3]
      -  Value of PrototypeProps.SlotCapacity from keyslot C3) returned
      -  SWS_CRYPT_10813, SWS_CRYPT_40948
   *  -  [TS6]
      -  Call GetCryptoObjectType() on IOInterface from [TS3]
      -  CryptoObjectType::kUndefined returned
      -  SWS_CRYPT_10812, SWS_CRYPT_40949
   *  -  [TS7]
      -  Call GetPayloadSize() on IOInterface from [TS3]
      -  0 returned
      -  SWS_CRYPT_10817, SWS_CRYPT_40950
   *  -  [TS8]
      -  Call GetPrimitiveId() on IOInterface from [TS3]
      -  kAlgIdUndefined returned
      -  SWS_CRYPT_10822, SWS_CRYPT_40951
   *  -  [TS9]
      -  Call GetTypeRestriction() on IOInterface from [TS3]
      -  CryptoObjectType::kUndefined returned
      -  SWS_CRYPT_10818, SWS_CRYPT_40952
   *  -  [TS10]
      -  Call IsObjectSession() on IOInterface from [TS3]
      -  false returned
      -  SWS_CRYPT_10815, SWS_CRYPT_40954
   *  -  [TS11]
      -  Call IsValid() on IOInterface from [TS3]
      -  true returned
      -  SWS_CRYPT_10823, SWS_CRYPT_40955
   *  -  [TS12]
      -  Call IsVolatile() on IOInterface from [TS3]
      -  false returned
      -  SWS_CRYPT_10814, SWS_CRYPT_40956
   *  -  [TS13]
      -  Call IsWritable() on IOInterface from [TS3]
      -  true returned
      -  SWS_CRYPT_10821, SWS_CRYPT_40957
   *  -  [TS14]
      -  ImportSecuredObject() using IOInterface from [TS3], secured data from C4) and SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_20730, SWS_CRYPT_04204
   *  -  [TS15]
      -  Call IsValid() on IOInterface from [TS3]
      -  false returned
      -  SWS_CRYPT_40955
   *  -  [TS16]
      -  Repeat [TS1]
      -  Same as [TS1]
      -
   *  -  [TS17]
      -  Open() keyslot from [TS16] with subscribeForUpdates = false and writeable = false
      -  No errors and valid IOInterface instance returned
      -
   *  -  [TS18]
      -  Call IsObjectExportable() on IOInterface from [TS17]
      -  true returned
      -  SWS_CRYPT_40953, SWS_CRYPT_10816
   *  -  [TS19]
      -  Call IsWritable() on IOInterface from [TS17]
      -  false returned
      -  SWS_CRYPT_40957
   *  -  [TS20]
      -  Repeat [TS1]
      -  Same as [TS1]
      -
   *  -  [TS21]
      -  Open() keyslot from [TS20] with subscribeForUpdates = false and writeable = true
      -  No errors and valid IOInterface instance returned
      -
   *  -  [TS22]
      -  ImportSecuredObject() using IOInterface from [TS21], secured data from C5) and SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_20730, SWS_CRYPT_04204
   *  -  [TS23]
      -  Repeat [TS1]
      -  Same as [TS1]
      -
   *  -  [TS24]
      -  Open() keyslot from [TS23] with subscribeForUpdates = false and writeable = true
      -  No errors and valid IOInterface instance returned
      -
   *  -  [TS25]
      -  Call IsObjectExportable() on IOInterface from [TS24]
      -  true returned
      -  SWS_CRYPT_40953, SWS_CRYPT_10816
   *  -  [TS26]
      -  LoadKeySlot() using KeyStorageProvider from CTS2) and InstanceSpecifier from C6) keyslot
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30115
   *  -  [TS27]
      -  Clear() the keyslot from [TS26] to make it empty
      -  No errors
      -
   *  -  [TS28]
      -  Open() keyslot from [TS26] with subscribeForUpdates = false and writeable = false
      -  No errors and valid IOInterface instance returned
      -
   *  -  [TS29]
      -  Call GetTypeRestriction() on IOInterface from [TS28]
      -  Result matches CryptoObjectType::kUndefined
      -  SWS_CRYPT_40952
   *  -  [TS30]
      -  Call GetObjectId() on IOInterface from [TS28]
      -  The returned CryptoObjectUid should be null hint: call CryptoObjectUid::IsNil() should return true
      -  SWS_CRYPT_10811
   *  -  [TS31]
      -  LoadKeySlot() using KeyStorageProvider from CTS2) and InstanceSpecifier from C3) keyslot
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30115
   *  -  [TS32]
      -  Clear() the keyslot from [TS1] to make it empty
      -  No errors
      -
