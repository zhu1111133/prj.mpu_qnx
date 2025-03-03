BT_S2S
******

.. test_spec:: test_s2s_setup_skeleton_proxy
    :id: TS_BT_S2S_test_s2s_setup_skeleton_proxy
    :status: accepted
    :tests:

    Test Design
    -----------

    Test if S2S is working correctly. Test consists of creating two skeletons and two proxyes
    that are using the same service interface. App1 will create a skeleton with id 19 and a proxy with
    id 20, while Scapy will create a skeleton with id 20 and a proxy with id 19. All events have S2S configured.
    eventE2E also has E2E configured.

    Test Steps
    ----------

    1. App1 offers service 19 and creates client 20.

    2. Scapy Offers service 20 and creates client 19.

    3. App1 subscribes to service 20 from Scapy.

    4. Scapy subscribes to service 19 from App1.

.. test_spec:: test_s2s_payload
    :id: TS_BT_S2S_test_s2s_payload
    :status: accepted
    :tests: SWS_CM_80026, BP_DEP_ARA_SOMEIP, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR

    Test Design
    -----------

    Send s2s notifications to App1, and expect that the same information is returned back.
    
    SWS_CM_80026: If SomeipEventDeployment.serializer is set to signalBased then the S2S SOMEIP message format
    is used. We are creating this message in send_s2s_notification which the gateway from the adaptive side should
    accept. When an app from adaptive side sends a S2S notification, the gateway should send it in the same SOMEIP
    message format - which is checked in wait_for_s2s_notification.


    Test Steps
    ----------

    1. Send notification uint8 and check the value from App1

        **Expected Result:**
        positive

    2. Send notification uint32 and check the value from App1

        **Expected Result:**
        positive

    3. Send notification int16 and check the value from App1

        **Expected Result:**
        positive

    4. Send notification int32 and check the value from App1

        **Expected Result:**
        positive

    5. Send notification Stuct and check the value from App1

        **Expected Result:**
        positive

    6. Send notification Array and check the value from App1

        **Expected Result:**
        positive

.. test_spec:: test_s2s_e2e
    :id: TS_BT_S2S_test_s2s_e2e
    :status: accepted
    :tests: PRS_E2E_UC_00055, PRS_E2E_UC_00320, PRS_E2E_UC_00173, SB_LIB_COM_MNGR, SC_COM_S2S

    Test Design
    -----------

    Send s2s e2e notifications to App1, and expect that the same information is returned back
    for the cases were the notification check is kOk.
    
    PRS_E2E_UC_00055: multi-Byte data must be in the same order as the underlaying communication network.
    Because we are using SOMEIP, the network byte order is Big Endian. Because of this, all payload protected
    ISignals have PACKING-BYTE-ORDER configured as MOST-SIGNIFICANT-BYTE-LAST. For example PAYLOAD_E2E_1_OK has
    payload protected by profile07 as 0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff - which means that the actual
    value is 0xfffffffffffffffc.

    PRS_E2E_UC_00320: the data to be protected must be multiple of 8 bits and aligned. The E2E ISignals and the 
    Payload ISignals are configured as multiple of 8 bits and are bite aligned (START-POSITION is divisible by 8).
    Because we are sending payloads according to the specification, we are expecting to get a check status on App1
    with kOk(if the payload is ok), or to get kError/kRepeted or kWrongSenquence if there is something wrong with the E2E header.
    Note: If the configuration is not according to specification, then ProfileDisabled will be used.

    PRS_E2E_UC_00173: unused areas of a messages should be filled with the value configured in ISignalIpdu.unusedBitPattern.
    We have the ISignalIpdu.unusedBitPattern configured as 0x55, which means that the unused areas should be filled with that
    value by the sender. For example, the last bytes from PAYLOAD_E2E_1_OK are 0x55, and we expect that App1 will fill out those
    values. This is checked in wait_for_s2s_notification.

    Test Steps
    ----------

    1. Check the initial state of the StateMachine to be kNoData

        **Expected Result:**
        positive

    2. Check that after the first kOk Notification the StateMachine transitions to kInit

        **Expected Result:**
        positive

    3. Check that after aonther 3 kOk Notifications the StateMachine transitions to kValid

        **Expected Result:**
        positive

    4. Check that the StateMachine transitions to kInvalid after 4 kError Notifications

        **Expected Result:**
        positive

    5. Check that the StateMachine transitions to kValid after 3 kOk notifications

        **Expected Result:**
        positive

    6. Check that the state of a non E2E event is kStateMDisabled

        **Expected Result:**
        positive


Test Results
-------------

.. test-file:: BT_S2S Results
     :file: _test_reports/_bt_reports/BT_S2S_FS2_scapy_report.xml
     :id: BT_S2S_RESULTS
     :auto_suites:
     :auto_cases:
