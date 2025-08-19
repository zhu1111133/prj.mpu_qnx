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


KeySlot Access Control
======================

.. test_spec:: KeySlotAccessControlTest
   :status: accepted
   :id: TS_BT_KeySlot_AccessControl
   :links: TC_FLATCFG_KEYSTORE
   :tests:
      SB_LIB_ARA_CRYPTO,
      SB_EXE_CRYPTO_DAEMON,
      SWS_CRYPT_EXT_00011,
      SWS_CRYPT_EXT_00012,
      PUB_KEYSLOT,
      TPS_MANI_03271,
      SWS_CRYPT_EXT_00013
   :tags: test_req_based

Qualification tests in this test specification verify the API requirements for the implementation of the abstract class KeySlot.

| **<Pre-Conditions>**
|   1) Unmodified configuration as per test specification is deployed on the system.
|   2) ECU started and AP machine booted with all configured apps running.
|   3) Crypto daemon supports the user process to be launched with non-root privilege.

| **<Configuration>**
|   C1) :ref:`TC_FLATCFG_KEYSTORE KeySlot Private Key`
|   C2) :ref:`TC_FLATCFG_KEYSTORE KeySlot MachineType for ComSecOcToCryptoKeySlotMapping`
|   C3) :ref:`TC_FLATCFG_KEYSTORE KeySlot Wrong Access`

| **<Current Limitations>**
|   1) Access check happens only during LoadKeySlot() call, not during other API calls yet.


**<QT-1 : Load well-known KeySlot for a keyslot which is configured to be used by the application process >**

| **<Objective>**
| Check whether LoadKeySlot() API call succeeds without any error when application process is configured to access the keyslot.
| i.e The UID of the application process mapped to access a keyslot is same as the UID of the test application calling LoadKeySlot()

| **<Summary>**
| Load an existing KeySlot which is configured to be used by an application, LoadKeySlot() call shall succeed and shall not return an error.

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
      -  Valid KeySlot is returned via unique_ptr
      -  SWS_CRYPT_EXT_00011

**<QT-2 : Load non-configured KeySlot>**
| **<Objective>**
| Check the behaviour when LoadKeySlot() API call is performed on a non-configured KeySlot.
| **<Summary>**
| Load a KeySlot which is non-configured to be used by an application, LoadKeySlot() call shall fail and shall return an error.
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
      -  LoadKeySlot should return kAccessViolation
      -  SWS_CRYPT_EXT_00011

**<QT-3 :Try to Load a Machine type Keyslot which is configured to be used by the process>**

| **<Objective>**
| Check whether LoadKeySlot() API call succeeds without any error when application process is configured to access the machine keyslot.
| i.e., The UID of the application process mapped to access a keyslot is one among the UID of the test application calling LoadKeySlot()

| **<Summary>**
| Load an existing KeySlot which is configured to be used by an application, LoadKeySlot() call shall succeed and shall not return an error.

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
      -  TPS_MANI_03271

