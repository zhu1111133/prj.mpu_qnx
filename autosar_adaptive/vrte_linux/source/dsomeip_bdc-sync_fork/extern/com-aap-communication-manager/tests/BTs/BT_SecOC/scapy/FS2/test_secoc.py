from time import sleep
from test_classes import *
from test_utils import *

import pytest
import time

# Defines
order = pytest.mark.order

class settings:
    dst_ip = '192.168.111.10'
    src_ip = '192.168.111.11'

    ips = Ips(src_ip=src_ip, dst_ip=dst_ip)
    multicast_ips = Ips(src_ip=src_ip, dst_ip=MULTICAST_IP)

    instance_19 = Instance(23,19,5301,5201)
    instance_20 = Instance(23,20,5101,5001)

    event1 = Event(1, TransportProtocol.TCP)
    event2 = Event(2, TransportProtocol.UDP)
    event3 = Event(3, TransportProtocol.UDP)

    event_group_1 = EventGroup(1, [event1])
    event_group_2 = EventGroup(2, [event2])
    event_group_3 = EventGroup(3, [event3], 30401)

    event_groups = [event_group_1, event_group_2, event_group_3]

    notification1 = NotificationSettings(instance=instance_20, event=event1, ips=None)
    notification2 = NotificationSettings(instance=instance_20, event=event2, ips=ips)
    notification3 = NotificationSettings(instance=instance_20, event=event3, ips=multicast_ips, multicast_port=30401)

    ok_payload1 = get_secured_payload(dataId=[0x00, 0x0a], freshness=[0x18, 0x2d, 0xd0, 0x66, 0xb4, 0xfb, 0x04, 0xbd], payload=[0x0b])
    ok_payload2 = get_secured_payload(dataId=[0x00, 0x0c], freshness=[0x18, 0x2d, 0xd0, 0x66, 0xb4, 0xfb, 0x04, 0xbd], payload=[0x16])
    # ok_payload3 = get_secured_payload(dataId=[0x00, 0x0b], freshness=[0x18, 0x2d, 0xd0, 0x66, 0xb4, 0xfb, 0x04, 0xbd], payload=[0x21])
    

    # Change payload but keep the same secoc
    nok_payload1 = bytes([0x1b]) + ok_payload1[1:]
    nok_payload2 = bytes([0x26]) + ok_payload2[1:]
    # nok_payload3 = bytes([0x31]) + ok_payload3[1:]


@pytest.fixture(name="sockets", scope="module")
def fixture_setup_sockets():
    subscribe_socket = Socket(settings.src_ip, SD_PORT, TransportProtocol.UDP, True, True)
    recv_notif_tcp = Socket(settings.src_ip, 5201, TransportProtocol.TCP, False)
    send_notif_tcp = Socket(settings.src_ip, 5001, TransportProtocol.TCP, True)
    recv_notif_udp = Socket(settings.src_ip, 5301, TransportProtocol.UDP, True)
    send_notif_udp = Socket(settings.src_ip, 5101, TransportProtocol.UDP, True)
    control_server_socket = Socket(settings.src_ip, 5200, TransportProtocol.TCP, True)
    _, _ = control_server_socket.socket.accept()
    yield subscribe_socket, recv_notif_tcp, send_notif_tcp, recv_notif_udp, send_notif_udp

@order(1)
def test_secoc_setup_skeleton_proxy(sockets):
    subscribe_socket, recv_notif_tcp, send_notif_tcp, _, _ = sockets
    print('Wait for skeleton with id 19 to be offered from the other machine')
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_19)

    print('Connect to the other machine tcp server')
    recv_notif_tcp.socket.connect((settings.dst_ip, 5201))

    print('Offer service with id 20')
    offer_service(GlobalSockets.sd.socket, settings.instance_20, settings.src_ip)

    print('Accept tcp connection from the other machine')
    settings.send_connection, _ = send_notif_tcp.socket.accept()

    print('Wait for event subscribe from instance 20')
    wait_for_subscribes(subscribe_socket.socket, settings.instance_20, settings.event_groups)

    print('Subscribe to events offered by the other machine')
    subscribe(subscribe_socket.socket, settings.instance_19, settings.ips, settings.event_groups)

    print('Wait to receive acknowledgement from event subscriptions')
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_19, settings.event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

@order(2)
def test_secoc_ok_payload(sockets):
    _, recv_notif_tcp, _, recv_notif_udp, send_notif_udp = sockets

    print('Send tcp event with ok payload')
    send_notification(settings.send_connection, settings.notification1, settings.ok_payload1)
    wait_for_notification(recv_notif_tcp.socket, settings.notification1, settings.ok_payload1)

    print('Send udp event with ok payload')
    send_notification(send_notif_udp.socket, settings.notification2, settings.ok_payload2)
    wait_for_notification(recv_notif_udp.socket, settings.notification2, settings.ok_payload2)

    # !!! Re-enable udp multicast once we have implemented secocForMulticast

    # print('Send udp multicast event with ok payload')
    # send_notification(None, settings.notification3, settings.ok_payload3)
    # wait_for_notification(clientSocketMulticast, settings.notification3, settings.ok_payload3)

@order(3)
def test_secoc_nok_payload(sockets):
    _, recv_notif_tcp, _, recv_notif_udp, send_notif_udp  = sockets

    print('Send tcp event with nok payload')
    send_notification(settings.send_connection, settings.notification1, settings.nok_payload1)
    with pytest.raises(socket.timeout):
        wait_for_notification(recv_notif_tcp.socket, settings.notification1, None, 1)

    print('Send udp event with nok payload')
    send_notification(send_notif_udp.socket, settings.notification2, settings.nok_payload2)
    with pytest.raises(socket.timeout):
        wait_for_notification(recv_notif_udp.socket, settings.notification2, None, 1)

    # print('Send udp multicast event with nok payload')
    # send_notification(None, settings.notification3, settings.nok_payload3)
    # with pytest.raises(socket.timeout):
    #     wait_for_notification(clientSocketMulticast, settings.notification3, None, 2)

    print('Send events with ok payload again')
    print('Send tcp event with ok payload')
    send_notification(settings.send_connection, settings.notification1, settings.ok_payload1)
    wait_for_notification(recv_notif_tcp.socket, settings.notification1, settings.ok_payload1)

    print('Send udp event with ok payload')
    send_notification(send_notif_udp.socket, settings.notification2, settings.ok_payload2)
    wait_for_notification(recv_notif_udp.socket, settings.notification2, settings.ok_payload2)

    # print('Send udp multicast event with ok payload')
    # send_notification(None, settings.notification3, settings.ok_payload3)
    # wait_for_notification(clientSocketMulticast, settings.notification3, settings.ok_payload3)
