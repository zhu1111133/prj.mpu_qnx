MutiCryptoProvider
==================

.. test_spec:: MultiCryptoProvider
   :id: TS_BT_MultiCryptoProvider
   :status: accepted
   :tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON


Qualification tests in this test specification verify all functional requirements for
the implementation of multi crypto provider

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|	C1) instanceSpecifier = "wolfssl";
|   C2) instanceSpecifier = "newProviderTDB";
|   C3) String = "Crypto**
|   C4) CryptoErrc = kUsageViolation


**<QT-1 : MultiCryptoProvider>**

| **<Objective>**
| Verify instatiation of different crypto providers

| **<Summary>**
| Instantiate two different crypto providers. Verify correct context creation & key error handling

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   * - Test Step
     - Description
     - Pass Criteria
     - Requirement tested

   * - [TS1]
     - Load crypto provider using C1)
     - Valid CryptoProvider returned
     -

   * - [TS2]
     - Load crypto provider using C2)
     - Valid CryptoProvider returned
     -

   * - [TS3]
     - Using the CryptoProvider from TS1 generate a SymmetricKey
     - Valid SymmetricKey returned
     -

   * - [TS4]
     - Using the CryptoProvider from TS2 generate a SymmetricKey
     - Valid SymmetricKey returned
     -

   * - [TS5]
     - Using the CryptoProvider from TS1 create a SymmetricBlockCipherCtx
     - Valid SymmetricBlockCipherCtx returned
     -

   * - [TS6]
     - Using the CryptoProvider from TS2 create a SymmetricBlockCipherCtx
     - Valid SymmetricBlockCipherCtx returned
     -

   * - [TS7]
     - Set the key from TS3 to the SymmetricBlockCipherCtx from TS2
     - Error kIncompatibleObject returned
     -

   * - [TS8]
     - Set the key from TS4 to the SymmetricBlockCipherCtx from TS1
     - Error kIncompatibleObject returned
     -

   * - [TS9]
     - Set the key from TS3 to the SymmetricBlockCipherCtx from TS1
     - No error returned
     -

   * - [TS10]
     - Set the key from TS4 to the SymmetricBlockCipherCtx from TS2
     - No error returned
     -
