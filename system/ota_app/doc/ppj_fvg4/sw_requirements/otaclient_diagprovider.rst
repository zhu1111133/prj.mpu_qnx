.. _ota_otaclient_diagprovider:

DiagProvider Software Requirements
==================================

The following chapter describes all requirements for `diagprovider`.

.. req-sw:: Functionality of diagprovider - diagnostic service handing
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIAGPROVIDER_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall handle and give positive or negative response once ECU received the diagnostic service which defined by customer reprogramming requirement.

.. req-sw:: Functionality of diagprovider - diagnostic reprogramming sequence
   :id: REQ_SW_FV_IF_OTA_OTACLIENT_DIAGPROVIDER_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: System testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   For the first release, the software shall support the reprogramming sequence defined by the FOTA team and customer. 
   The supported download sequence is as follows:

      1. Enter reprogram session
      2. Request download
      3. Request data transfer
      4. Request transfer exit
      5. Request software install
      6. Request read software install status
      7. Request ECU reset

   Only positive cases are considered in this release.

Diagprovider Requirement Details
--------------------------------------------------------
.. toctree::
   :maxdepth: 2

   otaclient_diagprovider_session_control_service.rst
   otaclient_diagprovider_read_data_by_identifier.rst
   otaclient_diagprovider_upload_download_service.rst
   otaclient_diagprovider_routine_control_service.rst
   otaclient_diagprovider_write_data_by_identifier.rst

.. note::
   For first release, all diagnostic service only consider the positive case.