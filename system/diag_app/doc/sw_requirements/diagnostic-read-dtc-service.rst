.. _diagnostics_readdtc-service:

DIAGNOSTICS READ DTC Software Requirements
===========================================

Diagnostic Read DTC - Customer EOL Read dtc information (0x19) Service This service requests to report all supported diagnostic trouble codes (DTCs) from ECU memory. 
Here request is send via doip to mpu and routed to mcu and then mcu performs the read dtc operation. And response is send back to mpu and then to doip tester.

.. req-sw:: Read DTC service for diagnostics-readDTC-nrc78
   :id: REQ_SW_DIAG_READDTCINFORMATION_01
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DTC Information
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 or 10 01 0r 10 02
                              c)Send 19 0A (ReportAllSupportedDTCs)
                              d)NRC 78 is expected When Read dtc operation in (MCU) progress is still in progress.
   :da_cfr_index: Low

    The SW shall send NRC 78 (requestCorrectlyReceived-ResponsePending) when the read DTC operation is still in progress.
    Limitation : docan request cannot be send parallelly with this read DTC request.

.. req-sw:: Read DTC service for diagnostics-ReportAllSupportedDTCs
   :id: REQ_SW_DIAG_READDTCINFORMATION_02
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DTC Information
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 or 10 01 0r 10 02
                              c)Send 19 0A (ReportAllSupportedDTCs)
                              d)positive response is expected with all supported DTCs in the application(MCU).
   :da_cfr_index: Low

   The SW shall send a positive response for the request code 19 0A and report all supported DTCs. Request code - 19 0A. Response code - 59.