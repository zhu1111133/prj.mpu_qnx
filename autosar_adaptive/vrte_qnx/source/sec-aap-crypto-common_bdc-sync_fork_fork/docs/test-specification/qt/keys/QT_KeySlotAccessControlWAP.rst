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

.. test_spec:: KeySlotAccessControlWAPTest
   :status: accepted
   :id: TS_BT_KeySlot_AccessControlWAP
   :links: TC_FLATCFG_KEYSTORE
   :tests:
      SB_LIB_ARA_CRYPTO,
      SB_EXE_CRYPTO_DAEMON,
      SWS_CRYPT_EXT_00011,
      SWS_CRYPT_EXT_00012,
      PUB_KEYSLOT,
      SWS_CRYPT_EXT_00013
   :tags: test_req_based

Qualification tests in this test specification verify the API requirements for the implementation of the abstract class KeySlot.

| **<Pre-Conditions>**
|   1) Unmodified configuration as per test specification is deployed on the system.
|   2) ECU started and AP machine booted with all configured apps running.
|   3) Crypto daemon supports the user process to be launched with non-root privilage.

| **<Configuration>**
|   C1) :ref:`TC_FLATCFG_KEYSTORE KeySlot Wrong Access`


| **<Current Limitations>**
|   1) Access check happens only during LoadKeySlot() call, not during other API calls yet.


**<QT-1 : Try to Load a Keyslot which the Application is not configured to access >**

| **<Objective>**
| Check whether LoadKeySlot() API call fails and returns approapriate error code when an application tries to acess a keyslot which it is not configured to access.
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
      -  SWS_CRYPT_EXT_00012
