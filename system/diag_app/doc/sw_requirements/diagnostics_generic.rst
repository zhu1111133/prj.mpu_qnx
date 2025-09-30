.. _diagnostics_generic:

DIAGNOSTICS Software Requirements
=================================

The following chapter describes all requirements for `diag_app`.

.. req-sw:: Functionality of diag_app - Diagnostics will read hardcoded value from the Read DID.
   :id: REQ_SW_FV_IF_DIAG_GENERIC_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide an API framework for MPU application software components to trigger read operations , as defined by the diag_app deployment

