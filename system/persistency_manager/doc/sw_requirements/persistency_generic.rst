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
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide an API framework for MPU application software components to trigger read or write operations via Key-Value or File Storage in the configured location, as defined by the persistency deployment

.. req-sw:: Reading All Data Items During Startup
   :id: REQ_SW_FV_IF_PDM_GENERIC_02
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   During startup, the persistency module shall read and update all Key-Value or File Storage items in the configured location, as defined by the persistency deployment

.. req-sw:: The Persistency data shall be retained during power cycles
   :id: REQ_SW_FV_IF_PDM_GENERIC_03
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   Configured persistency data shall be retained in non-volatile memory and remain accessible after system power cycles.

.. req-sw:: The eMMC shall contain a partition named “Calib” with a fixed size of 1 MB, reserved for storing the intrinsic calibration file.
   :id: REQ_SW_FV_IF_PDM_MPU_CALIB_01
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: No
   :da_cfr_index: Low

   Adding emmc partition of 1MB to store calibration data   

.. req-sw:: At system startup, the Calib section shall be mounted as a Read-Only drive to ensure protection of stored calibration data.
   :id: REQ_SW_FV_IF_PDM_MPU_CALIB_02
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: No
   :da_cfr_index: Low

   During startup emmc calib partition shall be mounted as Read Only drive

.. req-sw:: During OTA update operations, the Calib section should not be updated by the OTA process to preserve the integrity of intrinsic calibration data.
   :id: REQ_SW_FV_IF_PDM_MPU_CALIB_03
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: No
   :da_cfr_index: Low

   The emmc calib partition should not be updatable via OTA.   

.. req-sw:: Fault Reporting for PDM Write Failure
   :id: REQ_SW_FV_IF_PDM_GENERIC_04
   :da_safety_integrity: ASIL B
   :derives: CB_722054, CB_722052
   :da_general_comment: Reviewed with IEV5KOR, ITG3KOR and VMT2KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_verification_criteria:
                           1. Power on the system.
                           2. Trigger a PDM write operation for the target data item.
                           3. Inject a backend write failure for the configured persistency storage.
                           4. Verify that the PDM write operation is not completed successfully.
                           5. Verify that fault m_FAULT_MPU_PDM_WRITE_FAILURE is raised.

   If PDM write operation cannot be completed because of various reasons, the PDM software shall raise fault m_FAULT_MPU_PDM_WRITE_FAILURE to failure manager.

   Note: The additional information shall contain the reason for the PDM write failure 


.. req-sw:: Fault Reporting for PDM Read Failure
   :id: REQ_SW_FV_IF_PDM_GENERIC_05
   :da_safety_integrity: ASIL B
   :derives: CB_722054, CB_722052
   :da_general_comment: Reviewed with IEV5KOR, ITG3KOR and VMT2KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_verification_criteria:
                           1. Power on the system.
                           2. Trigger a PDM read operation for the target data item.
                           3. Inject a backend read failure for the configured persistency storage.
                           4. Verify that the PDM read operation is not completed successfully.
                           5. Verify that fault m_FAULT_MPU_PDM_READ_FAILURE is raised.

   If PDM read operation cannot be completed because of various reasons, the PDM software shall raise fault m_FAULT_MPU_PDM_READ_FAILURE to failure manager.
   
   Note: The additional information shall contain the reason for the PDM read failure