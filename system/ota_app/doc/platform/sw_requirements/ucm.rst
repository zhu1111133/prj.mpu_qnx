.. _ota_ucm:

UCM Software Requirements
=================================

The following chapter describes all requirements for `ucm`.

.. req-sw:: Functionality of ucm - component of PkgFunctionManager
   :id: REQ_SW_FV_IF_OTA_UCM_01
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
                              c)Check the log of Exe_Pkgmanager to verify the PkgFunctionManager thread is created and internal function status is managed.

   The Exe_Pkgmanager process shall create PkgFunctionManager thread which responsible to manage the internal function status inside ucm.

.. req-sw:: Functionality of ota - component of UcmProvider
   :id: REQ_SW_FV_IF_OTA_UCM_02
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
                              c)Check the log of Exe_Pkgmanager to verify the UcmProvider component is created and ota package is received and parsed.

   The Exe_Pkgmanager process shall create UcmProvider thread which responsible to receive and parse the ota package from ucmm.

.. req-sw:: Functionality of ota - component of DriveUpdater
   :id: REQ_SW_FV_IF_OTA_UCM_03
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
                              c)Check the log of Exe_Pkgmanager to verify the DriveUpdater component is created and Horizon Api is invoked for programming.

   The Exe_Pkgmanager process shall create DriveUpdater thread which responsible to invoke Horizon Api to perform programming of the ota package.