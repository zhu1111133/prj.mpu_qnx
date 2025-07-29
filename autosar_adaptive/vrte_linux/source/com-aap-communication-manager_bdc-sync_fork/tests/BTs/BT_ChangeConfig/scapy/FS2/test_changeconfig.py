#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

import os
import sys
import pytest

# This is needed to be able to find settings.py
sys.path.append(os.path.dirname(os.path.dirname(__file__)))
from settings import *

# Defines
order = pytest.mark.order

# Ip of the scapy machine
SRC_IP = '192.168.111.11'
SRC_CLIENT_ID = 0xb00
# Ip of the adaptive machine
DST_IP = '192.168.111.10'
DST_CLIENT_ID = 0xa00

SKELETON_UDP_PORT = 27268
SKELETON_TCP_PORT = 27266
PROXY_UDP_PORT = 27278
PROXY_TCP_PORT = 27276

def wait_for_separate_data(socket, request, msg_type, payload1, payload2, timeout = 5):
    # Create expected SOMEIP message 1
    sip1 = create_someip_message(request, msg_type, payload1)
    # Create expected SOMEIP message 2
    request.session_id += 1
    sip2 = create_someip_message(request, msg_type, payload2)
    # Get received data
    raw_message1 = get_raw_message(socket, timeout)
    raw_message2 = get_raw_message(socket, timeout)
    # Check received data
    sip = SOMEIP(raw_message1[:len(SOMEIP())])
    # Since it is UDP, the reception order may change.
    if sip.session_id == sip1.session_id:
        assert bytes(raw_message1) == bytes(sip1)
        assert bytes(raw_message2) == bytes(sip2)
    else:
        assert bytes(raw_message1) == bytes(sip2)
        assert bytes(raw_message2) == bytes(sip1)

@pytest.fixture(name="get_settings", scope="module")
def fixture_get_settings():
    settings = Settings(SRC_IP, DST_IP, SRC_CLIENT_ID, DST_CLIENT_ID, SKELETON_UDP_PORT, SKELETON_TCP_PORT, PROXY_UDP_PORT, PROXY_TCP_PORT)
    yield settings

@pytest.fixture(name="sockets", scope="module")
def fixture_setup_sockets():
    # socket used for subscribing to events
    subscribe_socket = Socket(SRC_IP, SD_PORT, TransportProtocol.UDP, True, True)
    # socket used for the control communication
    control_server_socket = Socket(SRC_IP, 5200, TransportProtocol.TCP, True)
    # socket used for event/method payload transmission
    skeleton_socket = Socket(SRC_IP, SKELETON_UDP_PORT, TransportProtocol.UDP, True)
    skeleton_socket_tcp = Socket(SRC_IP, SKELETON_TCP_PORT, TransportProtocol.TCP, True)
    proxy_socket = Socket(SRC_IP, PROXY_UDP_PORT, TransportProtocol.UDP, True)
    proxy_socket_tcp = Socket(SRC_IP, PROXY_TCP_PORT, TransportProtocol.TCP, False)
    yield subscribe_socket, control_server_socket, skeleton_socket, skeleton_socket_tcp, proxy_socket, proxy_socket_tcp

@order(1)
def test_changeconfig(sockets, get_settings):
    subscribe_socket, control_server_socket, skeleton_socket, skeleton_socket_tcp, proxy_socket, proxy_socket_tcp = sockets
    settings = get_settings

    # establish connection with the control client from the adaptive app
    control_connection, _ = control_server_socket.socket.accept()
    
    stopTest = False
    while not stopTest:
        # We are expecting messages with only one byte
        control_message = control_connection.recv(1)
        if len(control_message) != 1:
            stopTest = True
        elif control_message[0] == RequestType.OFFER_SERVICE.value:
            # Wait for adaptive app to perform find
            wait_for_find_service(GlobalSockets.sd.socket, settings.skeleton)
            # Offer the service
            offer_service(GlobalSockets.sd.socket, settings.skeleton, SRC_IP)
            # Establish tcp connection from the adaptive app
            settings.send_connection, _ = skeleton_socket_tcp.socket.accept()
        elif control_message[0] == RequestType.STOP_OFFER_SERVICE.value:
            # Stop Offer the service
            stop_offer_service(GlobalSockets.sd.socket, settings.skeleton, SRC_IP)
        elif control_message[0] == RequestType.EXPECT_EVENT_SUBSCRIBE.value:
            # Wait for the adaptive app to subscribe
            # Subscribe Ack will be send back automatically
            wait_for_subscribes(subscribe_socket.socket, settings.skeleton, settings.skeleton_event_groups)
        elif control_message[0] == RequestType.SEND_EVENT.value:
            # Send two notifications
            send_notification(settings.send_connection, settings.skeleton_notification_uint8, EXAMPLE_NOTIFICATION_PAYLOAD)
        elif control_message[0] == RequestType.EXPECT_METHOD_CALL.value:
            # We are expecting two separate calls with session_id 1 and session_id 2 but the order may change.
            settings.skeleton_request_uint8.session_id = 1
            # Wait for method call to be done with the expected payload
            wait_for_separate_data(skeleton_socket.socket, settings.skeleton_request_uint8, SOMEIP.TYPE_REQUEST,
                                     EXAMPLE_METHOD_REQUEST_PAYLOAD1, EXAMPLE_METHOD_REQUEST_PAYLOAD2)
            # Send back response with session_id 1
            settings.skeleton_request_uint8.session_id = 1
            send_response(skeleton_socket.socket, settings.skeleton_request_uint8, EXAMPLE_METHOD_RESPONSE_PAYLOAD1)
            # Send back response with session_id 2
            settings.skeleton_request_uint8.session_id = 2
            send_response(skeleton_socket.socket, settings.skeleton_request_uint8, EXAMPLE_METHOD_RESPONSE_PAYLOAD2)
        elif control_message[0] == RequestType.EXPECT_OFFER_SERVICE.value:
            # Wait for adaptive app to perform offer
            wait_for_offer_service(GlobalSockets.sd.socket, settings.proxy)
            proxy_socket_tcp.socket.connect((DST_IP, settings.proxy.tcp_port))
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.SEND_EVENT_SUBSCRIBE.value:
            # Subscribe to events offered by the other machine
            subscribe(subscribe_socket.socket, settings.proxy, settings.ips, settings.proxy_event_groups)
            # Wait to receive acknowledgement from event subscriptions
            wait_for_subscribe_ack(subscribe_socket.socket, settings.proxy, settings.proxy_event_groups)
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.EXPECT_SEND_EVENT.value:
            wait_for_notification(proxy_socket_tcp.socket, settings.proxy_notification_uint8, EXAMPLE_NOTIFICATION_PAYLOAD)
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.SEND_METHOD.value:
            settings.proxy_request_uint8.session_id = 1
            send_request(proxy_socket.socket, settings.proxy_request_uint8, EXAMPLE_METHOD_REQUEST_PAYLOAD1)
            settings.proxy_request_uint8.session_id = 2
            send_request(proxy_socket.socket, settings.proxy_request_uint8, EXAMPLE_METHOD_REQUEST_PAYLOAD2)
            settings.proxy_request_uint8.session_id = 1
            wait_for_separate_data(proxy_socket.socket, settings.proxy_request_uint8, SOMEIP.TYPE_RESPONSE,
                                     EXAMPLE_METHOD_RESPONSE_PAYLOAD1, EXAMPLE_METHOD_RESPONSE_PAYLOAD2)
            control_connection.send(bytes([1]))

    # close control connection
    control_connection.close()
