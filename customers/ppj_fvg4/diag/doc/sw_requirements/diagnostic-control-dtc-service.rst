.. _diagnostics_control-dtc-setting-service:

DIAGNOSTICS Control DTC setting Software Requirements
===========================================

Diagnostic Control DTC setting - Customer EOL controldtcsetting (0x85) Service This service requests to control all diagnostic trouble codes(DTCs) enable or disable. 
Here request is send via doip to mpu and routed to mcu and then mcu performs the enable or disable dtc operation. And response is send back to mpu and then to doip tester.

.. req-sw:: Control DTC setting in an unsupported session
   :id: REQ_SW_DIAG_CONTROLDTC_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Control DTC setting
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Send valid length request seed in unsupported session(valid is extended)
                              c) NRC 7F(Response code : 7F 85 7F) is expected.
   :da_cfr_index: Low

   The SW shall send NRC 7F(service not supported in active diagnostic session) for invalid session.

.. req-sw:: Control DTC setting in invalid subfunction
   :id: REQ_SW_DIAG_CONTROLDTC_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Control DTC setting
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Enter into extended session
                              c) Send invalid subfunction(valid are 0x01 for enable DTC and 0x02 for disable DTC)
                              d) NRC 12(Response code : 7F 85 12) is expected.
   :da_cfr_index: Low

   The SW shall send NRC 12 for any other subfunctions sent.

.. req-sw:: Control DTC setting with an invalid length
   :id: REQ_SW_DIAG_CONTROLDTC_03
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Control DTC setting
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              c) Enter into extended session
                              d) Send invalid length(valid is 2 bytes)
                              e) NRC 13(Response code : 7F 85 13) is expected.
   :da_cfr_index: Low

   The SW shall send NRC 13 for invalid length.

.. req-sw:: Disable and Enable DTC
   :id: REQ_SW_DIAG_CONTROLDTC_04
   :da_req_category: req
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Control DTC setting
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter extended(10 03).
                              c)Send 85 02 (Disable DTC)
                              d)positive response is expected and all DTCs are disabled in the application(MCU)
                              e)Send 85 01 (Enable DTC)
                              f)positive response is expected and all DTCs are enabled in the application(MCU)
   :da_cfr_index: Low

   The SW shall send a positive response for the request code 85 02 and disable all DTCs in the application program. 
   for disabling DTC Request code is 85 02 and Response code is C5 02.
   for disabling DTC Request code is 85 01 and Response code is C5 01.


.. req-sw:: Control DTC from extended to default
   :id: REQ_SW_DIAG_CONTROLDTC_05
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Control DTC setting
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Send valid request in extended session : 85 02(valid is extended)
                              c) postive response c5 02  is expected.
   :da_cfr_index: Low

   The Diag_App shall send a positive response for disable dtc request in extended session.
   If extended session is switched to default ,then disabled DTCs will be enabled due to this session change.
