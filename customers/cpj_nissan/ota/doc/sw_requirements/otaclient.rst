.. _ota_otaclient:

OTAClient Software Requirements
=================================

The following chapter describes all requirements for `otaclient`.

.. req-sw:: Functionality of otaclient - component of FunctionManager
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide FunctionManager component which responsible to manage the internal function status inside otaclient.

.. req-sw:: Functionality of ota - component of BootChainProvider
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide BootChainProvider component which responsible to provide the APIs for read and write the active boot chain.

.. req-sw:: Functionality of ota - component of DiagProvider
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_03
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

.. req-sw:: Functionality of ota - component of UcmmRequester
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide UcmmRequester component which responsible to request the vehicle package transfer to UCM Master.

.. req-sw:: Functionality of ota - component of VdaRequester
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide VdaRequester component which responsible to get the vehicle driver approval.

.. req-sw:: Functionality of ota - component of VsmRequester
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide VsmRequester component which responsible to get the vehicle state.

.. req-sw:: Functionality of ota - component of VehicleDataRequester
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_07
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide VehicleDataRequester component which responsible to request the vehicle data from MCU via IPC Instance.

.. req-sw:: Functionality of ota - component of NissanStateMachine
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_08
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: System testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide NissanStateMachine component which responsible to manage the FOTA state transitions, vehicle condition monitoring, and power-on state recovery for Nissan OTA update process.

   .. toctree::
      :maxdepth: 2

      otaclient_nissanstatemachine.rst