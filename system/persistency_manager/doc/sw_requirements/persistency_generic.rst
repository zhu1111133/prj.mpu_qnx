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

   The emmc calib partition shall not be updatable via OTA application.   

.. req-sw:: Data Integrity Protection During Write Operations
   :id: REQ_SW_FV_IF_PDM_GENERIC_04
   :da_safety_integrity: ASIL B
   :derives: CB_722050
   :da_general_comment: Reviewed with IEV5KOR, ITG3KOR and VMT2KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_verification_criteria:
                           1. Power on the system.
                           2. Trigger the data write operation for the target application.
                           3. Retrieve the stored data from the designated storage location example (/userdata/pdm)
                           4. Compute the CRC using the defined algorithm.
                           5. Compare the computed CRC with the stored CRC to verify data integrity


   The PDM software shall ensure data integrity during write operations by generating a CRC checksum and storing it together with the persisted data
   
   Note:
   PDM software shall use CRC-32 IEEE 802.3 (0x04C11DB7) as the checksum algorithm for ensuring data integrity during write operations.

.. req-sw:: Data Integrity Validation During Read Operations
   :id: REQ_SW_FV_IF_PDM_GENERIC_05
   :da_safety_integrity: ASIL B
   :derives: CB_722050
   :da_general_comment: Reviewed with IEV5KOR, ITG3KOR and VMT2KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_verification_criteria:
                           1. Power on the system.
                           2. Trigger a data write operation and ensure data is stored successfully example (/userdata/pdm)
                           3. Perform a read operation for the stored data.
                           4. Compute CRC using the defined algorithm during the read process.
                           5. Verify the computed CRC matches the stored CRC value for valid data.
                           6. Introduce data corruption and perform a read operation.
                           7. Verify CRC mismatch is detected and default data is send to the application.
                           8. Check the fault m_FAULT_MPU_PDM_INTEGRITY_FAILURE is raised due to integrity failure.

   The PDM software shall validate the integrity of persisted data during read operations by recalculating the CRC checksum and comparing it with the stored checksum.

   Note:
   PDM software shall use CRC-32 IEEE 802.3 (0x04C11DB7) as the checksum algorithm for ensuring data integrity during write operations.

.. req-sw:: Default PDM Data when Integrity Validation Fails
   :id: REQ_SW_FV_IF_PDM_GENERIC_06
   :da_safety_integrity: ASIL B
   :derives: CB_722050
   :da_general_comment: Reviewed with IEV5KOR, ITG3KOR and VMT2KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_verification_criteria:
                           1. Power on the system.
                           2. Trigger a data write operation and ensure data is stored successfully example (/userdata/pdm)
                           3. Perform a read operation for the stored data.
                           4. Compute CRC using the defined algorithm during the read process.
                           5. Verify the computed CRC matches the stored CRC value for valid data.
                           6. Introduce data corruption and perform a read operation.
                           7. Verify CRC mismatch is detected and default data is send to the application.
                          

   The PDM software shall validate the integrity of persisted data during read operations by recalculating the CRC checksum and comparing it with the stored checksum.

   Note:
   PDM software shall use CRC-32 IEEE 802.3 (0x04C11DB7) as the checksum algorithm for ensuring data integrity during write operations.

.. req-sw:: Fault for PDM Data when Integrity Validation Fails
   :id: REQ_SW_FV_IF_PDM_GENERIC_07
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: Reviewed with IEV5KOR, ITG3KOR and VMT2KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_verification_criteria:
                           1. Power on the system.
                           2. Trigger a data write operation and ensure data is stored successfully example (/userdata/pdm)
                           3. Perform a read operation for the stored data.
                           4. Compute CRC using the defined algorithm during the read process.
                           5. Verify the computed CRC matches the stored CRC value for valid data.
                           6. Introduce data corruption and perform a read operation.
                           7. Verify CRC mismatch is detected and default data is sent to the application.
                           8. Check the fault m_FAULT_MPU_PDM_INTEGRITY_FAILURE is raised due to integrity failure

   The PDM software shall validate the integrity of persisted data during read operations by recalculating the CRC checksum and comparing it with the stored checksum.

   Note:
   PDM software shall use CRC-32 IEEE 802.3 (0x04C11DB7) as the checksum algorithm for ensuring data integrity during write operations.