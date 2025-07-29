..
    copyright (c) 2022 Robert Bosch GmbH. All rights reserved.

BT_SecOC
==================

.. test_spec:: test_secoc_setup_skeleton_proxy
    :id: TS_BT_SecOC_test_setup_skeleton_proxy
    :status: accepted
    :tests:

    Test Design
    -----------

    Test if SecOC is working correctly. Test consists of creating two skeletons and two proxyes
    that are using the same service interface. App1 will create a skeleton with id 19 and a proxy with
    id 20, while Scapy will create a skeleton with id 20 and a proxy with id 19. All events from skeletons and
    proxies have SecOC configured. Scapy will send secoc protected events to App1 and expects that the
    same information is returned back. The events from the someip deployment, used by proxy and skeletons,
    are configured to use TCP and UDP unicast.

    Test Steps
    ----------

    1. App1 offers service 19 and creates client 20.

    2. Scapy Offers service 20 and creates client 19.

    3. App1 subscribes to service 20 from Scapy.

    4. Scapy subscribes to service 19 from App1.

    5. Scapy sends secoc protected events over TCP and UDP to App1.

    6. Once App1 receives the events, it will send the same information back to Scapy.

    7. Scapy checks if the same information is received back.


.. test_spec:: test_secoc_ok_payload
    :id: TS_BT_SecOC_test_ok_payload
    :status: accepted
    :tests: SWS_CM_90109, SWS_CM_90116, SC_COM_SIPGW_GATEWAY, SB_EXE_SOMEIP_GATEWAY

    Test Design
    -----------

    Send secoc protected events over TCP and UDP, and expect that the same information is returned back


    Test Steps
    ----------

    1. Send event over TCP to App1 with ok SecOC

        **Expected Result:**
        positive

    2. Send event over UDP unicast to App1 with ok SecOC

        **Expected Result:**
        positive




.. test_spec:: test_secoc_nok_payload
    :id: TS_BT_SecOC_test_nok_payload
    :status: accepted
    :tests: SWS_CM_90109, SWS_CM_90116, SC_COM_SIPGW_GATEWAY, SB_EXE_SOMEIP_GATEWAY

    Test Design
    -----------

    Send events over TCP and UDP which have wrong SecOC, and expect that timeout will occur


    Test Steps
    ----------

    1. Send event over TCP to App1 with wrong SecOC

        **Expected Result:**
        socket timeout

    2. Send event over UDP unicast to App1 with wrong SecOC

        **Expected Result:**
        socket timeout

    3. Send event over TCP to App1 with ok SecOC

        **Expected Result:**
        positive
    
    4. Send event over UDP unicast to App1 with ok SecOC

        **Expected Result:**
        positive


Test Results
-------------

.. test-file:: BT_SecOC Results
     :file: _test_reports/_bt_reports/BT_SecOC_FS2_scapy_report.xml
     :id: BT_SecOC_RESULTS
     :auto_suites:
     :auto_cases:
     :links: [[tr_link('case_name', 'title')]]
