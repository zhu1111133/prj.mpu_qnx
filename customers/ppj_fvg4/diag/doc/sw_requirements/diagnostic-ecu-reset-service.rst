.. _diagnostics_mpu-mcu-ecu-reset-service:

DIAGNOSTICS Software Requirements
=================================
Diagnostic ecu reset - Customer EOL
EcuReset (0x11) Service This service requests the ECU to effectively perform a ECU reset based on the content of the reset Type parameter value in the ECU Reset request message. The ECU Reset positive response message  will be sent before the reset is executed in the ECU. 
Here request is send via doip to mpu and routed to mcu and then mcu performs the reset operation.
And response is send back to mpu and then to doip tester.

.. req-sw:: Ecu Reset service for diagnostics-softReset
   :id: REQ_SW_DIAG_ECURESET_01
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Ecu Reset
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)SW is flashed and running
                              b)Enter 10 03 or 10 01 0r 10 02
                              c)Send 11 03 (softReset)
                              d)positive response is expected and the application restarts(MCU and MPU)
   :da_cfr_index: Low
    
    VRTE shall forward the EcuReset request with subfunction 03 (softReset) to Diag_App.Diag_App shall forward the EcuRequest with subfunction 03 (softReset) to Ov_Dia(MCU) via ipc.
    Ov_Dia shall forward the reset request to SSM and then SSM shall perform the reset operation.
    The SSM API used shall be ssm::itf_functions::rba_socResetItf().
    Request code : 11 03
    Response code : 51 03

.. req-sw:: Ecu Reset service for diagnostics-Invalid message length
   :id: REQ_SW_DIAG_ECURESET_02
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Ecu Reset
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)SW is flashed and running
                              b)Enter 10 03 or 10 01 0r 10 02
                              c)Send 11 03 01
                              d)NRC 13 (Response code : 7F 11 13) is expected
   :da_cfr_index: Low

    VRTE shall send NRC 13 if the request message length is not valid for the given subfunction.

.. req-sw:: Ecu Reset service for diagnostics-Invalid subfunction
   :id: REQ_SW_DIAG_ECURESET_03
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Ecu Reset
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria:
                              a)SW is flashed and running
                              b)Enter 10 03 or 10 01 or 10 02
                              c)Send invalid subfunction
                              d)NRC 12 (Response code : 7F 31 12) is expected
   :da_cfr_index: Low

   VRTE shall send NRC 12 for any subfunction other than 01 (hardReset) or 03 (softReset) as configured in VRTE.

   .. note::
       HardReset APIs are currently not supported , therefore, only SoftReset is implemented.
       While HardReset return a positive response, a manual restart is required afterward. In contrast, SoftReset
       triggers an automatic application restart.