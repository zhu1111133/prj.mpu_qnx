.. _ota_ucmm:

UCMM Software Requirements
=================================

The following chapter describes all requirements for `ucmm`.

.. req-sw:: Functionality of ucmm - component of VpkgFunctionManager
   :id: REQ_SW_FV_IF_OTA_UCMM_01
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide VpkgFunctionManager component which responsible to manage the internal function status inside ucmm.

.. req-sw:: Functionality of ota - component of UcmmProvider
   :id: REQ_SW_FV_IF_OTA_UCMM_02
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide UcmmProvider component which responsible to receive and parse the vehicle package from otaclient.

.. req-sw:: Functionality of ota - component of UcmRequester
   :id: REQ_SW_FV_IF_OTA_UCMM_03
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide UcmRequester component which responsible to request the ota package transfer to UCM.