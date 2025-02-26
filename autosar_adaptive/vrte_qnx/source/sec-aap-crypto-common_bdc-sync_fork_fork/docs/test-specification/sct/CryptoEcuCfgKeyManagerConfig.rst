#############################
Crypto EcuCfgKeyManagerConfig
#############################

Software component test of Crypto EcuCfgKeyManagerConfig.

.. test_spec:: EcuCfgKeyManagerConfig
   :id: TS_SCT_ECUCFGKEYMANAGERCONFIG
   :status: accepted
   :tests: SC_SVC_CONFIG
   :links: TC_SCT_FLATCFG_PARSER

| **<Pre-Conditions>**
|   1) Class EcuCfgKeyManagerConfig should be instantiated.

| **<Configuration>**
|   C1) ara::core::InstanceSpecifier "Crypt
|   C2) ara::core::InstanceSpecifier "blabla/foo/bar/baz"
|   C3) ECUCFG_ENV_VAR_ROOTFOLDER = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/flatcfgdata/"
|   C4) ECUCFG_ENV_VAR_ROOTFOLDER = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/Emptyfile/"
|   C5) expectedConfigMapping = ("CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP", "DEFAULT_PROVIDER")
|   C6) expectedProviderMapping = ("DEFAULT_PROVIDER", 1)
|   C7) expectedProviderId = 1
|   C8) expectedSize = 1

**<SCT1_ValidConfiguration>**

| **<Objective>**
| Verify that the configuration maps are filled from a valid configuration.


| **<Summary>**
| Create an EcuCfgKeyManagerConfig configuration
| Parse the proper flatCfg binary file.
| Verify that the maps are filled with the expected data


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set up the environment variable as per C3
      -
   *  -  [TS2]
      -  Call keyManagerConfig.parse()
      -  It will return no error.
   *  -  [TS3]
      -  Call keyManagerConfig.GetCryptoProviderConfigMapping()
      -  It will return the instance specifier to crypto providers map. The map contains C5.
   *  -  [TS4]
      -  Call keyManagerConfig.GetCryptoProviderIdMapping()
      -  It will return the crypto providers to id map. The map contains C6.
   *  -  [TS5]
      -  Call keyManagerConfig.GetCryptoProviderId() with C1. 
      -  It will return the crypto provider id. Return value is C7.

**<SCT2_NotPresentInstanceSpecifier>**

| **<Objective>**
| Verify the case where the request of an non-present instance specifier in the configuration is handled properly. 


| **<Summary>**
| Create an EcuCfgKeyManagerConfig configuration
| Parse the proper flatCfg binary file.
| Request the id of a non-existent instance specifier.
| Request the id of an existent instance specifier.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set up the environment variable as per C3
      -
   *  -  [TS2]
      -  Call keyManagerConfig.parse()
      -  It will return no error.
   *  -  [TS3]
      -  Call keyManagerConfig.GetCryptoProviderId() with C2.
      -  It will return CryptoErrc::kUnreservedResource.
   *  -  [TS4]
      -  Call keyManagerConfig.GetCryptoProviderId() with C1.
      -  It will return no error.

**<SCT3_EmptyFlatCfgBin>**

| **<Objective>**
| Verify that parsing an flatCfg binary file with empty configuration is handled correctly without returning an error.


| **<Summary>**
| Create an EcuCfgKeyManagerConfig configuration
| Parse the flatCfg binary file with empty configuration.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set up the environment variable as per C4.
      -
   *  -  [TS2]
      -  Call keyManagerConfig.parse()
      -
   *  -  [TS3]
      -  Call keyManagerConfig.GetCryptoProviderConfigMapping()
      -  It will return an map with size = C8