CryptoProviderRegistry
======================

.. test_spec:: SctDaemonCrypCryptoProviderRegistry
    :id: TS_SCT_DAEMON_CRYPT_CRYPTO_PROVIDER_REGISTRY
    :status: accepted
    :tests: SC_SVC_CRYPTO

Test the CryptoProviderRegistry interfaces.

| **<Pre-Conditions>**
| 	1) Implementation for returning Crypto provider map and Instance Specifier to Crypto Provider map by parse

| **<Configuration>**
|  C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|  C2) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_WP1"
|  C3) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP"
|  C4) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_SP1"
|  C5) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_SP2"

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
      -  Call handleClientRequest() with ReqID::GetDigest
      -  Return code == IPCReturnCode::DAEMON_UNKNOWN_REQ

**<SCT2_getProviderIdWolffProvider>**

| **<Objective>**
| Verify if getting provider ID request of a default provider is handled properly.

| **<Summary>**
| Set a valid instance speicifier, then pass GetProviderId request to handleClientRequest() and verify a DEFAULT_PROVIDER factory.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set a valid Instance specifier of the Wolfssl provider from C1
      -
   *  -  [TS2]
      -  Set the shared memory object of the handler with the instance specifier
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::GetProviderId
      -  Return code=IPCReturnCode::NO_ERROR and shm.ErrorCode=CryptoErrc::kNoError and shm.offset=DEFAULT_PROVIDER
   *  -  [TS4]
      -  GetFactory of the Wolfssl provider
      -  Factory is addressable
   *  -  [TS5]
      -  CreateRng of the Wolfssl factory
      -  CreateRng is addressable
   *  -  [TS6]
      -  Call Free of the Wolfssl CreateRng
      -  Expect no throw

**<SCT3_getProviderIdWolffProvider_WP1>**

| **<Objective>**
| Verify if getting provider ID request of a second Wolfssl provider is handled properly.

| **<Summary>**
| Set a valid instance speicifier, then pass GetProviderId request to handleClientRequest() and verify a DEFAULT_PROVIDER factory.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set a second valid Instance specifier of the Wolfssl provider from C2
      -
   *  -  [TS2]
      -  Set the shared memory object of the handler with the instance specifier
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::GetProviderId
      -  Return code=IPCReturnCode::NO_ERROR and shm.ErrorCode=CryptoErrc::kNoError and shm.offset=DEFAULT_PROVIDER
   *  -  [TS4]
      -  GetFactory of the Wolfssl provider
      -  Factory is addressable.
   *  -  [TS5]
      -  CreateRng of the Wolfssl factory
      -  CreateRng is addressable
   *  -  [TS6]
      -  Call Free of the Wolfssl CreateRng
      -  Expect no throw

**<SCT4_getProviderIdDummyProvider>**

| **<Objective>**
| Verify if getting provider ID request of a dummy provider is handled properly.

| **<Summary>**
| Set a valid instance speicifier, then pass GetProviderId request to handleClientRequest() and verify a DUMMY_CP factory.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set a valid Instance specifier of the dummy provider from C3
      -
   *  -  [TS2]
      -  Set the shared memory object of the handler with the instance specifier
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::GetProviderId
      -  Return code=IPCReturnCode::NO_ERROR and shm.ErrorCode=CryptoErrc::kNoError and shm.offset=DUMMY_CP
   *  -  [TS4]
      -  GetFactory of the dummy provider
      -  Factory is addressable

**<SCT5_dynamicNotLoaded_getProviderIdSampleProvider>**

| **<Objective>**
| Verify if getting provider ID request of a not loaded but configured dynamic provider is handled properly.

| **<Summary>**
| Set a valid instance speicifier, then pass GetProviderId request to handleClientRequest() and verify a SAMPLE_PROVIDER_1 factory.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set a valid Instance specifier of the dynamic provider from C4
      -
   *  -  [TS2]
      -  Set the shared memory object of the handler with the instance specifier
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::GetProviderId
      -  Return code=IPCReturnCode::NO_ERROR and shm.ErrorCode=CryptoErrc::kNoError and shm.offset=SAMPLE_PROVIDER_1
   *  -  [TS4]
      -  GetFactory of the dynamic provider
      -  Factory is not addressable

**<SCT6_dynamicNotLoaded_getProviderIdSampleProvider>**

| **<Objective>**
| Verify if getting provider ID request of a second not loaded and not configured dynamic provider is handled properly.

| **<Summary>**
| Set an invalid instance speicifier, then pass GetProviderId request to handleClientRequest() and verify a null provider factory.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set a non-valid Instance specifier of the dynamic provider from C5
      -
   *  -  [TS2]
      -  Set the shared memory object of the handler with the instance specifier
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::GetProviderId
      -  Return code=IPCReturnCode::NO_ERROR and shm.ErrorCode=CryptoErrc::kUnreservedResource and shm.offset=PROVIDER_NOT_DEFINED
   *  -  [TS4]
      -  GetFactory of the dynamic provider
      -  Factory is not addressable

**<SCT7_validPathLoadSampleProvider>**

| **<Objective>**
| Verify if loading the dynamic library is handled properly.

| **<Summary>**
| Initialize the CrypCryptoProviderRegistry with a valid path, verify a SAMPLE_PROVIDER_1 factory.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Initialize the instance of CryptoProviderRegistryFactory with a valid path
      -  Return of Init is true
   *  -  [TS2]
      -  GetFactory of the dynamic provider of SAMPLE_PROVIDER_1
      -  Factory is addressable
   *  -  [TS3]
      -  CreateRng of the Sample provider factory
      -  CreateRng is addressable
   *  -  [TS4]
      -  Call Free of the Sample provider CreateRng
      -  Expect no throw

**<SCT8_sampleProviderWithNoIspecLoad>**

| **<Objective>**
| Verify the addressability of a dynamic library provider of a no mapped iSpec.

| **<Summary>**
| Initialize the CrypCryptoProviderRegistry with a valid path, validate a non mapped-iSpec dynamic provider factory loading and verify a SAMPLE_PROVIDER_2 factory.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Initialize the instance of CryptoProviderRegistryFactory with a valid path
      -  Return of Init is true
   *  -  [TS2]
      -  GetFactory of the dynamic provider of SAMPLE_PROVIDER_2
      -  Factory is addressable
   *  -  [TS3]
      -  CreateRng of the Sample provider factory
      -  CreateRng is addressable
   *  -  [TS4]
      -  Call Free of the Sample provider CreateRng
      -  Expect no throw

**<SCT9_deinit>**

| **<Objective>**
| Verify if a dynamic library provider not addressable after deinit.

| **<Summary>**
| Verify the deinitialization of dynamic libraries.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Deinitialize the CrypCryptoProviderRegistry
      -
   *  -  [TS2]
      -  GetFactory of the dynamic provider of SAMPLE_PROVIDER_1
      -  Factory of SP1 not addressable
   *  -  [TS3]
      -  GetFactory of the dynamic provider of SAMPLE_PROVIDER_2
      -  Factory of SP2 not addressable
