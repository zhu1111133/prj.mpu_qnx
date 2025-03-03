# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

from test_utils import *

import pytest

# Defines
order = pytest.mark.order

class RequestType(Enum):
    EVENT_OK  = 1
    EVENT_NOK = 2

class settings:
    dst_ip = '192.168.111.10'
    src_ip = '192.168.111.11'

    ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

    instance_19 = Instance(23,19,5001,0)

    event1 = Event(1, TransportProtocol.UDP)

    event_group1 = EventGroup(1, [event1])

    event_groups = [event_group1]

    notification1 = NotificationSettings(instance=instance_19, event=event1, ips=ips)

    
@pytest.fixture(name="sockets", scope="module")
def fixture_setup_sockets():
    subscribe_socket = Socket(settings.src_ip, SD_PORT, TransportProtocol.UDP, True, True)
    control_server_socket = Socket(settings.src_ip, 5200, TransportProtocol.TCP, True)
    notification_socket = Socket(settings.src_ip, 5001, TransportProtocol.UDP, True)
    yield subscribe_socket, control_server_socket, notification_socket


@order(1)
def test_setup_skeleton(sockets):
    subscribe_socket, control_server_socket, _ = sockets

    settings.control_connection, _ = control_server_socket.socket.accept()

    print('Wait for the other machine to perform find service with id 19')
    wait_for_find_service(GlobalSockets.sd.socket, settings.instance_19)

    print('Reply to the previous find service command with a offer service with id 19')
    offer_service(GlobalSockets.sd.socket, settings.instance_19, settings.src_ip)

    print('Wait for event subscribe from instance 19')
    wait_for_subscribes(subscribe_socket.socket, settings.instance_19, settings.event_groups)

@order(2)
def test_payload(sockets):
    _, _, notification_socket = sockets
    stop_test = False
    while not stop_test:
        control_message = settings.control_connection.recv(2)
        if len(control_message) != 2:
            stop_test = True
        elif control_message[0] == RequestType.EVENT_OK.value:
            print('Sending event OK: ' + str(control_message[1]))
            for i in range(control_message[1]):
                ok_payload = get_secured_payload(dataId=[0x00, 0x0a], freshness=[0x18, 0x2d, 0xd0, 0x66, 0xb4, 0xfb, 0x04, 0xbd], payload=[0x0b])
                send_notification(notification_socket.socket, settings.notification1, ok_payload)
        elif control_message[0] == RequestType.EVENT_NOK.value:
            print('Sending event NOK: ' + str(control_message[1]))
            for i in range(control_message[1]):
                ok_payload = get_secured_payload(dataId=[0x00, 0x0a], freshness=[0x18, 0x2d, 0xd0, 0x66, 0xb4, 0xfb, 0x04, 0xbd], payload=[0x0b])
                nok_payload = bytes([0x1b]) + ok_payload[1:]
                send_notification(notification_socket.socket, settings.notification1, nok_payload)
        else:
            print('Received unknown control message: ' + str(control_message[0]))
    settings.control_connection.close()
