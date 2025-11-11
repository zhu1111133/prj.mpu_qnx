.. _ota_otaclient:

OTAClient Software Requirements
=================================

The following chapter describes all requirements for `otaclient`.

.. req-sw:: Functionality of otaclient - component of FunctionManager
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_01
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide FunctionManager component which responsible to manage the internal function status inside otaclient.

.. req-sw:: Functionality of ota - component of BootChainProvider
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_02
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide BootChainProvider component which responsible to provide the APIs for read and write the active boot chain.

.. req-sw:: Functionality of ota - component of DiagProvider
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_03
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide DiagProvider component which responsible to process OTA related diagnostic requests and response.

.. req-sw:: Functionality of ota - component of UcmmRequester
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_04
   :da_safety_integrity: ASIL B
   :derives:
   :da_general_comment: 
   :da_safety_relevance: FUSA
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide UcmmRequester component which responsible to request the vehicle package transfer to UCM Master.

   .. toctree::
    :maxdepth: 2

    diagprovider.rst
