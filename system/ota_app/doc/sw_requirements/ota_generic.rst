.. _ota_generic:

Generic OTA Software Requirements
=================================

The following chapter describes all generic requirements for `ota`.

.. req-sw:: Functionality of ota - General requirement for otaclient
   :id: REQ_SW_FV_IF_OTA_GENERIC_01
   :da_safety_integrity: QM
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
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide UCM Master component which responsible to transfer each software package to target device.

.. req-sw:: Functionality of ota - General requirement for UCM
   :id: REQ_SW_FV_IF_OTA_GENERIC_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide UCM component which responsible to process software package and invoke Horizon Api to perform programming.

.. req-sw:: Functionality of ota - General requirement for Version Check (Temporary)
   :id: REQ_SW_FV_IF_OTA_GENERIC_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: System testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall not prevent the execution of new OTA, even if the system software version format is incorrect or the software version of OTA package is less than the current software version.
   Note: This is only a temporary requirement during initial develop stage, aimed at allowing the OTA process when system version was changed or flash of old software on debugging purpose.
   This requirement will be updated promptly after the system software version format is fixed and clear customer requirements regarding version management are obtained.