KeyStorageProvider
==================

.. test_spec:: KeyStorageProvider
   :status: accepted
   :id: TS_BT_KeyStorageProvider
   :links: TC_FLATCFG_KEYSTORE
   :tests:
      SB_LIB_ARA_CRYPTO,
      SB_EXE_CRYPTO_DAEMON,
      SWS_CRYPT_30100,
      SWS_CRYPT_30101,
      SWS_CRYPT_30110,
      SWS_CRYPT_30115,
      PUB_KEYSTORAGEPROVIDER,
      PUB_LOADKEYSTORAGEPROVIDER

Verification of KeyStorageProvider class

| **<Pre-Conditions>**
|  1) Crypto binaries including dependencies present on target

| **<Configuration>**
|  C1) ara::core::InstanceSpecifier "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2"
|  C2) ara::core::InstanceSpecifier "an/unknown/keyslot"

**<QT-1 : KeyStorageProvider Load existing KeySlot>**

| **<Objective>**
| Check the correct behavior of KeyStorageProvider LoadKeySlot in a positive case.

| **<Summary>**
| Create KeyStorageProvider instance and load an well-known KeySlot.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Call LoadKeyStorageProvider() in order to option an instance of a KeyStorageProvider.
      -  A valid unique_ptr containing a KeyStorageProvider shall be received.
      -  SWS_CRYPT_30100, SWS_CRYPT_30101
   *  -  [TS2]
      -  Call LoadKeySlot() with C1)
      -  A valid result, shall be returned containing a valid KeySlot::Uptr
      -  SWS_CRYPT_30115
   *  -  [TS3]
      - Let the KeyStorageProvider Uptr go out of scope
      - -
      - SWS_CRYPT_30110

**<QT-2 : KeyStorageProvider Load unknown KeySlot>**

| **<Objective>**
| Check the correct behavior of KeyStorageProvider LoadKeySlot in a negative case.

| **<Summary>**
| Create KeyStorageProvider instance and try to load an unknown KeySlot.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Call LoadKeyStorageProvider() in order to option an instance of a KeyStorageProvider.
      -  A valid unique_ptr containing a KeyStorageProvider shall be received.
      -  SWS_CRYPT_30100, SWS_CRYPT_30101
   *  -  [TS2]
      -  Call LoadKeySlot() with C2)
      -  The returned result shall contain an kUnreservedResource error.
      -  SWS_CRYPT_30115
