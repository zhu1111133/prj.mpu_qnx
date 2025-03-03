MultiCryptoProvider_DynLoading
==============================

.. test_spec:: MultiCryptoProvider_DynLoading
   :id: TS_BT_MultiCryptoProvider_DynLoading
   :status: accepted
   :tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_20099, SWS_CRYPT_20700, SWS_CRYPT_20701, SWS_CRYPT_00005, SWS_CRYPT_00506, SWS_CRYPT_00501, SWS_CRYPT_20741, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22900, SWS_CRYPT_00507, SWS_CRYPT_22915, SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10300, SWS_CRYPT_10301, SWS_CRYPT_20748, SWS_CRYPT_00601, SWS_CRYPT_00608, SWS_CRYPT_21512, SWS_CRYPT_21523, SWS_CRYPT_40945


The qualification tests in this test specification verify the correct implementation
of dynamic runtime loading of multiple crypto provider libraries.

There are three test libraries built and installed, named SAMPLE_PROVIDER_1 (SP1),
SAMPLE_PROVIDER_2 (SP2) and SAMPLE_PROVIDER_NOT_CONFIGURED (SPNC).
An accompanying configuration file maps the three libraries:

- SP1 has a providerId and the iSpec C1 configured. It is therefore fully usable.
- SP2 has a providerId configured but no iSpec. It will therefore be loaded but cannot be addressed from the API.
- SPNC has no providerId configured and no iSpec. It will therefore immediately unloaded and not be accesible at all.

Besides this differences all three libs are build from the same set of sources and share the
same functionality. Relevant in the context of this BT are three implemented test facilities:

- Rng Context: the RngCtx can be successfully created and destroyed. The function Generate()
  will copy 16 bytes of predefined data, which the test code expects to recieve.
- GenerateSymmetricKey() as part of the Cryto Provider can be successfully instanciated.
- CreateStreamCipher Context: the attempt to create this context returns a nullptr instead to
  allow testing of crypto providers which do not support the complete Crypto Provider interface.

All tests use additional parameters like algorithm identifier, which are just used to make the
test pass. The values as such are irrelevant for the focus of the test and therefore not part of
the documented configuration.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) All three Crypto Provider libs are copied to the configured installation directory

| **<Configuration>**
| 	C1) instanceSpecifier for crypto provider named SAMPLE_PROVIDER_1

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/MultiCryptoProvider/MultiCryptoProvider.cpp
   :start-at: ispec_SP1
   :end-at: ;

|   C2) instanceSpecifier for crypto provider named SAMPLE_PROVIDER_2

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/MultiCryptoProvider/MultiCryptoProvider.cpp
   :start-at: ispec_SP2
   :end-at: ;

|   C3) instanceSpecifier for crypto provider named SAMPLE_PROVIDER_NOT_CONFIGURED

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/MultiCryptoProvider/MultiCryptoProvider.cpp
   :start-at: ispec_SPNC
   :end-at: ;

**<QT_1_DynamicLoadedProviders : MultiCryptoProvider_DynLoading>**

| **<Objective>**
| Verify correct handling of different configured crypto providers.
| Verify reachability of the Factory function
| Verify correct behavior when creating a not implemented ctx returning nullprt (disabled)
| Verify correct behavior of functionality provided by crypto daemon and exported as global symbols

| **<Summary>**
| Verify instantiation of different configured crypto providers.
| Verify reachability of the Factory function and an provided test implementation of Rng
| Verify correct behavior when creating a not implemented ctx returning nullprt (disabled)
| Verify reachability of CryptoProvider GenerateSymmetricKey test implementation
| Verify correct behavior of a KeyDerivation ctx, including intermediate storage in global data.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   * - Test Step
     - Description
     - Pass Criteria
     - Requirement tested

   * - [TS1]
     - Load crypto provider using C1)
     - LoadCryptoProvider operation is successful
     - SWS_CRYPT_20099, SWS_CRYPT_20700, SWS_CRYPT_20701, SWS_CRYPT_00005

   * - [TS2]
     - Load crypto provider using C2)
     - LoadCryptoProvider operation is unsuccessful
     - SWS_CRYPT_20099, SWS_CRYPT_20700, SWS_CRYPT_20701, SWS_CRYPT_00005

   * - [TS3]
     - Load crypto provider using C3)
     - LoadCryptoProvider operation is unsuccessful
     - SWS_CRYPT_20099, SWS_CRYPT_20700, SWS_CRYPT_20701, SWS_CRYPT_00005

   * - [TS4]
     - Use crypto provider to call CreateRandomGeneratorCtx -> cryptoProvider->CreateRandomGeneratorCtx
     - Valid CreateRandomGeneratorCtx returned and valid context is as expected
     - SWS_CRYPT_00506, SWS_CRYPT_00501, SWS_CRYPT_20741, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22900

   * - [TS5]
     - Call Generate function
     - Verify that 16 bytes of '\0' were delivered as result
     - SWS_CRYPT_00507, SWS_CRYPT_22915

   * - [TS6]
     - Use crypto provider to call cryptoProvider->CreateStreamCipherCtx
     - Error is returned
     - SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711

   * - [TS7]
     - Use crypto provider to generate a SymmetricKey cryptoProvider->GenerateSymmetricKey
     - Valid SymmetricKey is returned
     - SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_10300, SWS_CRYPT_10301

   * - [TS8]
     - Create a KeyDerivationFunction ctx, call AddSalt(), call Init()
     - Valid KeyDerivationFunctionCtx is returned
     - SWS_CRYPT_20748, SWS_CRYPT_00601, SWS_CRYPT_00608, SWS_CRYPT_21512, SWS_CRYPT_21523, SWS_CRYPT_40945
