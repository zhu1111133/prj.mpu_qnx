.. _test_case_PF_Integration:

`Smoketest test case design`
----------------------------

.. test-case:: TEST_CASE_PF_INT_MPC4_Public_CAN_Rx_Tx_Message_Verification_001
   :id: TEST_CASE_PF_INT_MPC4_Public_CAN_Rx_Tx_Message_Verification_001
   :testcase_name: TEST_CASE_PF_INT_MPC4_Public_CAN_Rx_Tx_Message_Verification_001
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_001
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_public_can_message_verification
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform a hard reset of the ECU. Verify that the camera is functioning correctly.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: 68b13b42-1574-4569-9bec-86c5896bd422
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Ensure CAN Communication exists In public CAN
    3. Check each Message on the Network is transmitted/received as per messages defined in DBC

.. test-case:: TEST_CASE_PF_INT_MPC4_Private_CAN1_Rx_Tx_Message_Verification_002
   :id: TEST_CASE_PF_INT_MPC4_Private_CAN1_Rx_Tx_Message_Verification_002
   :testcase_name: TEST_CASE_PF_INT_MPC4_Private_CAN1_Rx_Tx_Message_Verification_002
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_002
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_private_can1_message_verification
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform a hard reset of the ECU. Verify that the camera is functioning correctly.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: 277a3f65-6924-4e1d-9c75-84510445cb14
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Ensure CAN Communication exists In Private CAN1
    3. Check each Message on the Network is transmitted/received as per messages defined in DBC

.. test-case:: TEST_CASE_PF_INT_MPC4_Private_CAN2_Rx_Tx_Message_Verification_003
   :id: TEST_CASE_PF_INT_MPC4_Private_CAN2_Rx_Tx_Message_Verification_003
   :testcase_name: TEST_CASE_PF_INT_MPC4_Private_CAN2_Rx_Tx_Message_Verification_003
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_003
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_private_can2_message_verification
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform a hard reset of the ECU. Verify that the camera is functioning correctly.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: 198adba3-87f7-46b3-86fd-5cc8ea1933df
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Ensure CAN Communication exists In Private CAN2
    3. Check each Message on the Network is transmitted/received as per messages defined in DBC

.. test-case:: TEST_CASE_PFI_NT_MPC3_Private_CAN3_Rx_Tx_Message_Verification_004
   :id: TEST_CASE_PFI_NT_MPC3_Private_CAN3_Rx_Tx_Message_Verification_004
   :testcase_name: TEST_CASE_PFI_NT_MPC3_Private_CAN3_Rx_Tx_Message_Verification_004
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_004
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_private_can3_message_verification
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform a hard reset of the ECU. Verify that the camera is functioning correctly.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: 9d162ba3-1fc5-47b7-82f2-d25cd0ed8274
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Ensure CAN Communication exists In Private CAN3
    3. Check each Message on the Network is transmitted/received as per messages defined in DBC

.. test-case:: TEST_CASE_PF_INT_MPC4_Diagnostic_Session_Transition_Verification_005
   :id: TEST_CASE_PF_INT_MPC4_Diagnostic_Session_Transition_Verification_005
   :testcase_name: TEST_CASE_PF_INT_MPC4_Diagnostic_Session_Transition_Verification_005
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_005
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_diagnostic_session
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: af57b89b-1111-40c3-860f-646dd63ebdfe
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Send request 10 01 and Expected Positive Response is  50 01 00 32 01 F4
    3. Send request 10 03 and Expected Positive Response is  50 03 00 32 01 F4
    4. Send request 10 01 and Expected Positive Response is  50 01 00 32 01 F4

.. test-case:: TEST_CASE_PF_INT_MPC4_Read_Clear_DTC_Customer_Failure_Memory_006
   :id: TEST_CASE_PF_INT_MPC4_Read_Clear_DTC_Customer_Failure_Memory_006
   :testcase_name: TEST_CASE_PF_INT_MPC4_Read_Clear_DTC_Customer_Failure_Memory_006
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_006
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_EOL_read_clear_dtc
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: 59b1078a-1732-4151-b537-49051f63c85b
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Send Request in physical addressing: 10 01 and Expected Positive Response is  50 01 00 32 01 F4
    3. Send Request in physical addressing: 19 02 09 and Expected Positive Response is  59 02 FF
    4. Send Request in physical addressing: 14 FF FF FF and Expected Positive Response is  54

.. test-case:: TEST_CASE_PF_INT_MPC4_RBEOL_Secure_Access_Verification_007
   :id: TEST_CASE_PF_INT_MPC4_RBEOL_Secure_Access_Verification_007
   :testcase_name: TEST_CASE_PF_INT_MPC4_RBEOL_Secure_Access_Verification_007
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_007
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_RBOL_secure_access
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: 4b4c786e-0b78-4aaa-945d-10c99b2654ae
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Enter into plant mode 1 with Request 80B528C31EFD and Expected Response is C0B5
    3. Enter into plant mode 2 with Request 80b57c68 and Expected Response is C0B501
    4. Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge (6761003081A28001018101008A01009008000000000000000091300000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000009F2022524241325241444152355F312F434F4D4D4F4E313A434E3A44554D4D5930303030319F210F2B06010401A94693481502010F00009F2210000000000000000100000000000000009F231000000000000000010000000000000000)
    5. Send RBEOL Security Unlock: 27 62 + response (308201788001018101019F29404196AB6D53D6F667DAB10934BC57EDDBC7A0B087C3B9DD75AC940D02245C27AC30B79B9BC2F16A50A3285EB9D4E25AFFC6DEBA7C3A46D5C18D4E227F43080084BF2A82012A048201267F218201217F4E81DA5F2901004222524241325241444152355F312F434F4D4D4F4E313A434E3A44554D4D5930303030317F4952060D2B06010401A946934815010802864104699962DFFB4AB382CCFFCAD0A91464CD843E17FD85836E7D6CD533EC9BCDE8D1827B44F93671335395D317D9FE5A44247CB0E8D5CB75B88AF0FE6BD728D1C4E35F202252424134463039353746313636383733413144433A504E3A44554D4D5930303030337F4C23060F2B06010401A94693481502010F00005310200000000000000100000000000000005F25060205000502095F24060209000402095F3740D1CC6370909F4462EDA265F117D7DEA36751E1A250545FA92BDB1D4F1ADB47F39DC42541AE665B68A8426511EF497213E598527FF187ADA042C086371AD222FF) and Expected Positive Response is 67 62

.. test-case:: TEST_CASE_PF_INT_MPC4_Read_Clear_DTC_Bosch_Failure_Memory_008
   :id: TEST_CASE_PF_INT_MPC4_Read_Clear_DTC_Bosch_Failure_Memory_008
   :testcase_name: TEST_CASE_PF_INT_MPC4_Read_Clear_DTC_Bosch_Failure_Memory_008
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_008
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_REOL_read_clear_dtc
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: e64f1502-9754-4923-b159-9a36b58438d8
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Enter into plant mode 1 with Request 80B528C31EFD and Expected Response is C0B5
    3. Enter into plant mode 2 with Request 80b57c68 and Expected Response is C0B501
    4. Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 62
    5. Read Request in RBEOL in physical addressing: 19 02 09 and Expected Positive Response is  59 02 FF
    6. Clear Request in RBEOL in physical addressing: 14 FF FF FF and Expected Positive Response is  54

.. test-case:: TEST_CASE_PF_INT_MPC4_Diagnostic_Commit_ID_Verification_009
   :id: TEST_CASE_PF_INT_MPC4_Diagnostic_Commit_ID_Verification_009
   :testcase_name: TEST_CASE_PF_INT_MPC4_Diagnostic_Commit_ID_Verification_009
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_009
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_commitID
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: 4a49873e-4bd5-4600-a913-d155ceeb8f9e
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Enter into plant mode 1 with Request 80B528C31EFD and Expected Response is C0B5
    3. Enter into plant mode 2 with Request 80b57c68 and Expected Response is C0B501
    4. Send RBEOL Security Unlock: 27 61 and Expected Positive Response is 67 61 + challenge (6761003081A28001018101008A01009008000000000000000091300000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000009F2022524241325241444152355F312F434F4D4D4F4E313A434E3A44554D4D5930303030319F210F2B06010401A94693481502010F00009F2210000000000000000100000000000000009F231000000000000000010000000000000000)
    5. Send RBEOL Security Unlock: 27 62 + response (308201788001018101019F29404196AB6D53D6F667DAB10934BC57EDDBC7A0B087C3B9DD75AC940D02245C27AC30B79B9BC2F16A50A3285EB9D4E25AFFC6DEBA7C3A46D5C18D4E227F43080084BF2A82012A048201267F218201217F4E81DA5F2901004222524241325241444152355F312F434F4D4D4F4E313A434E3A44554D4D5930303030317F4952060D2B06010401A946934815010802864104699962DFFB4AB382CCFFCAD0A91464CD843E17FD85836E7D6CD533EC9BCDE8D1827B44F93671335395D317D9FE5A44247CB0E8D5CB75B88AF0FE6BD728D1C4E35F202252424134463039353746313636383733413144433A504E3A44554D4D5930303030337F4C23060F2B06010401A94693481502010F00005310200000000000000100000000000000005F25060205000502095F24060209000402095F3740D1CC6370909F4462EDA265F117D7DEA36751E1A250545FA92BDB1D4F1ADB47F39DC42541AE665B68A8426511EF497213E598527FF187ADA042C086371AD222FF) and Expected Positive Response is 67 62
    6. Read Request in RBEOL in physical addressing: 22 F1 DD  and Expected Positive Response is  62 F1 DD  + Commit ID in hex

.. test-case:: TEST_CASE_PF_INT_MPC4_Startup_Time_Measurement_010
   :id: TEST_CASE_PF_INT_MPC4_Startup_Time_Measurement_010
   :testcase_name: TEST_CASE_PF_INT_MPC4_Startup_Time_Measurement_010
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_010
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_smoketest_startup_time
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: a34054bb-271a-4344-8162-be764e5d193c
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Make sure Powers supply input to VN1630 (Port number 5, Analog in +ve to pin no 1 in DB9 connector,ground in -ve to pin no 6 in DB9 connector)
    3. Make sure IO port is enabled in canoe. Go to Hardware > Vector I/O > Device > Add and select VN1630/40 I/O
    4. Turnoff the power supply
    5. Turn on the power supply and wait till sysvar::IO::VN1600_1::AIN is reaches to =>12 volts
    6. Note down the time (Start Time) when sysvar::IO::VN1600_1::AIN reaches above 12 volts
    7. Wait for message ADAS_Visualization (typically message with lowest cycle time)
    8. Note down the time when message ADAS_Visualization is available (End Time)
    9. Calculate the Startup time = End Time - Start Time
    10. Compare the obtained Startup Time with expected Startup time

.. test-case:: TEST_CASE_PF_INT_MPC4_Diagnostic_Release_ID_Verification_011
   :id: TEST_CASE_PF_INT_MPC4_Diagnostic_Release_ID_Verification_011
   :testcase_name: TEST_CASE_PF_INT_MPC4_Diagnostic_Release_ID_Verification_011
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_011
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_Diagnostic_Release_ID_Verification
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: Coresi
   :owner: Sathisha Ninge Gowda (MS/ESD2-BEG)
   :external_tool_test_case_id: af0848a6-cd80-4fc4-ab3d-53c98ede59af
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Send Request in physical addressing: 22 19 8D and Expected Positive Response is 62 19 8D + Releae ID (hex)
    3. Compare the received Release ID with the current Release ID (the one expected for the flashed software) If they match, the verification is successful

.. test-case:: TEST_CASE_PF_INT_MPC4_UID_GID_Check_013
   :id: TEST_CASE_PF_INT_MPC4_UID_GID_Check_013
   :testcase_name: TEST_CASE_PF_INT_MPC4_UID_GID_Check_013
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_013
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_UID_GID_Check
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: Coresi
   :owner: Renuka G (MS/ESF1-XC)
   :external_tool_test_case_id: 4357e209-5d6e-40f0-8152-19aac4159165
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. Run this command in acore (pidin -F "%a %100N %b %h %p %J %i %U %V") and store the output in a txt file 
    3. No applications should run as zero UID and GID (yet to implement)

.. test-case:: TEST_CASE_PF_INT_MPC4_USS_ASIC_Check_014
   :id: TEST_CASE_PF_INT_MPC4_USS_ASIC_Check_014
   :testcase_name: TEST_CASE_PF_INT_MPC4_USS_ASIC_Check_014
   :da_status: In review
   :tags: Integration
   :verifies: REQ_SW_SMOKE_TEST_014
   :da_safety_integrity: QM
   :da_safety_relevance: NO
   :da_feature_name: FEATURE_USS_ASIC_Check
   :test_level: Software qualification test level
   :test_category: Communication testing
   :da_test_platform: BSW_HoL
   :test_env: CANoe
   :automation: Automated testing
   :test_regression: CAT2
   :test_design_technique: Requirements-based testing
   :precondition:
            1.ECU is powered up to 12v.
            2.Complete Flash of the MCU and MPU.
            3.System in error free state.
   :instruction: ECU is connected to the test machine and Canoe version 18 is installed in the test bench.
   :expected_result: PASS
   :postcondition: Perform ECU Hardreset. Ensure that camera is in operational state.
   :test_input: Coresi
   :owner: Renuka G (MS/ESF1-XC)
   :external_tool_test_case_id: a1129d83-d03f-4ed8-9a24-e62074c3ad10
   :external_tool_test_unit: mpc4-smoketest(mpc4-smoketest.vtuexe)

    **Test Steps**:

    1. Flash the complete SW [MPU+MCU]. Make sure that camera is error free.
    2. run the 2Box SW along with ASW then rcore uart will have below output 
    3. USS:ASIC initialization successfully 