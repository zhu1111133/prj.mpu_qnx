.. _pdm_generic:

`PDM generic`
-------------

The following chapter describes all requirements for `pdmgeneric`.

.. req-sw:: Functionality of fv_pdm - DADDY Interfaces for MCU application software components.
   :id: REQ_SW_FV_IF_PDM_GENERIC_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with UVH4KOR
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide api framework for MCU application software components to trigger read or write operations to nvm.

.. req-sw:: Reading All Data Items During Startup
   :id: REQ_SW_FV_IF_PDM_GENERIC_02
   :da_safety_integrity: ASIL C
   :derives:
   :da_general_comment: Reviewed with UVH4KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   During startup PDM shall update all permanent RAM variables with the values from EEPROM emulation.

.. req-sw:: Peristant ID Classification - PDM shall use the following persistent ID's range to configure data items.
   :id: REQ_SW_FV_IF_PDM_GENERIC_03
   :da_safety_integrity: ASIL C
   :derives:
   :da_general_comment: Reviewed with UVH4KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   For Platform bootloader and platform dataitems, the peristant ID's should be in the Video specific range as mentioned below and same information can be found in excel file.
   ID_Range            |   User_Classification
   1.  0x0000-0x00FF	  |   Cubas
   2.  0x0100-0x0FFF   |   Framework
   3.  0x1000-0x10FF	  |   Flash bootloader
   4.  0x1100-0x17FF	  |   DACore
   5.  0x1800-0x1FFF	  |   Reserved1
   6.  0x2000-0x3FFF	  |   CommonCode
   7.  0x4000-0x4FFF   |   ProductLine
   8.  0x5000-0x5FFF   |   HWVariants
   9.  0x6000-0x7FFF   |   CustomerPlatform
   10. 0x8000-0xDFFF   |   Project
   11. 0xE000-0xFFFF   |   Reserved2

.. req-sw:: Reaction to NVM_RequestFailure during Write
   :id: REQ_SW_FV_IF_PDM_GENERIC_04
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: Reviewed with UVH4KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   PDM shall be able to retry the write request with maximum of 50 iteration when NVM_E_REQ_FAILED is detected during write in the software.

.. req-sw:: CUBAS Integration - Cubas Autosar stack AR45 for MemStack from CDG shall be integrated.
   :id: REQ_SW_FV_IF_PDM_GENERIC_05
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: Reviewed with UVH4KOR
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
