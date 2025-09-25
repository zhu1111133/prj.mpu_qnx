.. _persistency_generic:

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
