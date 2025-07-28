# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2023 by ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================
from test_utils import *

import pytest
import time

# Defines
order = pytest.mark.order

class settings:
    dst_ip = '192.168.111.10'
    src_ip = '192.168.111.11'

    ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

    instance_19 = Instance(13,19,5001,0)
    instance_20 = Instance(13,20,5101,0)

    event1 = Event(1, TransportProtocol.UDP)
    event2 = Event(2, TransportProtocol.UDP)

    event_group_1 = EventGroup(1, [event1])
    event_group_2 = EventGroup(2, [event2])

    event_groups = [event_group_1, event_group_2]

    notification1 = NotificationSettings(instance=instance_19, event=event1, ips=ips)
    notification2 = NotificationSettings(instance=instance_19, event=event2, ips=ips)

    ok_payload1 = get_secured_payload(dataId=[0x00, 0x01], freshness=[0x18, 0x2d, 0xd0, 0x66, 0xb4, 0xfb, 0x04, 0xbd], payload=[0x0b], extended_someip_header=[])
    ok_payload2 = get_secured_payload(dataId=[0x00, 0x02], freshness=[0x18, 0x2d, 0xd0, 0x66, 0xb4, 0xfb, 0x04, 0xbd], payload=[0x0c, 0x0d], extended_someip_header=[])
    
    # Change the S2S payload but keep the same SecOC
    nok_payload1 = bytes([0x99]) + ok_payload1[1:]
    nok_payload2 = bytes([0x90, 0x91]) + ok_payload2[2:]

@pytest.fixture(name="sockets", scope="module")
def fixture_setup_sockets():
    subscribe_socket = Socket(settings.src_ip, SD_PORT, TransportProtocol.UDP, True, True)
    send_notif_socket = Socket(settings.src_ip, 5001, TransportProtocol.UDP, True)
    recv_notif_socket = Socket(settings.src_ip, 5101, TransportProtocol.UDP, True)
    control_server_socket = Socket(settings.src_ip, 5200, TransportProtocol.TCP, True)
    _, _ = control_server_socket.socket.accept()
    yield subscribe_socket, send_notif_socket, recv_notif_socket

@order(1)
def test_secoc_s2s_setup_skeleton_proxy(sockets):
    """
    .. test_spec:: test_secoc_s2s_setup_skeleton_proxy
        :id: TS_BT_SecOCS2S_test_setup_skeleton_proxy
        :status: accepted
        :tests: SB_LIB_COM_MNGR
        :tags: test_interface

        **Test Design**
            Test if SecOC S2S is working correctly. Test consists of creating two skeletons and two proxyes
            that are using the same service interface. App1 will create a skeleton with id 20 and a proxy with
            id 19, while Scapy will create a skeleton with id 19 and a proxy with id 20. All events from skeletons and
            proxies have SecOC configured for S2S. Scapy will send S2S events to App1 and expects that the
            same information is returned back.

        **Test Steps**
            1. App1 offers service 20 and creates client 19.
            2. Scapy Offers service 19 and creates client 20.
            3. App1 subscribes to service 19 from Scapy.
            4. Scapy subscribes to service 20 from App1.
            5. Scapy sends primitiveEvent and structEvent to App1.
            6. Once App1 receives the primitiveEvent and structEvent, it will send the same information back to Scapy.
            7. Scapy checks if the same information is received back.
    """
    subscribe_socket, _, _= sockets
    print('Wait for skeleton with id 20 to be offered from the other machine')
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_20)

    print('Offer service with id 19')
    offer_service(GlobalSockets.sd.socket, settings.instance_19, settings.src_ip)

    print('Wait for event subscribe from instance 19')
    wait_for_subscribes(subscribe_socket.socket, settings.instance_19, settings.event_groups)

    print('Subscribe to events offered by the other machine')
    subscribe(subscribe_socket.socket, settings.instance_20, settings.ips, settings.event_groups)

    print('Wait to receive acknowledgement from event subscriptions')
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_20, settings.event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

@order(2)
def test_secoc_s2s_ok_payload(sockets):
    """
    .. test_spec:: test_secoc_s2s_ok_payload
        :id: TS_BT_SecOCS2S_test_ok_payload
        :status: accepted
        :tests: SWS_CM_EXT_11346_1, SC_COM_SIPGW_GATEWAY, SB_EXE_SOMEIP_GATEWAY
        :tags: test_req_based

        **Test Design**
            Send s2s notificatons with primitive and struct types, and expect that the same information is returned back

        **Test Steps**
            1. Send event with primitive type to App1 with ok SecOC
                **Expected Result:**
                positive

            2. Send event with struct type to App1 with ok SecOC
                **Expected Result:**
                positive
    """
    _, send_notif_socket, recv_notif_socket = sockets
    print('Send S2S event with ok payload')
    send_s2s_notification(send_notif_socket.socket, settings.notification1, settings.ok_payload1)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notification1, settings.ok_payload1, 1)
    send_s2s_notification(send_notif_socket.socket, settings.notification2, settings.ok_payload2)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notification2, settings.ok_payload2, 1)

@order(3)
def test_secoc_s2s_nok_payload(sockets):
    """
    .. test_spec:: test_secoc_s2s_nok_payload
        :id: TS_BT_SecOCS2S_test_nok_payload
        :status: accepted
        :tests: SWS_CM_EXT_11346_1, SC_COM_SIPGW_GATEWAY, SB_EXE_SOMEIP_GATEWAY
        :tags: test_req_based

        **Test Design**
            Send s2s notificatons with primitive and struct types which have wrong SecOC, and expect that timeout will occur


        **Test Steps**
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
    """
    _, send_notif_socket, recv_notif_socket = sockets
    print('Send S2S event with nok payload')
    send_s2s_notification(send_notif_socket.socket, settings.notification1, settings.nok_payload1)
    with pytest.raises(socket.timeout):
        wait_for_s2s_notification(recv_notif_socket.socket, settings.notification1, None, 1)

    send_s2s_notification(send_notif_socket.socket, settings.notification2, settings.nok_payload2)
    with pytest.raises(socket.timeout):
        wait_for_s2s_notification(recv_notif_socket.socket, settings.notification2, None, 1)

    print('Send S2S event with ok payload again')
    send_s2s_notification(send_notif_socket.socket, settings.notification1, settings.ok_payload1)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notification1, settings.ok_payload1, 1)
    send_s2s_notification(send_notif_socket.socket, settings.notification2, settings.ok_payload2)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notification2, settings.ok_payload2, 1)
