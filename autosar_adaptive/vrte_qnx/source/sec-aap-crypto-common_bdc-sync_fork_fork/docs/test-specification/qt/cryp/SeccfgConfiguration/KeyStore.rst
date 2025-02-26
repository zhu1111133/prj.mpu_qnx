KeyStore
========

.. test_spec:: SeccfgConfigurationKeyStore
	:id: TS_BT_SeccfgConfigurationKeyStore
	:status: accepted
	:tests: DD_DAEMON_START_WITHOUT_CONFIG, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_10005, SWS_CRYPT_10000, TPS_MANI_03271, TPS_MANI_03264, TPS_MANI_03260, SWS_CRYPT_EXT_00013, SWS_CORE_EXT_10200, SWS_CORE_10203

Verify the behaviour of seccfg keystore implementation.

| **<Configuration>**
|  C1) InstanceSpecifier = "RB/VRTE/COMMAP_to_iam_ks"
|  C2) InstanceSpecifier = "KeyManagerExe/KeyManagerRSCP/RP_iam_ks_1"
|  C3) InstanceSpecifier = "ExampleAppExe/ExampleAppExeRSCP/RP_iam_ks_1"
|  C4) InstanceSpecifier = "ExampleAppExe/ExampleAppExeRSCP/RP_iam_ks_2"

**<BT1: Access KeySlot mapped to COM SecOC and Adaptive Application from COM SecOC>**

| **<Objective>**
| Check that a KeySlot which is mapped to COM SecOC(ComSecOcToCryptoKeySlotMapping)
| and an Adaptive Application(CryptoKeySlotToPortPrototypeMapping) can be loaded by
| COM SecOC.

| **<Summary>**
| Load the KeySlot using the InstanceSpecifier for COM.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Access KeySlot with COM-SECOC InstanceSpecifier(i.e. LoadKeySlot(C1, FunctionalCluster::kAraCom))
      -  LoadKeySlot returns valid result

**<BT2: Access KeySlot mapped to COM SecOC and Adaptive Application from Adaptive Application>**

| **<Objective>**
| Check that a KeySlot which is mapped to COM SecOC(ComSecOcToCryptoKeySlotMapping)
| and an Adaptive Application(CryptoKeySlotToPortPrototypeMapping) can be loaded by
| the Adaptive Application.

| **<Summary>**
| Load the KeySlot using the InstanceSpecifier for Application.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Access KeySlot with Application InstanceSpecifier(i.e. LoadKeySlot(C2))
      -  LoadKeySlot returns valid result

**<BT3: Access KeySlot from the same Adaptive Application Process but with different InstanceSpecifiers>**

| **<Objective>**
| Check that a KeySlot which is mapped to an Adaptive Application Process(CryptoKeySlotToPortPrototypeMapping) twice(using different RPorts) can be loaded via both mappings.

| **<Summary>**
| Load the KeySlot using the two InstanceSpecifiers.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Access KeySlot with the first InstanceSpecifier(i.e. LoadKeySlot(C3))
      -  LoadKeySlot returns valid result
   *  -  [TS2]
      -  Access KeySlot with the second InstanceSpecifier(i.e. LoadKeySlot(C4))
      -  LoadKeySlot returns valid result

**<BT4: Access KeySlot from different Adaptive Application Processes>**

| **<Objective>**
| Check that a KeySlot which is mapped to two different Adaptive Application Processes can be loaded by both processes.

| **<Summary>**
| Load the KeySlot from the first Process(ExampleAppProcess1).

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  LoadKeySlot using C3
      -  LoadKeySlot returns valid result

**<BT5: Access KeySlot from different Adaptive Application Processes>**

| **<Objective>**
| Check that a KeySlot which is mapped to two different Adaptive Application Processes can be loaded by both processes.

| **<Summary>**
| Load the KeySlot from the second Process(ExampleAppProcess2).

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  LoadKeySlot using C3
      -  LoadKeySlot returns valid result

**BT6: Missing KeyStore**

| **<Objective>**
| Check if the stack works correctly when KeyStore is missing.

| **<Summary>**
| Load KeySlot using an InstanceSpecifier which is expected to be present in the KeyStore.
| Check that the KeySlot cannot be loaded since the KeyStore is missing.

| **<Configuration>**
| none

| **<Pre-Conditions>**
| 1) crypto-daemon started with no configuration or without KeyStore

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call LoadKeySlot() with an InstanceSpecifier which is expected to be present in the KeyStore
      -  Invalid instance is returned(i.e. nullptr)

**BT7: Missing KeySlot**

| **<Objective>**
| Check if the stack works correctly when a KeySlot file is missing from the KeyStore.

| **<Summary>**
| Load KeySlot using an InstanceSpecifier configured for the missing Keyslot.
| Check that the KeySlot cannot be loaded since its file is missing.
| Check that other valid KeySlots are not affected by the missing KeySlot and can be loaded.

| **<Configuration>**
| C1) KeyStore with missing KeySlot file(e.g. delete one KeySlot file)

| **<Pre-Conditions>**
| 1) crypto-daemon started with configuration from C1

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call LoadKeySlot() with an InstanceSpecifier configured for the missing KeySlot
      -  Invalid instance is returned(i.e. nullptr)
   *  -  [TS2]
      -  Call LoadKeySlot() with an InstanceSpecifier configured for a KeySlot which is correctly configured(its file is present and not corrupt)
      -  Valid instance is returned

**BT8: Corrupt KeySlot**

| **<Objective>**
| Check if the stack works correctly when a KeySlot file is corrupt.

| **<Summary>**
| Load KeySlot using an InstanceSpecifier configured for the corrupt Keyslot.
| Check that the KeySlot cannot be loaded since its file is corrupt.
| Check that other valid KeySlots are not affected by the corrupt KeySlot and can be loaded.

| **<Configuration>**
| C1) KeyStore with corrupt KeySlot file(e.g. truncated to half its size)

| **<Pre-Conditions>**
| 1) crypto-daemon started with configuration from C1

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call LoadKeySlot() with an InstanceSpecifier configured for the corrupt KeySlot
      -  Invalid instance is returned(i.e. nullptr)
   *  -  [TS2]
      -  Call LoadKeySlot() with an InstanceSpecifier configured for a KeySlot which is correctly configured(its file is present and not corrupt)
      -  Valid instance is returned
