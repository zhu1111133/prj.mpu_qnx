.. _byd_ota_otaclient:

OTAClient Software Requirements
=================================

The following chapter describes all requirements for `otaclient`.

.. req-sw:: Functionality of ota - component of DiagProvider
   :id: REQ_SW_BYD_OTA_OTACLIENT_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide DiagProvider component which responsible to process OTA related diagnostic requests and response.

   .. toctree::
    :maxdepth: 2

    otaclient_diagprovider.rst