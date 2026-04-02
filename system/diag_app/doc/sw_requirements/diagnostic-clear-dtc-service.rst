.. _diagnostics_clear-dtc-service:

DIAGNOSTICS CLEAR DTC Software Requirements
===========================================

Diagnostic clear dtc - Customer EOL cleardtc (0x14) Service This service requests to clear all diagnostic trouble codes (DTCs) from ECU memory. Here request is send via doip to mpu and routed to mcu and then mcu performs the clear dtc operation. And response is send back to mpu and then to doip tester.

.. req-sw:: Clear DTC service for diagnostics-clearDTC
   :id: REQ_SW_DIAG_CLEARDTC_01
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Clear DTC
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 or 10 01 0r 10 02
                              c)Send 14 FF FF FF (clearDTC)
                              d)positive response is expected and all DTCs are cleared in the application(MCU)
   :da_cfr_index: Low

   The SW shall send a positive response for the request code 14 FF FF FF and clear all DTCs in the application program. Request code - 14 FF FF FF. Response code - 54.

.. req-sw:: Clear DTC service for diagnostics-clearDTC-nrc78
   :id: REQ_SW_DIAG_CLEARDTC_02
   :da_req_category: req
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Clear DTC
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter 10 03 or 10 01 0r 10 02
                              c)Send 14 FF FF FF (clearDTC)
                              d)NRC 78 is expected When clear dtc operation in (MCU) progress is still in progress.
   :da_cfr_index: Low

    The SW shall send NRC 78 (requestCorrectlyReceived-ResponsePending) when the clearing operation is still in progress.
    Limitation : docan request cannot be send parallelly with this clear dtc request.
    This nrc can be tested in RBS environment only and other nrcs will be added after RBS is available.