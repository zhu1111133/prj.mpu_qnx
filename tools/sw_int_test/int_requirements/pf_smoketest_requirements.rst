.. _Communication:

`Smoke test communication`
--------------------------

.. req-sw:: Public_CAN_Rx_Tx_Message_Verification
   :id: REQ_SW_SMOKE_TEST_001
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_public_can_message_verification
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: a)Flash the software.
                              b)Open the trace log using CANoe.
                              c)Cross-check the trace log against the database to ensure all defined messages are present.
   :da_cfr_index: Low

   Verify that all the messages defined in the database is available in trace public CAN can network.

.. req-sw:: Private_CAN1_Rx_Tx_Message_Verification
   :id: REQ_SW_SMOKE_TEST_002
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_private_can1_message_verification
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Draft
   :da_verification_criteria: a)Flash the software.
                              b)Open the trace log using CANoe.
                              c)Cross-check the trace log against the database to ensure all defined messages are present.
   :da_cfr_index: Low

   Verify that all the messages defined in the database is available in trace Private CAN1 can network.

.. req-sw:: Private_CAN2_Rx_Tx_Message_Verification
   :id: REQ_SW_SMOKE_TEST_003
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_private_can2_message_verification
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Draft
   :da_verification_criteria: a)Flash the software.
                              b)Open the trace log using CANoe.
                              c)Cross-check the trace log against the database to ensure all defined messages are present.
   :da_cfr_index: Low

   Verify that all the messages defined in the database is available in trace Private CAN2 can network.

.. req-sw:: Private_CAN3_Rx_Tx_Message_Verification
   :id: REQ_SW_SMOKE_TEST_004
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_private_can3_message_verification
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Draft
   :da_verification_criteria: a)Flash the software.
                              b)Open the trace log using CANoe.
                              c)Cross-check the trace log against the database to ensure all defined messages are present.
   :da_cfr_index: Low

   Verify that all the messages defined in the database is available in trace Private CAN3 can network.

.. req-sw:: Diagnostic_Session_Transition_Verification
   :id: REQ_SW_SMOKE_TEST_005
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_diagnostic_session
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: b)Send request 10 01 and Expected Positive Response is  50 01 00 32 01 F4
                              c)Send request 10 03 and Expected Positive Response is  50 03 00 32 01 F4
                              d)Send request 10 01 and Expected Positive Response is  50 01 00 32 01 F4
   :da_cfr_index: Low

   The SW shall send positive response.
   Send request 10 01 and Expected Positive Response is  50 01 00 32 01 F4
   Send request 10 03 and Expected Positive Response is  50 03 00 32 01 F4
   Send request 10 01 and Expected Positive Response is  50 01 00 32 01 F4

.. req-sw:: Read_Clear_DTC_Customer_Failure_Memory
   :id: REQ_SW_SMOKE_TEST_006
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_EOL_read_clear_dtc
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: a)Send Request in physical addressing: 10 01 and Expected Positive Response is  50 01 00 32 01 F4
                              b)Send Request in physical addressing: 19 02 09 and Expected Positive Response is  59 02 FF
                              c)Send Request in physical addressing: 14 FF FF FF and Expected Positive Response is  54
   :da_cfr_index: Low

   The SW shall send positive response.
   Send Request in physical addressing: 10 01 and Expected Positive Response is  50 01 00 32 01 F4
   Send Request in physical addressing: 19 02 09 and Expected Positive Response is  59 02 FF
   Send Request in physical addressing: 14 FF FF FF and Expected Positive Response is  54

.. req-sw:: RBEOL_Secure_Access_Verification
   :id: REQ_SW_SMOKE_TEST_007
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_RBOL_secure_access
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: a)Request 80B528C31EFD and Expected Response is C0B5
                              b)Request 80b57c68 and Expected Response is C0B501
                              c)Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge
                              d)Send RBEOL Security Unlock: 27 62 + response Expected Positive Response is 67 62
   :da_cfr_index: Low

   The SW shall send positive response.
   Request 80B528C31EFD and Expected Response is C0B5
   Request 80b57c68 and Expected Response is C0B501
   Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge
   Send RBEOL Security Unlock: 27 62 + response Expected Positive Response is 67 62

.. req-sw:: Read_Clear_DTC_Bosch_Failure_Memory
   :id: REQ_SW_SMOKE_TEST_008
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_REOL_read_clear_dtc
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: a)Request 80B528C31EFD and Expected Response is C0B5
                              b)Request 80b57c68 and Expected Response is C0B501
                              c)Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge
                              d)Send RBEOL Security Unlock: 27 62 + response Expected Positive Response is 67 62
                              e)Read Request in RBEOL in physical addressing: 19 02 09 and Expected Positive Response is  59 02 FF
                              f)Clear Request in RBEOL in physical addressing: 14 FF FF FF and Expected Positive Response is  54
   :da_cfr_index: Low

   The SW shall send positive response.
   Request 80B528C31EFD and Expected Response is C0B5
   Request 80b57c68 and Expected Response is C0B501
   Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge
   Send RBEOL Security Unlock: 27 62 + response Expected Positive Response is 67 62
   Read Request in RBEOL in physical addressing: 19 02 09 and Expected Positive Response is  59 02 FF
   Clear Request in RBEOL in physical addressing: 14 FF FF FF and Expected Positive Response is  54

.. req-sw:: Diagnostic_Commit_ID_Verification
   :id: REQ_SW_SMOKE_TEST_009
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_commitID
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: a)Request 80B528C31EFD and Expected Response is C0B5
                              b)Request 80b57c68 and Expected Response is C0B501
                              c)Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge
                              d)Send RBEOL Security Unlock: 27 62 + response Expected Positive Response is 67 62
                              e)Read Request in RBEOL in physical addressing: 22 F1 DD  and Expected Positive Response is  62 F1 DD  + Commit ID in hex
   :da_cfr_index: Low

   The SW shall send positive response.
   Request 80B528C31EFD and Expected Response is C0B5
   Request 80b57c68 and Expected Response is C0B501
   Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge
   Send RBEOL Security Unlock: 27 62 + response Expected Positive Response is 67 62
   Read Request in RBEOL in physical addressing: 22 F1 DD  and Expected Positive Response is  62 F1 DD  + Commit ID in hex

.. req-sw:: Startup_Time_Measurement
   :id: REQ_SW_SMOKE_TEST_010
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_startup_time
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: a)Make sure IO port is enabled in canoe. Go to Hardware > Vector I/O > Device > Add and select VN1630/40 I/O
                              b)Turnoff the power supply
                              c)Turn on the power supply and wait till sysvar::IO::VN1600_1::AIN is reaches to =>12 volts
                              d)Note down the time (Start Time) when sysvar::IO::VN1600_1::AIN reaches above 12 volts
                              e)Wait for message ADAS_Visualization (typically message with lowest cycle time)
                              f)Note down the time when message ADAS_Visualization is available (End Time)
                              g)Calculate the Startup Time = End Time - Start Time
                              h)Compare the obtained Startup Time with expected Startup Time
   :da_cfr_index: Low

   The SW shall send positive response.
   Make sure IO port is enabled in canoe. Go to Hardware > Vector I/O > Device > Add and select VN1630/40 I/O
   urnoff the power supply
   Turn on the power supply and wait till sysvar::IO::VN1600_1::AIN is reaches to =>12 volts
   Note down the time (Start Time) when sysvar::IO::VN1600_1::AIN reaches above 12 volts
   Wait for message ADAS_Visualization (typically message with lowest cycle time)
   Note down the time when message ADAS_Visualization is available (End Time)
   Calculate the Startup Time = End Time - Start Time
   Compare the obtained Startup Time with expected Startup Time

.. req-sw:: Diagnostic_Commit_ID_Verification
   :id: REQ_SW_SMOKE_TEST_009
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_smoketest_commitID
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: a)Request 80B528C31EFD and Expected Response is C0B5
                              b)Request 80b57c68 and Expected Response is C0B501
                              c)Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge
                              d)Send RBEOL Security Unlock: 27 62 + response Expected Positive Response is 67 62
                              e)Read Request in RBEOL in physical addressing: 22 F1 DD  and Expected Positive Response is  62 F1 DD  + Commit ID in hex
   :da_cfr_index: Low

   The SW shall send positive response.
   Request 80B528C31EFD and Expected Response is C0B5
   Request 80b57c68 and Expected Response is C0B501
   Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge
   Send RBEOL Security Unlock: 27 62 + response Expected Positive Response is 67 62
   Read Request in RBEOL in physical addressing: 22 F1 DD  and Expected Positive Response is  62 F1 DD  + Commit ID in hex

.. req-sw:: Diagnostic_Release_ID_Verification
   :id: REQ_SW_SMOKE_TEST_011
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_Diagnostic_Release_ID_Verification
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: a)Request 22198D and Expected Response is 62198D+ReleaseID(Hex)
   :da_cfr_index: Low

   The SW shall send positive response.
   Request 22198D and Expected Response is 62198D+Release ID
   Compare the received Release ID with the current Release ID (the one expected for the flashed software) If they match, the verification is successful

.. req-sw:: UID_GID_Check
   :id: REQ_SW_SMOKE_TEST_013
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_UID_GID_Check
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: No applications should run as zero UID and GID
   :da_cfr_index: Low

   Run this command in acore (pidin -F "%a %100N %b %h %p %J %i %U %V") and check the ouptut
   No applications should run as zero UID and GID

.. req-sw:: USS_ASIC_Check
   :id: REQ_SW_SMOKE_TEST_014
   :da_safety_integrity: QM
   :derives:
   :da_general_comment:
   :da_safety_relevance: No
   :da_feature_name: FEATURE_USS_ASIC_Check
   :da_security_relevance: No
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_status: Submitted
   :da_verification_criteria: USS ASIC initialization successfully
   :da_cfr_index: Low

   The MPC4 ECU shall indicate successful USS ASIC initialization by printing the message "USS: ASIC initialization successfully" on the MCU UART during system startup when the 2Box software is executed together with the ASW.
