.. _ota_generic:

Generic OTA Software Requirements
=================================

The following chapter describes all generic requirements for `ota`.

.. req-sw:: Functionality of ota - General requirement for otaclient
   :id: REQ_SW_FV_IF_OTA_GENERIC_01
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide otaclient component which responsible to download OTA package from OTA Server Backend, prepare package for UCM Master.

.. req-sw:: Functionality of ota - General requirement for UCM Master
   :id: REQ_SW_FV_IF_OTA_GENERIC_02
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide UCM Master component which responsible to transfer each software package to target device.

.. req-sw:: Functionality of ota - General requirement for UCM
   :id: REQ_SW_FV_IF_OTA_GENERIC_03
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide UCM component which responsible to process software package and invoke Horizon Api to perform programming.
