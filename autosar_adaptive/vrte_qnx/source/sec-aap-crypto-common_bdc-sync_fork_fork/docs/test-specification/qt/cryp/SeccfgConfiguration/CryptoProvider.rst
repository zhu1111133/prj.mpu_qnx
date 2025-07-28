CryptoProvider
==============

.. test_spec:: SeccfgConfigurationCryptoProvider
	:id: TS_BT_SeccfgConfigurationCryptoProvider
	:status: accepted
	:tests: DD_DAEMON_START_WITHOUT_CONFIG

**BT1: Missing CryptoProvider mappings**

| **<Objective>**
| Check if the stack works correctly when CryptoProvider mappings file is missing.

| **<Summary>**
| Load CryptoProvider using an InstanceSpecifier which is expected to be present in the CryptoProvider mappings file.
| Check that the CryptoProvider cannot be loaded since the mappings file is missing.

| **<Configuration>**
| none

| **<Pre-Conditions>**
| 1) crypto-daemon started with no configuration or with missing CryptoProvider configuration

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call LoadCryptoProvider() with an InstanceSpecifier which is expected to be present in the CryptoProvider mappings file
      -  Invalid instance is returned(i.e. nullptr)

**BT2: Corrupt CryptoProvider mappings**

| **<Objective>**
| Check if the stack works correctly when using a corrupt CryptoProvider mappings file.

| **<Summary>**
| Load CryptoProvider using an InstanceSpecifier which is expected to be present in the CryptoProvider mappings file.
| Check that the CryptoProvider cannot be loaded since the mappings file is corrupt.

| **<Configuration>**
| C1) corrupt CryptoProvider mappings file(e.g. truncated to half its size)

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
      -  Call LoadCryptoProvider() with an InstanceSpecifier which is expected to be present in the CryptoProvider mappings file
      -  Invalid instance is returned(i.e. nullptr)

**BT3: Default CryptoProvider: HashFunctionCtx**

| **<Objective>**
| Check if the HashFunctionCtx works correctly without CryptoProvider configuration.

| **<Summary>**
| Load CryptoProvider using the default InstanceSpecifier.
| Check that the HashFunctionCtx works correctly works for the default CryptoProvider.

| **<Configuration>**
| C1) InstanceSpecifier = "default"
| C2) AlgId = "SHA-256"
| C3) Hex string = "00010203040506070809A0B0C0D0E0F0"
| C4) Hex string = "6b29310f532b080d8bac63650a5d047e7390e7aeac2bd99b1f0ffd4af8421eff"

| **<Pre-Conditions>**
| 1) crypto-daemon started without configuration

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call LoadCryptoProvider() with C1
      -  Valid instance is returned
   *  -  [TS2]
      -  CreateHashFunctionCtx using CryptoProvider from TS1 and algId from C2
      -  Valid instance is returned
   *  -  [TS3]
      -  Call Start on HashFunctionCtx from TS2
      -  No errors
   *  -  [TS4]
      -  Call Update on HashFunctionCtx from TS2 with C3
      -  No errors
   *  -  [TS5]
      -  Call Finish on HashFunctionCtx from TS2
      -  No errors
   *  -  [TS6]
      -  Compare digest returned at TS1 with C4
      -  Comparison is ok

**BT4: Default CryptoProvider: RandomGeneratorCtx**

| **<Objective>**
| Check if the RandomGeneratorCtx works correctly without CryptoProvider configuration.

| **<Summary>**
| Load CryptoProvider using the default InstanceSpecifier.
| Check that the RandomGeneratorCtx works correctly works for the default CryptoProvider.

| **<Configuration>**
| C1) InstanceSpecifier = "default"
| C2) AlgId = "RNG/LOCAL"
| C3) uint32 = 16

| **<Pre-Conditions>**
| 1) crypto-daemon started without configuration

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call LoadCryptoProvider() with C1
      -  Valid instance is returned
   *  -  [TS2]
      -  CreateRandomGeneratorCtx using CryptoProvider from TS1 and algId from C2
      -  Valid instance is returned
   *  -  [TS3]
      -  Call Generate on RandomGeneratorCtx from TS2 with C3
      -  No errors and the returned size is equal to C3
