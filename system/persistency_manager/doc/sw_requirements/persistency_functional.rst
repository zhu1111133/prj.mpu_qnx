.. _persistency_generic:

Definitions, acronyms and abbreviations
=======================================
.. hint::
    This section shall list definitions for terms, acronyms and abbreviations which are applied in this document.

======= =======================================
Acronym Description
======= =======================================
eMMC     embedded MultiMediaCard 
======= =======================================

PERSISTENCY Software Requirements
=================================

The following chapter describes all requirements for `persistency_manager`.

.. req-sw:: Functionality of persistency_manager - Persistency reading and writing Key Value or File Storage.
   :id: REQ_SW_FV_IF_PDM_GENERIC_01
   :da_safety_integrity: ASIL B
   :derives: CB_722047, CB_722048
   :da_feature_name: 
   :da_general_comment: Reviewed with LKH6KOR.
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria:
   :da_cfr_index: Low

   The software shall provide an API framework for MPU application software components to trigger read or write operations via Key-Value or File Storage in the configured location, as defined by the persistency deployment

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Reading All Data Items During Startup
   :id: REQ_SW_FV_IF_PDM_GENERIC_02
   :da_safety_integrity: ASIL B
   :derives: CB_722046
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   During startup, the persistency module shall read and update all Key-Value or File Storage items in the configured location, as defined by the persistency deployment

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: The Persistency data shall be retained during power cycles
   :id: REQ_SW_FV_IF_PDM_GENERIC_03
   :da_safety_integrity: ASIL B
   :derives: CB_722047, CB_722048
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   Configured persistency data shall be retained in non-volatile memory and remain accessible after system power cycles.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Immediate Write of Changed Persistency Data
   :id: REQ_SW_FV_IF_PDM_GENERIC_04
   :da_safety_integrity: ASIL B
   :derives: CB_722047
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   If requested by the application software and the provided data has changed, the persistency module shall immediately write the data into non-volatile memory.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Persistency Write at End of ECU Power Cycle
   :id: REQ_SW_FV_IF_PDM_GENERIC_05
   :da_safety_integrity: ASIL B
   :derives: CB_722048
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   At the end of the ECU power cycle, the persistency module shall write the data provided by the application software into non-volatile memory.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Reporting Status of the Most Recent Persistency Operation
   :id: REQ_SW_FV_IF_PDM_GENERIC_06
   :da_safety_integrity: ASIL B
   :derives: CB_722049
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The persistency module shall provide the application software with the status of the most recent read or write operation.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: CRC-Protected Persistency Storage
   :id: REQ_SW_FV_IF_PDM_GENERIC_07
   :da_safety_integrity: ASIL B
   :derives: CB_722050
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Will be updated after the test application is set up for testing the requirement.
   :da_cfr_index: Low
   note
   The persistency module shall support storing configured data items in non-volatile memory together with a cyclic redundancy check for integrity verification, depending on the criticality of the data.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Redundant Persistency Storage
   :id: REQ_SW_FV_IF_PDM_GENERIC_08
   :da_safety_integrity: ASIL B
   :derives: CB_722051
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The persistency module shall support redundant storage of configured data items in non-volatile memory, depending on the criticality of the data.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Integrity Verification of Persistency Data During Read
   :id: REQ_SW_FV_IF_PDM_GENERIC_09
   :da_safety_integrity: ASIL B
   :derives: CB_722052
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   During read operations, the persistency module shall verify the integrity of configured data items using the configured cyclic redundancy check and/or redundancy mechanism and shall report detected failures to fault management via an event.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Failure Detection and Reporting for Persistency Operations
   :id: REQ_SW_FV_IF_PDM_GENERIC_11
   :da_safety_integrity: ASIL B
   :derives: CB_722054
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The persistency module shall detect failures during read and write operations and shall report detected failures to fault management via an event.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Default Data Provision After Read Failure
   :id: REQ_SW_FV_IF_PDM_GENERIC_12
   :da_safety_integrity: ASIL B
   :derives: CB_722055
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   In case of a detected read failure, the persistency module shall provide the configured default data to the application software.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Compatibility Check for Stored Persistency Data
   :id: REQ_SW_FV_IF_PDM_GENERIC_13
   :da_safety_integrity: ASIL B
   :derives: CB_722056
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   Before executing a read or write operation, the persistency module shall check the compatibility of the stored non-volatile data against the current software version.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Default Data Provision After Incompatible Read Data
   :id: REQ_SW_FV_IF_PDM_GENERIC_14
   :da_safety_integrity: ASIL B
   :derives: CB_722057
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   If stored non-volatile data is determined to be incompatible during a read operation, the persistency module shall provide the configured default data to the application software.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: Overwrite of Incompatible Data During Write
   :id: REQ_SW_FV_IF_PDM_GENERIC_15
   :da_safety_integrity: ASIL B
   :derives: CB_722058
   :da_feature_name:
   :da_general_comment: Reviewed with LKH6KOR, IEV5KOR, ITG3KOR, and BAAC1KOR.
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_test_platform: Debugger_SoL
   :da_req_category: REQ
   :da_status: Agreed
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   If stored non-volatile data is determined to be incompatible during a write operation, the persistency module shall overwrite it with the newly provided compatible data without notifying the application software.

.. note::
      Verification criteria will be updated after the test application is set up for testing the requirement.

.. req-sw:: The eMMC shall contain a partition named “Calib” with a fixed size of 1 MB, reserved for storing the intrinsic calibration file.
   :id: REQ_SW_FV_IF_PDM_MPU_CALIB_01
   :da_safety_integrity: ASIL B
   :derives: CB_722050
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: No
   :da_cfr_index: Low

   Adding emmc partition of 1MB to store calibration data   

.. req-sw:: At system startup, the Calib section shall be mounted as a Read-Only drive to ensure protection of stored calibration data.
   :id: REQ_SW_FV_IF_PDM_MPU_CALIB_02
   :da_safety_integrity: ASIL B
   :derives: CB_722046, CB_722053
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: No
   :da_cfr_index: Low

   During startup emmc calib partition shall be mounted as Read Only drive

.. req-sw:: During OTA update operations, the Calib section should not be updated by the OTA process to preserve the integrity of intrinsic calibration data.
   :id: REQ_SW_FV_IF_PDM_MPU_CALIB_03
   :da_safety_integrity: ASIL B
   :derives: CB_722050, CB_722053
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: No
   :da_cfr_index: Low

   The emmc calib partition should not be updatable via OTA.   