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

   .. req-sw:: Data Integrity Protection During Write Operations
      :id: REQ_SW_FV_IF_PDM_GENERIC_04
      :da_safety_integrity: ASIL B
      :derives:
      :da_general_comment: 
      :da_safety_relevance: FUSA
      :da_security_relevance: No
      :da_status: Submitted
      :da_verification_criteria: Unit test shall verify that each write operation stores the payload together with a CRC checksum generated from the written data.
      :da_cfr_index: Low

      For every write operation to Key-Value or File Storage, the persistency module shall compute a CRC checksum over the payload and store the checksum together with the corresponding persisted data.

   .. req-sw:: Data Integrity Validation During Read Operations
      :id: REQ_SW_FV_IF_PDM_GENERIC_05
      :da_safety_integrity: ASIL B
      :derives:
      :da_general_comment: 
      :da_safety_relevance: FUSA
      :da_security_relevance: No
      :da_status: Submitted
      :da_verification_criteria: Unit test shall verify that each read operation recalculates the CRC checksum, compares it with the stored checksum, and returns an error if the values differ.
      :da_cfr_index: Low

      For every read operation from Key-Value or File Storage, the persistency module shall recalculate the CRC checksum over the retrieved payload and compare it with the stored checksum. If the checksum values do not match, the module shall reject the data and return an error indicating an integrity failure.