Diagnostic ecu reset - Customer EOL
EcuReset (0x11) Service This service requests the ECU to effectively perform a ECU reset based on the content of the reset Type parameter value in the ECU Reset request message. The ECU Reset positive response message  will be sent before the reset is executed in the ECU. 
Here request is send via doip to mpu and routed to mcu and then mcu performs the reset operation.
And response is send back to mpu and then to doip tester.

.. req-sw:: CPJ_CHERY Ecu Reset service for diagnostics-HardReset
   :id: REQ_SW_CPJ_CHERY_DIAG_ECURESET_01
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Ecu Reset
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 or 10 01 or 10 02
                              c)Send 11 01 (HardReset)
                              d)positive response is expected and the application restarts(MCU and MPU)
   :da_cfr_index: Low

    .. note::
    HardReset APIs are currently not supported.
    While HardReset return a positive response, a manual restart is required afterward. 
