.. _ota_ucmm:

UCMM Software Requirements
=================================

The following chapter describes all requirements for `ucmm`.

.. req-sw:: Functionality of ucmm - component of VpkgFunctionManager
   :id: REQ_SW_FV_IF_OTA_UCMM_01
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_Vpkgmanager to verify the VpkgFunctionManager thread is created and internal function status is managed.

   The Exe_Vpkgmanager process shall create VpkgFunctionManager thread which responsible to manage the internal function status inside ucmm.

.. req-sw:: Functionality of ota - component of UcmmProvider
   :id: REQ_SW_FV_IF_OTA_UCMM_02
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_Vpkgmanager to verify the UcmmProvider component is created and vehicle package is received and parsed.

   The Exe_Vpkgmanager process shall create UcmmProvider thread which responsible to receive and parse the vehicle package from otaclient.

.. req-sw:: Functionality of ota - component of UcmRequester
   :id: REQ_SW_FV_IF_OTA_UCMM_03
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_Vpkgmanager to verify the UcmRequester component is created and ota package transfer is requested.

   The Exe_Vpkgmanager process shall create UcmRequester thread which responsible to request the ota package transfer to UCM.