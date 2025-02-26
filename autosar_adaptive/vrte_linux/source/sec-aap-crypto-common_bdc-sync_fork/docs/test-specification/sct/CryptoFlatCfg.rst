##############
Crypto FlatCfg
##############

Software component test of Crypto FlatCfg.

.. test_spec:: FlatCfgParser
   :id: TS_SCT_FLATCFGPARSER
   :status: accepted
   :tests: SC_SVC_CONFIG
   :links: TC_SCT_FLATCFG_PARSER

| **<Pre-Conditions>**
|   1)Class FlatCfgParser should be instantiated.

| **<Configuration>**
|   C1) Empty keySlotConfiguration ara::core::Map<keystore::KeySlotIdType, FlatCfgParser::KeySlotConfigurationType>
|   C2) ECUCFG_ENV_VAR_ROOTFOLDER = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/Emptyfile/"
|   C3) ECUCFG_ENV_VAR_ROOTFOLDER = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/NoModuleInstantiation/"
|   C4) ECUCFG_ENV_VAR_ROOTFOLDER = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/flatcfgdata/"
|   C5) ECUCFG_ENV_VAR_ROOTFOLDER = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/InvalidFolderPath/"
|   C6) ECUCFG_ENV_VAR_ROOTFOLDER = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/NoSwCluster/"
|   C7) ECUCFG_ENV_VAR_ROOTFOLDER = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/NoProvider/"
|   C8) ECUCFG_ENV_VAR_ROOTFOLDER = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/InvalidFlatCfgFile/"

**<SCT1_EmptyFlatCfgFile>**

| **<Objective>**
| Verify that parsing empty flatCfg binary file is handled correctly by returning an appropriate error.


| **<Summary>**
| Parse the empty flatCfg binary file.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set up the environment variable as per C2
      -
   *  -  [TS2]
      -  Call parser.Parse() with keySlotConfiguration, C1 and C2
      -  Return code == FlatCfgErrorCode::kFileEmpty


**<SCT2_NoModuleInstantiation>**

| **<Objective>**
| Verify that parsing flatCfg binary file with no CryptoModuleInstantiation is handled correctly by returning an appropriate error.


| **<Summary>**
| Parse the flatCfg binary file with no CryptoModuleInstantiation.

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
      -  Call parser.Parse() with keySlotConfiguration, C1 and C3
      -  Return code == CryptoErrc::kEmptyContainer

**<SCT3_ValidFlatCfgFile>**

| **<Objective>**
| Verify that parsing proper flatCfg binary file is handled correctly without returning an error.


| **<Summary>**
| Parse the proper flatCfg binary file

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set up the environment variable as per C4
      -
   *  -  [TS2]
      -  Call parser.Parse() with keySlotConfiguration, C1 and C4
      -  Shall not return any error

      
**<SCT4_InvalidFolderPath>**

| **<Objective>**
| Verify that parsing with invalid FlatCfg folder path is handled correctly by returning an appropriate error.


| **<Summary>**
| Parse invalid FlatCfg folder path.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set up the environment variable as per C5
      -
   *  -  [TS2]
      -  Call parser.Parse() with keySlotConfiguration, C1 and C5
      -  Return code == CryptoErrc::kEmptyContainer


**<SCT5_NoSwCluster>**

| **<Objective>**
| Verify that when no flatCfg bin file is present it is handled correctly by returning an appropriate error.


| **<Summary>**
| Parse the folder containing no flatCfgbin file.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set up the environment variable as per C6
      -
   *  -  [TS2]
      -  Call parser.Parse() with keySlotConfiguration, C1 and C6
      -  Return code == CryptoErrc::kEmptyContainer


**<SCT6_NoProvider>**

| **<Objective>**
| Verify that parsing with flatCfg binary file with no Provider is handled correctly by returning an appropriate error.


| **<Summary>**
| Parse the flatCfg binary file with no Provider.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set up the environment variable as per C7
      -
   *  -  [TS2]
      -  Call parser.Parse() with keySlotConfiguration, C1 and C7
      -  Return code == CryptoErrc::kEmptyContainer

**<SCT7_InvalidFlatCfgFile>**

| **<Objective>**
| Verify that parsing with flatCfg binary file generated with wrong functionCluster in json file is handled correctly by returning an appropriate error.
| Certain internal FlatCfg error condtions cannot be covered in SCT but is already covered in UT.


| **<Summary>**
| Parse the flatCfg binary file generated with wrong functionCluster in json file.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set up the environment variable as per C8
      -
   *  -  [TS2]
      -  Call parser.Parse() with keySlotConfiguration, C1 and C8
      -  Return code == FlatCfgErrorCode::kBadName
