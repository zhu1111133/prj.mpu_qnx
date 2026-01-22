.. _diagnostics_vrte_configuration:

CPJ_BYD::VRTE Software Requirements
=================================

DIAGNOSTICS (CPJ_BYD::VRTE) Software Requirements

The following chapter describes project specific requirements for `The VRTE configuration of the CPJ_BYD`.

.. req-sw:: DoIP Configuration Parameters - The system shall support the following DoIP parameters as part of its configuration as per ISO 13400.
   :id: REQ_SW_BYD_DIAG_DOIP_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Configuration Review,Software Test,System Test,Integration Test

   The ECU shall support the following project specific DoIP parameters as part of ISO 13400 compliant configuration and their required values shall be supported:

   - **DoIpProtocolVersion = 2**
