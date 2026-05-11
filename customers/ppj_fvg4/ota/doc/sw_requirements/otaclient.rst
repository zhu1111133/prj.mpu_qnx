.. _ota_otaclient:

OTAClient Software Requirements
=================================

The following chapter describes all requirements for `otaclient`.

.. req-sw:: Functionality of otaclient - component of FunctionManager
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_01
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the FunctionManager thread is created and the internal function status is managed.

   The Exe_OTAClient process shall create FunctionManager thread which responsible to manage the internal function status.

.. req-sw:: Functionality of ota - component of BootChainProvider
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_02
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR 
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the BootChainProvider thread is created and the boot chain status is managed.

   The Exe_OTAClient process shall create BootChainProvider thread which responsible to provide the APIs for read and write the active boot chain.

.. req-sw:: Functionality of ota - component of DiagProvider
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_03
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276528, CB_276537, CB_276538, CB_276541, CB_276542
   :da_general_comment: Reviewed with AEB2KOR 
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the DiagProvider thread is created and the diagnostic requests and response is managed.

   The Exe_OTAClient process shall create DiagProvider thread which responsible to process OTA related diagnostic requests and response.

.. req-sw:: Functionality of ota - component of UcmmRequester
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_04
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR 
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the UcmmRequester thread is created and the vehicle package transfer is managed.

   The Exe_OTAClient process shall create UcmmRequester thread which responsible to request the vehicle package transfer to UCM Master.

.. req-sw:: Functionality of ota - component of VdaRequester
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_05
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR 
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the VdaRequester thread is created and the vehicle driver approval status is managed.

   The Exe_OTAClient process shall create VdaRequester thread which responsible to get the vehicle driver approval.

.. req-sw:: Functionality of ota - component of VsmRequester
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_06
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR 
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the VsmRequester thread is created and the vehicle state is managed.

   The Exe_OTAClient process shall create VsmRequester thread which responsible to get the vehicle state.

.. req-sw:: Functionality of ota - component of VehicleDataRequester
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_07
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR 
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the VehicleDataRequester thread is created and the vehicle data from MCU is managed.

   The Exe_OTAClient process shall create VehicleDataRequester thread which responsible to request the vehicle data from MCU via IPC Instance.

.. req-sw:: Functionality of ota - component of McuCanFlash
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_08
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276528
   :da_general_comment: Reviewed with AEB2KOR 
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the McuCanFlash thread is created and the MCU CAN Flash is managed.

   The Exe_OTAClient process shall create McuCanFlash thread which responsible to perform the MCU CAN flash operations.

.. req-sw:: Functionality of ota - component of SecRequester
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_09
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR 
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the SecRequester thread is created and security verification is managed.

   The Exe_OTAClient process shall create SecRequester thread which responsible to process security verification related operations.

.. req-sw:: Functionality of ota - component of StmRequester
   :id: REQ_SW_PPJ_FVG4_OTA_OTACLIENT_10
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR 
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_test_platform: Debugger_HoL
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Check the log of Exe_OTAClient to verify the StmRequester thread is created and the OTA internal state is managed.

   The Exe_OTAClient process shall create StmRequester thread which responsible to process the OTA internal state management operations.