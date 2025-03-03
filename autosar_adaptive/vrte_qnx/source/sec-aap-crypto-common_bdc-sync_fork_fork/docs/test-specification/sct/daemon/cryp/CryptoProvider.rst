CryptoProvider
==============

.. test_spec:: SctDaemonCrypCryptoProvider
    :id: TS_SCT_DAEMON_CRYPT_CRYPTO_PROVIDER
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the CryptoProvider interfaces.

| **<Configuration>**

|   C1) ReadOnlyMemRegion data = "816994a494da3f8fbde481ba2a3c482a984779bde42e25e034445804048426dc9ce8930e9c78825de9e4caca9d"
        "ccd4cd965c8922460392841064b25bf29500cf64aa5adaf02c24b398f555e61a458cf5"
|   C2) const auto masterKey = "000102030405060708090a0b0c0d0e0f"

| **<Common test steps>**
|  CTS1) Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key

**<SCT1_UnsupportedRequest>**

| **<Objective>**
| Verify if unsupported request is handled properly.

| **<Summary>**
| Pass an unsupported request.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::GmacGetSignature
      -  Return code == IPCReturnCode::DAEMON_UNKNOWN_REQ

**<SCT2_GenerateSignature>**

| **<Objective>**
| Verify if signature generate request is handled properly.

| **<Summary>**
| Set the parameters, then pass SignatureGenerate request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set input size to 64 and copy block to input buffer
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::SignatureGenerate
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT3_CreateHashDigest>**

| **<Objective>**
| Verify if CreateHashDigest request is handled properly.

| **<Summary>**
| Set the parameters, then pass CreateHashDigest request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set input size to 256 and copy block to input buffer
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::CreateHashDigest
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT4_GeneratePrivateKey>**

| **<Objective>**
| Verify if generation of private key request is handled properly.

| **<Summary>**
| Set the parameters, then pass GeneratePrivateKey request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set id to KeyAlgId::kRsa2048 and key size to 256
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::GeneratePrivateKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT5_GenerateSeed>**

| **<Objective>**
| Verify if generation of seed request is handled properly.

| **<Summary>**
| Set the parameters, then pass GenerateSeed request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set id to KeyAlgId::kRsa2048 (or kAes128) and key size to 256
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::GenerateSeed
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT6_GenerateSymmKey>**

| **<Objective>**
| Verify if generation of symmetric key request is handled properly.

| **<Summary>**
| Set the parameters, then pass GenerateSymmetricKey request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set id to KeyAlgId::kAes128 and key size to 256
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::GenerateSymmetricKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT7_AllocateVolatileContainer>**

| **<Objective>**
| Verify if allocation of volatile container request is handled properly.

| **<Summary>**
| Make an EXPECT_CALL() to AllocVolatileContainer, then pass CryptoProviderAllocateContainer request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Define the behaviour of ksp.AllocVolatileContainer using gmock's EXPECT_CALL()
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::CryptoProviderAllocateContainer
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT8_LoadObject>**

| **<Objective>**
| Verify if load of object request is handled properly.

| **<Summary>**
| Pass CryptoProviderLoadObject request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::CryptoProviderLoadObject
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT9_ImportSecuredObject>**

| **<Objective>**
| Verify if secured object import's request is handled properly.

| **<Summary>**
| Make an EXPECT_CALL() to ImportToIOInterface, then pass ImportPrivateObject request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Copy the data from C1) to input buffer
      -
   *  -  [TS1]
      -  Define the behaviour of ksp.GetCryptoObjectContentProps using gmock's EXPECT_CALL(set the AllowedUsage to kAllowKeyImporting)
      -
   *  -  [TS2]
      -  Use EXPECT_CALL for ksp.GetCryptoObjectData to return valid key data according to C2
      -
   *  -  [TS3]
      -  Set parameter Id_2 (for symmetricWrapperCtx) with a magic number and add an instance of KeyWrapper with this id
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::ImportPrivateObject
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT10_ExportSecuredObjectFromCO>**

| **<Objective>**
| Verify if the request of secured object's export from CO is handled properly.

| **<Summary>**
| Make necessary EXPECT_CALL()-s and set symmetricWrapperCtxId, then pass ExportPrivateCryptoObject request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Define the behaviour of ksp.GetCryptoObjectContentProps using gmock's EXPECT_CALL(set the AllowedUsage to kAllowKeyExporting)
      -
   *  -  [TS2]
      -  Set parameter Id_2 (for symmetricWrapperCtx) with a magic number and add an instance of KeyWrapper with this id
      -
   *  -  [TS3]
      -  Define the behaviour of ksp.ExportCryptoObject using gmock's EXPECT_CALL(it will use a static array and return the result)
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::ExportPrivateCryptoObject
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT11_ExportSecuredObjectFromIOI>**

| **<Objective>**
| Verify if the request of secured object's export from IOI is handled properly.

| **<Summary>**
| Pass ExportPrivateIOInterface request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::ExportPrivateIOInterface
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kUnsupported

**<SCT12_ImportPublicObject>**

| **<Objective>**
| Verify if the request of public object's import is handled properly.

| **<Summary>**
| Function ImportPublicObject() shall deserialize the provided serialized data and save the contained CryptoObject to the  storage.
| Set the parameters, then pass ImportPublicObject request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set input size to 256 and copy block to input buffer (save the contained CryptoObject to the storage)
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::ImportPublicObject
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT13_ExportPublicObject>**

| **<Objective>**
| Verify if the request of public object's export is handled properly.

| **<Summary>**
| Set the necessary parameters, make an EXPECT_CALL() to ExportFromIOInterface, then pass ExportPublicObject request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Serialize the CryptoObject contained in the storage location and return the serialized data as a vector of bytes
      -
   *  -  [TS2]
      -  Define the behaviour of ksp.ExportFromIOInterface using gmock's EXPECT_CALL()
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::ExportPublicObject
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT14_SheLoadKey>**

| **<Objective>**
| Verify if the request for SheLoadKey is handled properly.

| **<Summary>**
| Set the necessary parameters, make an EXPECT_CALL() to ExportFromIOInterface, then pass SHE_LOAD_KEY request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set input size to 64 and copy block to input buffer
      -
   *  -  [TS2]
      -  Set parameter Id_2 (for symmetricWrapperCtx) with a magic number and add an instance of KeyWrapper with this id
      -
   *  -  [TS3]
      -  Use EXPECT_CALL for ksp.GetCryptoObjectData to return valid key data according to a source key material with 64 size
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::SHE_LOAD_KEY
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
