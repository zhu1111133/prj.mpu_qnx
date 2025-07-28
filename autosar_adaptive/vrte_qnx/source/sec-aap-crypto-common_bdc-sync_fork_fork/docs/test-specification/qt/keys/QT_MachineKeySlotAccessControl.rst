..
    ==================================================================================
    C O P Y R I G H T
    ----------------------------------------------------------------------------------
    © 2023 ETAS GmbH

    The reproduction, distribution and utilization of this file as
    well as the communication of its contents to others without express
    authorization is prohibited. Offenders will be held liable for the
    payment of damages. All rights reserved in the event of the grant
    of a patent, utility model or design.


Machine KeySlot Access Control
================================

.. test_spec:: MachineKeySlotAccessControlTest
   :status: accepted
   :id: TS_BT_MachineKeySlot_AccessControl
   :links: TC_FLATCFG_KEYSTORE
   :tests:
      SB_LIB_ARA_CRYPTO,
      SB_EXE_CRYPTO_DAEMON,
      PUB_KEYSLOT,
      TPS_MANI_03271
   :tags: test_req_based

Qualification tests in this test specification verify the API requirements for the implementation of the abstract class KeySlot.

| **<Pre-Conditions>**
|   1) Unmodified configuration as per test specification is deployed on the system.
|   2) ECU started and AP machine booted with all configured apps running.
|   3) Crypto daemon supports the user process to be launched with non-root privilage.

| **<Configuration>**
|   C1) :ref:`TC_FLATCFG_KEYSTORE KeySlot MachineType for ComSecOcToCryptoKeySlotMapping`
|   C2) :ref:`TC_FLATCFG_KEYSTORE KeySlot MachineType for PersistencyDeploymentToCryptoKeySlotMapping - File Storage`
|   C3) :ref:`TC_FLATCFG_KEYSTORE KeySlot MachineType for PersistencyDeploymentToCryptoKeySlotMapping - Key Value Storage`
|   C4) :ref:`TC_FLATCFG_KEYSTORE KeySlot MachineType for PersistencyDeploymentElementToCryptoKeySlotMapping - File`
|   C5) :ref:`TC_FLATCFG_KEYSTORE KeySlot MachineType for PersistencyDeploymentElementToCryptoKeySlotMapping - Key-Value Pair`
|   C6) :ref:`TC_FLATCFG_KEYSTORE KeySlot MachineType mapped by Persistency deployment an Application Process`


| **<Current Limitations>**
|   1) Access check happens only during LoadKeySlot() call, not during other API calls yet.


**<QT-1 : Try to Load a Keyslot which the Application is not configured to access >**

| **<Objective>**
| Check whether LoadKeySlot() API call fails and returns appropriate error code when an application tries to access a keyslot which it is not configured to access.
| i.e The UID of the application process mapped to access a keyslot is different than the UID of the test application calling LoadKeySlot()

| **<Summary>**
| Load an existing keyslot which is configured to be accessed by a different application. LoadKeySlot() shall fail by returning error kAccessViolation.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C1 InstanceSpecifier
      -  Error code kAccessViolation is returned
      -  TPS_MANI_03271


**<QT-2 :Try to Load a Machine Keyslot mapped to persistency file storage  deployment which is configured to be used by the process>**

| **<Objective>**
| Check whether LoadKeySlot() API call succeeds without any error when the process is configured to access the machine keyslot.

| **<Summary>**
| Load an existing KeySlot which is configured to be used by the process, LoadKeySlot() call shall succeed and shall not return an error.
| The UID configured for the process in the execution manifest, which is mapped to the keyslot must match with the UID the test process is launched with.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C2 InstanceSpecifier
      -  Valid KeySlot is returned via unique_ptr
      -  

**<QT-3 :Try to Load Machine Keyslot mapped to persistency key value storage  deployment which is configured to be used by the process>**

| **<Objective>**
| Check whether LoadKeySlot() API call succeeds without any error when application process is configured to access the machine keyslot.


| **<Summary>**
| Load an existing KeySlot which is configured to be used by an application, LoadKeySlot() call shall succeed and shall not return an error.
| The UID configured for the process in the execution manifest, which is mapped to the keyslot must match with the UID the test process is launched with.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C3 InstanceSpecifier
      -  Valid KeySlot is returned via unique_ptr
      -  

**<QT-4 :Try to Load a Machine Keyslot mapped to persistency file storage deployment element (file) which is configured to be used by the process>**

| **<Objective>**
| Check whether LoadKeySlot() API call succeeds without any error when the process is configured to access the machine keyslot.

| **<Summary>**
| Load an existing KeySlot which is configured to be used by the process, LoadKeySlot() call shall succeed and shall not return an error.
| The UID configured for the process in the execution manifest, which is mapped to the keyslot must match with the UID the test process is launched with.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C4 InstanceSpecifier
      -  Valid KeySlot is returned via unique_ptr
      -  

**<QT-5 :Try to Load Machine Keyslot mapped to persistency key value pair deployment which is configured to be used by the process>**

| **<Objective>**
| Check whether LoadKeySlot() API call succeeds without any error when the process is configured to access the machine keyslot.

| **<Summary>**
| Load an existing KeySlot which is configured to be used by the process, LoadKeySlot() call shall succeed and shall not return an error.
| The UID configured for the process in the execution manifest, which is mapped to the keyslot must match with the UID the test process is launched with.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C5 InstanceSpecifier
      -  Valid KeySlot is returned via unique_ptr
      -  


**<QT-6 :Try to Load  a Machine Keyslot mapped to a persistency element which is mapped to be used by an Application process using application instance specifier>**

| **<Objective>**
| Check whether LoadKeySlot() API call succeeds without any error when an application process is configured to access the machine keyslot.


| **<Summary>**
| Load an existing KeySlot which is configured to be used by the process, LoadKeySlot() call shall succeed and shall not return an error.
| The UID configured for the process in the execution manifest, which is mapped to the keyslot must match with the UID the test process is launched with.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C6 InstanceSpecifier
      -  Valid KeySlot is returned via unique_ptr
      -  
