#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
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

sys.path.append(os.path.dirname(os.path.dirname(__file__)))
from settings import *

SRC_IP = '192.168.111.11'
DST_IP = '192.168.111.10'
FIELD_SESSION_ID = 0

# Defines
order = pytest.mark.order

@pytest.fixture(name="get_settings", scope="module")
def fixture_get_settings():
    settings = Settings(SRC_IP, DST_IP, 0xa00)
    yield settings

@pytest.fixture(name="sockets", scope="module")
def fixture_setup_sockets():
    control_server_socket = Socket(SRC_IP, 5200, TransportProtocol.TCP, True)
    proxy_socket = Socket(SRC_IP, 5000, TransportProtocol.UDP, True)
    skeleton_socket = Socket(SRC_IP, 5001, TransportProtocol.UDP, True)
    subscribe_socket = Socket(SRC_IP, SD_PORT, TransportProtocol.UDP, True, True)
    yield control_server_socket, proxy_socket, skeleton_socket, subscribe_socket

def get_next_session():
    global FIELD_SESSION_ID
    FIELD_SESSION_ID += 1
    return FIELD_SESSION_ID

def send_request_and_wait(proxy_field, instance_socket, request_payload, response_payload):
    proxy_field.session_id = get_next_session()
    send_request(instance_socket.socket, proxy_field, request_payload)
    wait_for_response(instance_socket.socket, proxy_field, response_payload)

def set_and_wait_for_notify_and_response(proxy_field, instance_socket, notification_settings, request_payload, notify_payload, response_payload):
    proxy_field.session_id = get_next_session()
    send_request(instance_socket.socket, proxy_field, request_payload)
    wait_for_notification(instance_socket.socket, notification_settings, notify_payload)
    wait_for_response(instance_socket.socket, proxy_field, response_payload)

def wait_and_send_response(skeleton_field, instance_socket, request_payload, response_payload):
    skeleton_field.session_id = get_next_session()
    wait_for_request(instance_socket.socket, skeleton_field, request_payload)
    send_response(instance_socket.socket, skeleton_field, response_payload)

def wait_set_and_send_notify_and_response(skeleton_field, instance_socket, subscribe_socket, notification_settings, request_payload, response_payload):
    skeleton_field.session_id = get_next_session()
    wait_for_request(instance_socket.socket, skeleton_field, request_payload)
    send_notification(subscribe_socket.socket, notification_settings, response_payload)
    send_response(instance_socket.socket, skeleton_field, response_payload)

def wait_and_send_control_data(skeleton_field, instance_socket, request_payload, control_connection):
    skeleton_field.session_id = get_next_session()
    wait_for_request(instance_socket.socket, skeleton_field, request_payload)
    control_connection.send(bytes([1]))

@order(1)
def test_get_set_notify_field(sockets, get_settings):
    global FIELD_SESSION_ID
    control_server_socket, proxy_socket, skeleton_socket, subscribe_socket = sockets
    settings = get_settings
    control_connection, _ = control_server_socket.socket.accept()

    stopTest = False
    while not stopTest:
        control_message = control_connection.recv(1)
        if len(control_message) != 1:
            stopTest = True
        elif control_message[0] == RequestType.WAIT_FOR_OFFER_SERVICE.value:
            wait_for_offer_service(GlobalSockets.sd.socket, settings.proxy)
        elif control_message[0] == RequestType.WAIT_FOR_STOP_OFFER.value:
            wait_for_stop_offer_service(GlobalSockets.sd.socket, settings.proxy)
        elif control_message[0] == RequestType.OFFER_SERVICE.value:
            offer_service(GlobalSockets.sd.socket, settings.skeleton, SRC_IP)
        elif control_message[0] == RequestType.PERFORM_GET_CALL.value:
            send_request_and_wait(settings.proxy_method_get, proxy_socket, REQUEST_GET_PAYLOAD_OK, RESPONSE_GET_PAYLOAD_OK)
        elif control_message[0] == RequestType.PERFORM_SET_CALL.value:
            set_and_wait_for_notify_and_response(settings.proxy_method_set, proxy_socket, settings.notification_notify, REQUEST_SET_PAYLOAD_OK, NOTIFICATION_PAYLOAD, RESPONSE_SET_PAYLOAD_OK)
        elif control_message[0] == RequestType.SUBSCRIBE_FIELD_NOTIFY.value:
            subscribe(subscribe_socket.socket, settings.instance_notify, settings.ips, settings.event_groups)
            wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_notify, settings.event_groups)
            wait_for_notification(proxy_socket.socket, settings.notification_notify, NOTIFICATION_INITIAL_VALUE)
        elif control_message[0] == RequestType.EXPECT_SUBSCRIPTION_FIELD_NOTIFY.value:
            # Reset session id because we have started proxy tests.
            FIELD_SESSION_ID = 0
            wait_for_subscribes(subscribe_socket.socket, settings.instance_notify_proxy, settings.event_groups)
        elif control_message[0] == RequestType.EXPECT_GET_CALL.value:            
            wait_and_send_response(settings.skeleton_method_get, skeleton_socket, REQUEST_GET_PAYLOAD_OK, RESPONSE_GET_PAYLOAD_OK)
        elif control_message[0] == RequestType.EXPECT_SET_CALL.value:
            wait_set_and_send_notify_and_response(settings.skeleton_method_set, skeleton_socket, subscribe_socket, settings.notification_notify, REQUEST_SET_PAYLOAD_OK, RESPONSE_SET_PAYLOAD_OK)
