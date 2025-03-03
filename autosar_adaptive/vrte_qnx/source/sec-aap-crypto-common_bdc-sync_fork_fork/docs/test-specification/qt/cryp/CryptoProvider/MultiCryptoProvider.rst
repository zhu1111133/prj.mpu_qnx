MutiCryptoProvider
==================

.. test_spec:: MultiCryptoProvider
   :id: TS_BT_MultiCryptoProvider
   :status: accepted
   :tests:
      SB_LIB_ARA_CRYPTO,
      SB_EXE_CRYPTO_DAEMON,
      PUB_LOADCRYPTOPROVIDER,
      SWS_CRYPT_20099,
      SWS_CRYPT_20700,
      SWS_CRYPT_20710,
      SWS_CRYPT_20701,
      SWS_CRYPT_00005,
      SWS_CRYPT_40962,
      SWS_CRYPT_20721,
      SWS_CRYPT_40963,
      SWS_CRYPT_20742,
      SWS_CRYPT_23700,
      SWS_CRYPT_23701,
      SWS_CRYPT_40970,
      SWS_CRYPT_20711,
      SWS_CRYPT_01502,
      SWS_CRYPT_23710


Qualification tests in this test specification verify all functional requirements for
the implementation of multi crypto provider

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|	  C1) instanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP";
|   C2) instanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP";
|   C3) instanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_SP1";
|   C4) String = "Crypto**
|   C5) CryptoErrc = kUsageViolation


**<QT-1 : MultiCryptoProvider>**

| **<Objective>**
| Verify instatiation of different crypto providers

| **<Summary>**
| Instantiate three different crypto providers. Verify correct context creation & key error handling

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
     - SWS_CRYPT_20099, SWS_CRYPT_20700, SWS_CRYPT_20701, SWS_CRYPT_00005

   * - [TS2]
     - Load crypto provider using C2)
     - Valid CryptoProvider returned
     - SWS_CRYPT_20099, SWS_CRYPT_20700, SWS_CRYPT_20701, SWS_CRYPT_00005

   * - [TS3]
     - Load crypto provider using C3)
     - Valid CryptoProvider returned
     - SWS_CRYPT_20099, SWS_CRYPT_20700, SWS_CRYPT_20701, SWS_CRYPT_00005

   * - [TS4]
     - Using the CryptoProvider from TS1 generate a SymmetricKey
     - Valid SymmetricKey returned
     - SWS_CRYPT_40962, SWS_CRYPT_20721

   * - [TS5]
     - Using the CryptoProvider from TS2 generate a SymmetricKey
     - Valid SymmetricKey returned
     - SWS_CRYPT_40962, SWS_CRYPT_20721

   * - [TS6]
     - Using the CryptoProvider from TS1 create a SymmetricBlockCipherCtx
     - Valid SymmetricBlockCipherCtx returned
     - SWS_CRYPT_40963, SWS_CRYPT_20742, SWS_CRYPT_23700, SWS_CRYPT_23701, SWS_CRYPT_40970, SWS_CRYPT_20711

   * - [TS7]
     - Using the CryptoProvider from TS2 create a SymmetricBlockCipherCtx
     - Valid SymmetricBlockCipherCtx returned
     - SWS_CRYPT_40963, SWS_CRYPT_20742, SWS_CRYPT_23700, SWS_CRYPT_23701, SWS_CRYPT_40970, SWS_CRYPT_20711

   * - [TS8]
     - Set the key from TS4 to the SymmetricBlockCipherCtx from TS7
     - Error kIncompatibleObject returned
     - SWS_CRYPT_01502, SWS_CRYPT_23710

   * - [TS9]
     - Set the key from TS4 to the SymmetricBlockCipherCtx from TS6
     - Error kIncompatibleObject returned
     - SWS_CRYPT_01502, SWS_CRYPT_23710

   * - [TS10]
     - Set the key from TS4 to the SymmetricBlockCipherCtx from TS6
     - No error returned
     - SWS_CRYPT_01502, SWS_CRYPT_23710

   * - [TS11]
     - Set the key from TS5 to the SymmetricBlockCipherCtx from TS7
     - No error returned
     - SWS_CRYPT_01502, SWS_CRYPT_23710

   * - [TS12]
     - Let the CryptoProvider Uptr go out of scope
     - The destructor of CryptoProvider is called.
     - SWS_CRYPT_20710

