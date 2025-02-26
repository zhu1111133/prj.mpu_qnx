Load object APIs
================

.. test_spec:: CryptoProviderLoadObjectAPIs
	:id: TS_BT_CryptoProviderLoadObjectAPIs
	:status: accepted
	:tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_04200, SWS_CRYPT_30115, SWS_CRYPT_30099, SWS_CRYPT_20099, SWS_CRYPT_30409, SWS_CRYPT_20503, SWS_CRYPT_20505, SWS_CRYPT_20514, SWS_CRYPT_20516, SWS_CRYPT_20512, SWS_CRYPT_20652, SWS_CRYPT_10808, SWS_CRYPT_20504, SWS_CRYPT_20641, SWS_CRYPT_20644, SWS_CRYPT_20643, SWS_CRYPT_20703, SWS_CRYPT_20701, SWS_CRYPT_20507, SWS_CRYPT_22503, SWS_CRYPT_22702, SWS_CRYPT_23802, SWS_CRYPT_10101, SWS_CRYPT_30100, SWS_CRYPT_30401, SWS_CRYPT_30409, SWS_CRYPT_30110, SWS_CRYPT_30115, SWS_CRYPT_30101, SWS_CRYPT_20500, SWS_CRYPT_20600, SWS_CRYPT_20700, SWS_CRYPT_22500, SWS_CRYPT_22700, SWS_CRYPT_23800, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20743, SWS_CRYPT_40965, SWS_CRYPT_02122, SWS_CRYPT_24000, SWS_CRYPT_24018, SWS_CRYPT_10411, SWS_CRYPT_10412, SWS_CRYPT_10413, SWS_CRYPT_10451, SWS_CRYPT_10452, SWS_CRYPT_10453, SWS_CRYPT_10454, SWS_CRYPT_10455, SWS_CRYPT_10456, SWS_CRYPT_03904, SWS_CRYPT_03906, SWS_CRYPT_20733, SWS_CRYPT_20762, SWS_CRYPT_20763, SWS_CRYPT_20764, SWS_CRYPT_20506, SWS_CRYPT_20517, SWS_CRYPT_20518

Qualification tests in this test specification verify the functional requirements for the load object APIs from the implementation of the virtual class CryptoProvider.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|  C2) :ref:`KeySlot-2`
|  C3) :ref:`KeyData-12`
|  C4) :ref:`KeyData-5`
|  C5) :ref:`KeyData-11`
|  C6) :ref:`KeyData-19`
|  C7) SymmetricKeyFile = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key")
|  C8) const std::uint8_t C8 = 0x00
|  C9) const std::uint8_t C9 = 0x02

| **<Common test steps>**
|  CTS1) Load crypto provider using InstanceSpecifier from C1)
|  CTS2) Load key storage provider
|  CTS3) Create a CreateSymmetricKeyWrapperCtx using AlgId "KEYWRAP/AES-128", load a SymmetricKey from C7
|        and set the loaded key using CryptoTransform::kDecrypt

**<QT-1 : LoadObject>**

| **<Objective>**
| Verify correct behaviour of LoadObject() API.

| **<Summary>**
| Load and open an empty keyslot then try to load object from it -> error.
| Import something into the keyslot then try to load object from it -> error.
| Re-open the keyslot then try to load object from it -> success.
| Final step is to verify that the loaded object has all expected properties.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load crypto provider conform CTS1)
      -  No errors and valid CryptoProvider instance returned
      -  SWS_CRYPT_20099, SWS_CRYPT_20701, SWS_CRYPT_20700, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Load key storage provider conform CTS2)
      -  No errors and valid KeyStorageProvider instance returned
      -  SWS_CRYPT_30099
   *  -  [TS3]
      -  LoadKeySlot() using KeyStorageProvider from TS2) and InstanceSpecifier from C2) keyslot
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30115
   *  -  [TS4]
      -  Open() keyslot from [TS3] with subscribeForUpdates = false and writeable = true
      -  No errors and valid IOInterface instance returned
      -  SWS_CRYPT_30409
   *  -  [TS5]
      -  LoadObject() using CryptoProvider from CTS1) and IOInterface from [TS4]
      -  kEmptyContainer returned
      -  SWS_CRYPT_04200
   *  -  [TS6]
      -  Create an SymmetricKeyWrapperCtx and initialize it conform CTS3
      -  Valid SymmetricKeyWrapperCtx returned
      -  SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_24000, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_20703
   *  -  [TS7]
      -  Using CryptoProvider from CTS1), call ImportSecuredObject() from C3) into the IOInterface from [TS4], using TS6
      -  No errors
      -
   *  -  [TS8]
      -  LoadObject() using CryptoProvider from CTS1) and IOInterface from [TS4]
      -  kModifiedResource returned
      -  SWS_CRYPT_04200
   *  -  [TS9]
      -  Repeat [TS3] and [TS4] with writeable = false;
      -  Same as [TS3] and [TS4]
      -
   *  -  [TS10]
      -  Call IsNil() on the IOInterface from [TS9] -> ioi.Value()->GetObjectId().IsNil()
      -  IsNil() should return false
      -  SWS_CRYPT_10411
   *  -  [TS11]
      -  LoadObject() using CryptoProvider from CTS1) and IOInterface from [TS9]
      -  No errors and valid CryptoObject instance returned
      -  SWS_CRYPT_04200, SWS_CRYPT_20733
   *  -  [TS12]
      -  Verify if all CryptoObject property getters(GetPayloadSize(), GetObjectId(), IsSession(), GetCryptoPrimitiveId(), GetPrimitiveId()) return expected values(i.e. as configured in C3))
      -  All values match the ones configured in input data
      -  SWS_CRYPT_04200, SWS_CRYPT_20505, SWS_CRYPT_20514, SWS_CRYPT_20516, SWS_CRYPT_20512, SWS_CRYPT_20652, SWS_CRYPT_20641, SWS_CRYPT_20644, SWS_CRYPT_20643, SWS_CRYPT_03904, SWS_CRYPT_03906, SWS_CRYPT_10101, SWS_CRYPT_20504
   *  -  [TS13]
      -  Repeat [TS3] and Perform cleanup by calling Clear() on the keyslot from [TS3](keyslot will be reused for next tests)
      -  No errors
      -  
   *  -  [TS14]
      -  Repeat [TS3] and [TS4] with writeable = false;
      -  Same as [TS3] and [TS4]
      -
   *  -  [TS15]
      -  Call IsNil() on the IOInterface from [TS14] -> ioi.Value()->GetObjectId().IsNil()
      -  IsNil() should return true
      -  SWS_CRYPT_10411
   *  -  [TS16]
      -  Let the crypto object (the key) go out of scope
      -  The destructors of CryptoObject and CryptoPrimitiveId are called.
      -  SWS_CRYPT_20503, SWS_CRYPT_10808

**<QT-2 : LoadSymmetricKey>**

| **<Objective>**
| Verify correct behaviour of LoadSymmetricKey() API.

| **<Summary>**
| Load and open an empty keyslot then try to load object from it -> error.
| Import a PrivateKey into the keyslot then try to load object from it -> error.
| Re-open the keyslot then try to load object from it -> error.
| Import a SymmetricKey into the keyslot, re-open the keyslot then try to load object from it -> success.
| Final step is to verify that the loaded object has all expected properties.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  LoadKeySlot() using KeyStorageProvider from CTS2) and InstanceSpecifier from C2) keyslot
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30115
   *  -  [TS2]
      -  Open() keyslot from [TS1] with subscribeForUpdates = false and writeable = true
      -  No errors and valid IOInterface instance returned
      -  SWS_CRYPT_30409
   *  -  [TS3]
      -  LoadObject() using CryptoProvider from CTS1) and IOInterface from [TS2]
      -  kEmptyContainer returned
      -  SWS_CRYPT_04200
   *  -  [TS4]
      -  Using CryptoProvider from CTS1), ImportSecuredObject() from C4)(i.e. a PrivateKey) into the IOInterface from [TS2] using CTS3
      -  No errors
      -
   *  -  [TS5]
      -  LoadSymmetricKey() using CryptoProvider from CTS1) and IOInterface from [TS2]
      -  kModifiedResource returned
      -  SWS_CRYPT_04200
   *  -  [TS6]
      -  Repeat [TS1] and [TS2] with writeable = false
      -  Same as [TS1] and [TS2]
      -
   *  -  [TS7]
      -  LoadSymmetricKey() using CryptoProvider from CTS1) and IOInterface from [TS6]
      -  kIncompatibleObject returned
      -  SWS_CRYPT_04200
   *  -  [TS8]
      -  Perform cleanup by calling Clear() on the keyslot from [TS6]
      -  No errors
      -  
   *  -  [TS9]
      -  Open() keyslot from [TS6] with subscribeForUpdates = false and writeable = true
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30409
   *  -  [TS10]
      -  Using CryptoProvider from CTS1), ImportSecuredObject() from C3)(i.e. a SymmetricKey) into the IOInterface from [TS9] using CTS3
      -  No errors
      -
   *  -  [TS11]
      -  Repeat [TS1] and [TS2] with writeable = false
      -  Same as [TS1] and [TS2]
      -
   *  -  [TS12]
      -  LoadSymmetricKey() using CryptoProvider from CTS1) and IOInterface from [TS11]
      -  No errors and valid CryptoObject instance returned
      -  SWS_CRYPT_04200, SWS_CRYPT_20762, SWS_CRYPT_23802, SWS_CRYPT_23800
   *  -  [TS13]
      -  Verify if all CryptoObject property getters(GetPayloadSize(), GetObjectId(), IsSession(), GetCryptoPrimitiveId(), GetPrimitiveId()) return expected values(i.e. as configured in C3))
      -  All values match the ones configured in input data
      -  SWS_CRYPT_04200, SWS_CRYPT_20505, SWS_CRYPT_20514, SWS_CRYPT_20516, SWS_CRYPT_20512, SWS_CRYPT_20652, SWS_CRYPT_20641, SWS_CRYPT_20644, SWS_CRYPT_20643, SWS_CRYPT_03904, SWS_CRYPT_03906, SWS_CRYPT_10101, SWS_CRYPT_20504
   *  -  [TS14]
      -  Repeat [TS1] and Perform cleanup by calling Clear() on the keyslot from [TS1](keyslot will be reused for next tests)
      -  No errors
      -  

**<QT-3 : LoadPublicKey>**

| **<Objective>**
| Verify correct behaviour of LoadPublicKey() API.

| **<Summary>**
| Load and open an empty keyslot then try to load object from it -> error.
| Import a PrivateKey into the keyslot then try to load object from it -> error.
| Re-open the keyslot then try to load object from it -> error.
| Import a PublicKey into the keyslot, re-open the keyslot then try to load object from it -> success.
| Final step is to verify that the loaded object has all expected properties.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  LoadKeySlot() using KeyStorageProvider from CTS2) and InstanceSpecifier from C2) keyslot
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30115
   *  -  [TS2]
      -  Open() keyslot from [TS1] with subscribeForUpdates = false and writeable = true
      -  No errors and valid IOInterface instance returned
      -  SWS_CRYPT_30409
   *  -  [TS3]
      -  LoadPublicKey() using CryptoProvider from CTS1) and IOInterface from [TS2]
      -  kEmptyContainer returned
      -  SWS_CRYPT_04200
   *  -  [TS4]
      -  Using CryptoProvider from CTS1), ImportSecuredObject() from C4)(i.e. a PrivateKey) into the IOInterface from [TS2] using CTS3
      -  No errors
      -
   *  -  [TS5]
      -  LoadPublicKey() using CryptoProvider from CTS1) and IOInterface from [TS2]
      -  kModifiedResource returned
      -  SWS_CRYPT_04200
   *  -  [TS6]
      -  Repeat [TS1] and [TS2] with writeable = false
      -  Same as [TS1] and [TS2]
      -
   *  -  [TS7]
      -  LoadPublicKey() using CryptoProvider from CTS1) and IOInterface from [TS6]
      -  kIncompatibleObject returned
      -  SWS_CRYPT_04200
   *  -  [TS8]
      -  Perform cleanup by calling Clear() on the keyslot from [TS6]
      -  No errors
      -  
   *  -  [TS9]
      -  Open() keyslot from [TS6] with subscribeForUpdates = false and writeable = true
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30409
   *  -  [TS10]
      -  Using CryptoProvider from CTS1), ImportSecuredObject() from C5)(i.e. a PublicKey) into the IOInterface from [TS9] using CTS3
      -  No errors
      -
   *  -  [TS11]
      -  Repeat [TS1] and [TS2] with writeable = false
      -  Same as [TS1] and [TS2]
      -
   *  -  [TS12]
      -  LoadPublicKey() using CryptoProvider from CTS1) and IOInterface from [TS11]
      -  No errors and valid CryptoObject instance returned
      -  SWS_CRYPT_04200, SWS_CRYPT_20763, SWS_CRYPT_22702, SWS_CRYPT_22700
   *  -  [TS13]
      -  Verify if all CryptoObject property getters(GetPayloadSize(), GetObjectId(), IsSession(), GetCryptoPrimitiveId(), GetPrimitiveId()) return expected values(i.e. as configured in C5))
      -  All values match the ones configured in input data
      -  SWS_CRYPT_04200, SWS_CRYPT_20506, SWS_CRYPT_20507, SWS_CRYPT_20505, SWS_CRYPT_20514, SWS_CRYPT_20516, SWS_CRYPT_20512, SWS_CRYPT_20652, SWS_CRYPT_20641, SWS_CRYPT_20644, SWS_CRYPT_20643, SWS_CRYPT_03904, SWS_CRYPT_03906, SWS_CRYPT_10101, SWS_CRYPT_20504
   *  -  [TS14]
      -  Repeat [TS1] and Perform cleanup by calling Clear() on the keyslot from [TS1](keyslot will be reused for next tests)
      -  No errors
      -  

**<QT-4 : LoadPrivateKey>**

| **<Objective>**
| Verify correct behaviour of LoadPrivateKey() API.

| **<Summary>**
| Load and open an empty keyslot then try to load object from it -> error.
| Import a SymmetricKey into the keyslot then try to load object from it -> error.
| Re-open the keyslot then try to load object from it -> error.
| Import a PrivateKey into the keyslot, re-open the keyslot then try to load object from it -> success.
| Final step is to verify that the loaded object has all expected properties.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  LoadKeySlot() using KeyStorageProvider from CTS2) and InstanceSpecifier from C2) keyslot
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30115
   *  -  [TS2]
      -  Open() keyslot from [TS1] with subscribeForUpdates = false and writeable = true
      -  No errors and valid IOInterface instance returned
      -  SWS_CRYPT_30409
   *  -  [TS3]
      -  LoadPrivateKey() using CryptoProvider from CTS1) and IOInterface from [TS2]
      -  kEmptyContainer returned
      -  SWS_CRYPT_04200
   *  -  [TS4]
      -  Using CryptoProvider from CTS1), ImportSecuredObject() from C3)(i.e. a SymmetricKey) into the IOInterface from [TS2] using CTS3
      -  No errors
      -
   *  -  [TS5]
      -  LoadPrivateKey() using CryptoProvider from CTS1) and IOInterface from [TS2]
      -  kModifiedResource returned
      -  SWS_CRYPT_04200
   *  -  [TS6]
      -  Repeat [TS1] and [TS2] with writeable = false
      -  Same as [TS1] and [TS2]
      -
   *  -  [TS7]
      -  LoadPrivateKey() using CryptoProvider from CTS1) and IOInterface from [TS6]
      -  kIncompatibleObject returned
      -  SWS_CRYPT_04200, SWS_CRYPT_20764
   *  -  [TS8]
      -  Perform cleanup by calling Clear() on the keyslot from [TS6]
      -  No errors
      -  
   *  -  [TS9]
      -  Open() keyslot from [TS6] with subscribeForUpdates = false and writeable = true
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30409
   *  -  [TS10]
      -  Using CryptoProvider from CTS1), ImportSecuredObject() from C4)(i.e. a PrivateKey) into the IOInterface from [TS9] using CTS3
      -  No errors
      -
   *  -  [TS11]
      -  Repeat [TS1] and [TS2] with writeable = false
      -  Same as [TS1] and [TS2]
      -
   *  -  [TS12]
      -  LoadPrivateKey() using CryptoProvider from CTS1) and IOInterface from [TS11]
      -  No errors and valid CryptoObject instance returned
      -  SWS_CRYPT_04200, SWS_CRYPT_22500
   *  -  [TS13]
      -  Verify if all CryptoObject property getters(GetPayloadSize(), GetObjectId(), IsSession(), GetCryptoPrimitiveId(), GetPrimitiveId()) return expected values(i.e. as configured in C4))
      -  All values match the ones configured in input data
      -  SWS_CRYPT_04200, SWS_CRYPT_20505, SWS_CRYPT_20514, SWS_CRYPT_20516, SWS_CRYPT_20512, SWS_CRYPT_20652, SWS_CRYPT_20641, SWS_CRYPT_20644, SWS_CRYPT_20643, SWS_CRYPT_03904, SWS_CRYPT_10101, SWS_CRYPT_20504
   *  -  [TS14]
      -  Repeat [TS1] and Perform cleanup by calling Clear() on the keyslot from [TS1](keyslot will be reused for next tests)
      -  No errors
      -  

**<QT-5 : Test CryptoObject Save() and Downcast()>**

| **<Objective>**
| Verify correct behaviour of CryptoObject::Save and CryptoObject::Downcast.

| **<Summary>**
| Call Save() and Downcast() on a CryptoObject to verify the correct execution.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  [TS1]
      -  Call AllocVolatileContainer() using CryptoProvider from CTS1) and GetIOInterface() from it
      -  No errors and valid VolatileTrustedContainer and IOInterface instances returned
      -
   *  -  [TS2]
      -  Using CryptoProvider from CTS1), Call ImportSecuredObject() from C4)(i.e. a PrivateKey) into the IOInterface from [TS1] using CTS3
      -  No errors
      -
   *  -  [TS3]
      -  Call LoadObject() on the CryptoProvider from CTS1 using the IOInterface from TS1
      -  Valid unique ptr to the CryptoObject returned
      -  
   *  -  [TS4]
      -  Perform a downcast to a PrivateKey -> Call CryptoObject::Downcast() on the CryptoObject from TS3 -> CryptoObject::Downcast<cryp::PrivateKey>(TS3)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_20518, SWS_CRYPT_22503 
   *  -  [TS5]
      -  Call AllocVolatileContainer() using CryptoProvider from CTS1) and GetIOInterface() from it
      -  No errors and valid VolatileTrustedContainer and IOInterface instances returned
      -
   *  -  [TS6]
      -  Call Save() on the PrivatKey from TS4 using the IOInterface from [TS5]
      -  No errors, Save() successfully called
      -  SWS_CRYPT_20517
   *  -  [TS7]
      -  Verify if all PrivatKey property getters(GetPayloadSize(), GetAllowedUsage(), IsSession(), GetCryptoPrimitiveId(), GetPrimitiveId()) return expected values(i.e. same as the IOInterface from [TS5]))
      -  All PrivateKey`s values matches the IOInterface ones
      -  SWS_CRYPT_20505, SWS_CRYPT_20514, SWS_CRYPT_20516, SWS_CRYPT_20512, SWS_CRYPT_20652, SWS_CRYPT_20641, SWS_CRYPT_20644, SWS_CRYPT_20643, SWS_CRYPT_22503, SWS_CRYPT_03904, SWS_CRYPT_03906

**<QT-6 : TestUUID>**

| **<Objective>**
| Verify correct behaviour of Uuid.

| **<Summary>**
| Declare two Uuid-s.
| Call IsNill() on each on of them.
| Compare them using the comparison operators ( ==, <, >, !=, <=, >= ).

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Declare a ara::crypto::Uuid with mQwordLs = C8) and mQwordMs = C8)
      -  Valid Uuid created
      -  SWS_CRYPT_10412, SWS_CRYPT_10413
   *  -  [TS2]
      -  Call IsNil() on the Uuid from [TS1]
      -  IsNil() should return true
      -  SWS_CRYPT_10411
   *  -  [TS3]
      -  Declare another ara::crypto::Uuid with mQwordLs = C9) and mQwordMs = C9)
      -  Valid Uuid created
      -  SWS_CRYPT_10412, SWS_CRYPT_10413
   *  -  [TS4]
      -  Call IsNil() on the Uuid from [TS3]
      -  IsNil() should return false
      -  SWS_CRYPT_10411
   *  -  [TS5]
      -  Compare mQwordLs of Uuid from [TS1] with mQwordLs of Uuid from [TS3] using operator ==. Also do this mQwordMs.
      -  Returns false. Uuid from [TS1] is not equal with Uuid from [TS3].
      -  SWS_CRYPT_10451
   *  -  [TS6]
      -  Compare mQwordLs of Uuid from [TS1] with mQwordLs of Uuid from [TS3] using operator <. Also do this mQwordMs.
      -  Returns true. Uuid from [TS1] is smaller Uuid from [TS3].
      -  SWS_CRYPT_10452
   *  -  [TS7]
      -  Compare mQwordLs of Uuid from [TS1] with mQwordLs of Uuid from [TS3] using operator >. Also do this mQwordMs.
      -  Returns false. Uuid from [TS1] is not greater Uuid from [TS3].
      -  SWS_CRYPT_10453
   *  -  [TS8]
      -  Compare mQwordLs of Uuid from [TS1] with mQwordLs of Uuid from [TS3] using operator !=. Also do this mQwordMs.
      -  Returns true. Uuid from [TS1] not equal with Uuid from [TS3].
      -  SWS_CRYPT_10454
   *  -  [TS9]
      -  Compare mQwordLs of Uuid from [TS1] with mQwordLs of Uuid from [TS3] using operator <=. Also do this mQwordMs.
      -  Returns true. Uuid from [TS1] is smaller Uuid from [TS3].
      -  SWS_CRYPT_10455
   *  -  [TS10]
      -  Compare mQwordLs of Uuid from [TS1] with mQwordLs of Uuid from [TS3] using operator >=. Also do this mQwordMs.
      -  Returns false. Uuid from [TS1] is not equal, nor greater than Uuid from [TS3].
      -  SWS_CRYPT_10456
