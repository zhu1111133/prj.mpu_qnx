.. _diagnostics_mpu-mcu-ipc:

DIAGNOSTICS Software Requirements
=================================

The following chapter describes all requirements for `General IPC Interface between MPU and MCU`.

.. req-sw:: IPC Initialization_1
   :id: REQ_SW_DIAG_MPU-IPC_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall initialize the IPC transmit (TX) and receive (RX) channels once at startup.

.. req-sw:: IPC Initialization_2
   :id: REQ_SW_DIAG_MPU-IPC_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall set a global status flag, g_ipc_is_ready, and shall be set to true only after both TX and RX channels are successfully initialized.


.. req-sw:: IPC Initialization_3
   :id: REQ_SW_DIAG_MPU-IPC_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall shall log an error and exit gracefully,If IPC initialization fails.

.. req-sw:: Diagnostic Read Operation_1
   :id: REQ_SW_DIAG_MPU-IPC_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall shall log an error and exit gracefully,If IPC initialization fails.

.. req-sw:: Diagnostic Read Operation_2
   :id: REQ_SW_DIAG_MPU-IPC_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The Read service for DID 0x0457 The software shall first check the g_ipc_is_ready status flag.


