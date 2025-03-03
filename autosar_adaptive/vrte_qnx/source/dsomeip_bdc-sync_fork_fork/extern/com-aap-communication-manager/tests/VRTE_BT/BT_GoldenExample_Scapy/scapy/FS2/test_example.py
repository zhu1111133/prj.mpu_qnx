# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
# Ip of the adaptive machine
DST_IP = '192.168.111.10'

@pytest.fixture(name="get_settings", scope="module")
def fixture_get_settings():
    settings = Settings(SRC_IP, DST_IP)
    yield settings

@pytest.fixture(name="sockets", scope="module")
def fixture_setup_sockets():
    # socket used for subscribing to events
    subscribe_socket = Socket(SRC_IP, SD_PORT, TransportProtocol.UDP, True, True)
    # socket used for the control communication
    control_server_socket = Socket(SRC_IP, 5200, TransportProtocol.TCP, True)
    # socket used for event/method payload transmission
    example_instance_socket = Socket(SRC_IP, 27268, TransportProtocol.UDP, True)
    yield subscribe_socket, control_server_socket, example_instance_socket

@order(1)
def test_example(sockets, get_settings):
    subscribe_socket, control_server_socket, example_instance_socket = sockets
    settings = get_settings

    # establish connection with the control client from the adaptive app
    control_connection, _ = control_server_socket.socket.accept()
    
    stopTest = False
    while not stopTest:
        # We are expecting messages with only one byte
        control_message = control_connection.recv(1)
        if len(control_message) != 1:
            stopTest = True
        elif control_message[0] == RequestType.OFFER_EXAMPLE.value:
            # Wait for adaptive app to perform find
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_example)
            # Offer the service
            offer_service(GlobalSockets.sd.socket, settings.instance_example, SRC_IP)
        elif control_message[0] == RequestType.EXPECT_EVENT_SUBSCRIBE.value:
            # Wait for the adaptive app to subscribe
            # Subscribe Ack will be send back automatically
            wait_for_subscribes(subscribe_socket.socket, settings.instance_example, settings.example_event_groups)
        elif control_message[0] == RequestType.SEND_EVENT.value:
            # Send two notifications
            send_notification(example_instance_socket.socket, settings.notification_uint8, EXAMPLE_NOTIFICATION_PAYLOAD)
            send_notification(example_instance_socket.socket, settings.notification_uint8, EXAMPLE_NOTIFICATION_PAYLOAD)
        elif control_message[0] == RequestType.EXPECT_METHOD_CALL.value:
            # We are expecting a call with session_id 1
            settings.request_uint8.session_id = 1
            # Wait for method call to be done with the expected payload
            wait_for_request(example_instance_socket.socket, settings.request_uint8, EXAMPLE_METHOD_REQUEST_PAYLOAD)
            # Send back response
            send_response(example_instance_socket.socket, settings.request_uint8, EXAMPLE_METHOD_RESPONSE_PAYLOAD)

    # close control connection
    control_connection.close()
