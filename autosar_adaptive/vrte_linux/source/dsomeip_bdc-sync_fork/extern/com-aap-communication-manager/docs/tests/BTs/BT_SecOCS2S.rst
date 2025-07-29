..
    copyright (c) 2022 Robert Bosch GmbH. All rights reserved.

BT_SecOCS2S
==================

.. test_spec:: test_secoc_s2s_setup_skeleton_proxy
    :id: TS_BT_SecOCS2S_test_setup_skeleton_proxy
    :status: accepted
    :tests:

    Test Design
    -----------

    Test if SecOC S2S is working correctly. Test consists of creating two skeletons and two proxyes
    that are using the same service interface. App1 will create a skeleton with id 20 and a proxy with
    id 19, while Scapy will create a skeleton with id 19 and a proxy with id 20. All events from skeletons and
    proxies have SecOC configured for S2S. Scapy will send S2S events to App1 and expects that the
    same information is returned back.

    Test Steps
    ----------

    1. App1 offers service 20 and creates client 19.

    2. Scapy Offers service 19 and creates client 20.

    3. App1 subscribes to service 19 from Scapy.

    4. Scapy subscribes to service 20 from App1.

    5. Scapy sends primitiveEvent and structEvent to App1.

    6. Once App1 receives the primitiveEvent and structEvent, it will send the same information back to Scapy.

    7. Scapy checks if the same information is received back.


.. test_spec:: test_secoc_s2s_ok_payload
    :id: TS_BT_SecOCS2S_test_ok_payload
    :status: accepted
    :tests: SWS_CM_11346, SC_COM_SIPGW_GATEWAY, SB_EXE_SOMEIP_GATEWAY

    Test Design
    -----------

    Send s2s notificatons with primitive and struct types, and expect that the same information is returned back


    Test Steps
    ----------

    1. Send event with primitive type to App1 with ok SecOC

        **Expected Result:**
        positive

    2. Send event with struct type to App1 with ok SecOC

        **Expected Result:**
        positive




.. test_spec:: test_secoc_s2s_nok_payload
    :id: TS_BT_SecOCS2S_test_nok_payload
    :status: accepted
    :tests: SWS_CM_11346, SC_COM_SIPGW_GATEWAY, SB_EXE_SOMEIP_GATEWAY

    Test Design
    -----------

    Send s2s notificatons with primitive and struct types which have wrong SecOC, and expect that timeout will occur


    Test Steps
    ----------

    1. Send event with primitive type to App1 with wrong SecOC

        **Expected Result:**
        socket timeout

    2. Send event with struct type to App1 with wrong SecOC

        **Expected Result:**
        socket timeout

    3. Send event with primitive type to App1 with ok SecOC

        **Expected Result:**
        positive
    
    4. Send event with struct type to App1 with ok SecOC

        **Expected Result:**
        positive

Test Results
-------------

.. test-file:: BT_SecOC_S2S Results
     :file: _test_reports/_bt_reports/BT_SecOC_S2S_FS2_scapy_report.xml
     :id: BT_SecOC_S2S_RESULTS
     :auto_suites:
     :auto_cases:
     :links: [[tr_link('case_name', 'title')]]
