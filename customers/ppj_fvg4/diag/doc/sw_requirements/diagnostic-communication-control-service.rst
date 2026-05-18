.. _diagnostics_communication-control-service:

DIAGNOSTICS COMMUNICATION CONTROL SERVICE Software Requirements
===========================================

 The communication control service (0x28) is used by the tester, to switch on/off the transmission and/or the reception of certain messages of ECU. The following chapter describes all requirements for Diagnostic communication Control Service .
 Here request is send via doip to mpu and routed to mcu and then mcu performs the operation. And response is send back to mpu and then to doip tester.


.. req-sw:: CommunicationControl service in an unsupported session
   :id: REQ_SW_DIAG_COMMUNICATIONCONTROL_01
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Communication control
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Send valid request in unsupported session(valid is extended)
                              c) NRC 7F(Response code : 7F 28 7F) is expected.
   :da_cfr_index: Low

   VRTE shall send NRC 7F(service not supported in active diagnostic session) for invalid session(default and programming session when a valid CommunicationControl request is received.)
   For communication control only extended session is configured as valid session and other sessions are considered as invalid sessions.

.. req-sw:: CommunicationControl service for diagnostics - Supported SubFunctions
   :id: REQ_SW_DIAG_COMMUNICATIONCONTROL_02
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: reviewed by Reviewed by NJR5KOR-dev team and by VMT2KOR system testing team
   :da_test_platform: BSW_HoL
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)SW is flashed and running
                              b)Enter 10 03
                              c)Send 28 00 F1 (or) 28 01 F1 (0x00 and 0x01 are subfunctions, 0xF1 is communication type)
                                SubFunction 0x00 : Enable Rx and Tx
                                SubFunction 0x01 : Enable Rx and Disable Tx
                              d)positive response is expected
   :da_cfr_index: Low

    VRTE shall send  a positive response for CommunicationControl request with subfunctions 0x00 and 0x01 with a valid request message format.
    Request code : 28 00 F1 (or) 28 01 F1
    Response code : 68 00  (or) 68 01

.. req-sw:: CommunicationControl service for diagnostics - Supported Communication Type
   :id: REQ_SW_DIAG_COMMUNICATIONCONTROL_03
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: reviewed by Reviewed by NJR5KOR-dev team and by VMT2KOR system testing team
   :da_test_platform: BSW_HoL
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)SW is flashed and running
                              b)Enter 10 03
                              c)Send 28 00 F1 (or) 28 00 F3 (0x00 is subfunction, 0xF1 and 0xF3 is communication type)
                                Communication Type Byte 0xF1 : Disable/Enable Normal communication messages to ECU/node from which channel/network request is received on
                                Communication Type Byte 0xF3 : Disable/Enable Normal communication messages and Network Management communication messages to ECU/node
                                                               from which channel/network request is received on
                              d)positive response is expected
   :da_cfr_index: Low

    The Diag_App shall send a positive response for CommunicationControl request with Communication Type Byte 0xF1 and 0xF3 with a valid request message format.
    Request code : 28 00 F1 (or) 28 00 F3
    Response code : 68 00  (or) 68 00


.. req-sw:: CommunicationControl service for diagnostics - Invalid SubFunction
   :id: REQ_SW_DIAG_COMMUNICATIONCONTROL_04
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: reviewed by Reviewed by NJR5KOR-dev team and by VMT2KOR system testing team
   :da_test_platform: BSW_HoL
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)SW is flashed and running
                              b)Enter 10 03
                              c)Send 28 02 F1 (02 - Invalid SubFunction)
                              d)NRC 0x12 is expected
   :da_cfr_index: Low

    VRTE shall send NRC 0x12 (SubFunction Not Supported) for CommunicationControl request,
    with invalid subfunction in request message.
    Request code : 28 02 F1 (02 - Invalid SubFunction)
    Response code : 7F 28 12

.. req-sw:: CommunicationControl service for diagnostics - Invalid Communication Type
   :id: REQ_SW_DIAG_COMMUNICATIONCONTROL_04
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: reviewed by Reviewed by NJR5KOR-dev team and by VMT2KOR system testing team
   :da_test_platform: BSW_HoL
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)SW is flashed and running
                              b)Enter 10 03
                              C)Send 28 00 01 (01 - Invalid Communication Type)
                              D)NRC 0x31 is expected
   :da_cfr_index: Low

    The Diag_App shall send NRC 0x31 (Request Out of Range) for CommunicationControl request,
    if Diag app receives communication types other than F1 and F3.
    Request code : 28 00 01 (01 - Invalid Communication Type)
    Response code : 7F 28 31

.. req-sw:: CommunicationControl service for diagnostics - check preconditions
   :id: REQ_SW_DIAG_COMMUNICATIONCONTROL_05
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: reviewed by Reviewed by NJR5KOR-dev team and by VMT2KOR system testing team
   :da_test_platform: BSW_HoL
   :da_feature_name:
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)SW is flashed and running
                              b)Enter 10 03
                              d)simulate invalid signals as preconditions.
                                Below are valid preconditions(For positive case, both preconditions should be valid):
                                1. vehicle speed < 3 km/h
                                2. engine speed = 0 rpm
                              e)Send 28 00 F1 (send any valid request message)
                              f)NRC 0x22 is expected
   :da_cfr_index: Low

    The Diag_App shall send NRC 0x22 (Conditions Not Correct) for CommunicationControl request,
    if below preconditions are not met:
     1. vehicle speed < 3 km/h
     2. engine speed = 0 rpm
     When any of the above preconditions is not met.
    Request code : 28 00 F1 (Make sure invalid precondition is set and send any valid request message)
    Response code : 7F 28 22


   .. req-sw:: CommunicationControl service from extended to default
   :id: REQ_SW_DIAG_COMMUNICATIONCONTROL_06
   :da_safety_integrity: QM
   :derives: 
   :da_general_comment: Reviewed by NJR5KOR-dev team and VMT2KOR-systemtest team.
   :da_test_platform: BSW_HoL
   :da_feature_name: Communication control
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Send valid request in extended session : 28 01 F3(valid is extended)
                              c) postive response 68 01  is expected.
   :da_cfr_index: Low

   The Diag_App shall send a positive response for CommunicationControl request with Communication Type 0xF3 with relevant messages disabled in can trace.
   If extended session is switched to default ,then disabled messages will be enabled due to this session change