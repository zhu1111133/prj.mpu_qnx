#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022-2024 by DENSO CORPORATION and Robert Bosch GmbH/ETAS GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH/ETAS GmbH. Any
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
METHOD_SESSION_ID = 0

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
    yield control_server_socket, proxy_socket, skeleton_socket

def get_next_session():
    global METHOD_SESSION_ID
    METHOD_SESSION_ID += 1
    return METHOD_SESSION_ID

def send_request_and_wait(proxy_method, instance_socket, request_payload, response_payload, response_msg_type=SOMEIP.TYPE_RESPONSE, response_retcode=SOMEIP.RET_E_OK):
    proxy_method.session_id = get_next_session()
    send_request(instance_socket.socket, proxy_method, request_payload)
    wait_for_response(instance_socket.socket, proxy_method, response_payload, response_msg_type, response_retcode)

def wait_and_send_response(skeleton_method, instance_socket, request_payload, response_payload, response_msg_type="RESPONSE", response_retcode="E_OK"):
    skeleton_method.session_id = get_next_session()
    wait_for_request(instance_socket.socket, skeleton_method, request_payload)
    send_response(instance_socket.socket, skeleton_method, response_payload, response_msg_type, response_retcode)

@order(1)
def test_methods(sockets, get_settings):
    global METHOD_SESSION_ID
    control_server_socket, proxy_socket, skeleton_socket = sockets
    settings = get_settings
    control_connection, _ = control_server_socket.socket.accept()

    stopTest = False
    while not stopTest:
        control_message = control_connection.recv(1)
        if len(control_message) != 1:
            stopTest = True
        elif control_message[0] == RequestType.OFFER_SERVICE.value:
            offer_service(GlobalSockets.sd.socket, settings.skeleton, SRC_IP)
        elif control_message[0] == RequestType.WAIT_FOR_OFFER_SERVICE.value:
            wait_for_offer_service(GlobalSockets.sd.socket, settings.proxy)
        elif control_message[0] == RequestType.EXPECT_SINGLE_DOMAIN_METHOD_REPLY_VALUE.value:
            wait_and_send_response(settings.skeleton_method_single_domain, skeleton_socket, REQUEST_METHOD_SINGLE_DOMAIN, REPLY_METHOD_SINGLE_DOMAIN_VALUE)
        elif control_message[0] == RequestType.EXPECT_SINGLE_DOMAIN_METHOD_REPLY_BAD.value:
            wait_and_send_response(settings.skeleton_method_single_domain, skeleton_socket, REQUEST_METHOD_SINGLE_DOMAIN, REPLY_METHOD_SINGLE_DOMAIN_BAD, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.EXPECT_SINGLE_DOMAIN_METHOD_REPLY_WORSE.value:
            wait_and_send_response(settings.skeleton_method_single_domain, skeleton_socket, REQUEST_METHOD_SINGLE_DOMAIN, REPLY_METHOD_SINGLE_DOMAIN_WORSE, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.EXPECT_SINGLE_DOMAIN_METHOD_REPLY_UNMODELLED.value:
            wait_and_send_response(settings.skeleton_method_single_domain, skeleton_socket, REQUEST_METHOD_SINGLE_DOMAIN, REPLY_METHOD_SINGLE_DOMAIN_UNMODELLED, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.EXPECT_SINGLE_DOMAIN_METHOD_REPLY_INVALID.value:
            wait_and_send_response(settings.skeleton_method_single_domain, skeleton_socket, REQUEST_METHOD_SINGLE_DOMAIN, REPLY_METHOD_SINGLE_DOMAIN_INVALID, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.EXPECT_MULTI_DOMAIN_METHOD_REPLY_VALUE.value:
            wait_and_send_response(settings.skeleton_method_multi_domain, skeleton_socket, REQUEST_METHOD_MULTI_DOMAIN, REPLY_METHOD_MULTI_DOMAIN_VALUE)
        elif control_message[0] == RequestType.EXPECT_MULTI_DOMAIN_METHOD_REPLY_BAD.value:
            wait_and_send_response(settings.skeleton_method_multi_domain, skeleton_socket, REQUEST_METHOD_MULTI_DOMAIN, REPLY_METHOD_MULTI_DOMAIN_BAD, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.EXPECT_MULTI_DOMAIN_METHOD_REPLY_WORSE.value:
            wait_and_send_response(settings.skeleton_method_multi_domain, skeleton_socket, REQUEST_METHOD_MULTI_DOMAIN, REPLY_METHOD_MULTI_DOMAIN_WORSE, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.EXPECT_MULTI_DOMAIN_METHOD_REPLY_UNMODELLED.value:
            wait_and_send_response(settings.skeleton_method_multi_domain, skeleton_socket, REQUEST_METHOD_MULTI_DOMAIN, REPLY_METHOD_MULTI_DOMAIN_UNMODELLED, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.EXPECT_MULTI_DOMAIN_METHOD_REPLY_OLD_STYLE.value:
            wait_and_send_response(settings.skeleton_method_multi_domain, skeleton_socket, REQUEST_METHOD_MULTI_DOMAIN, REPLY_METHOD_MULTI_DOMAIN_BAD, "RESPONSE", 0x2D)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_REPLY_VALUE.value:
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_OK_0, REPLY_E2E_PAYLOAD_OK)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_REPLY_BAD.value:
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_OK_1, REPLY_E2E_PAYLOAD_BAD, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_REPLY_UNMODELLED.value:
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_OK_2, REPLY_E2E_PAYLOAD_UNMODELLED, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_REPLY_CRC_ERROR.value:
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_OK_3, REPLY_E2E_PAYLOAD_CRC_ERROR, "ERROR", "E_NOT_OK")
        elif control_message[0] == RequestType.CALL_SINGLE_DOMAIN_METHO_EXPECT_VALUE.value:
            send_request_and_wait(settings.proxy_method_single_domain, proxy_socket, REQUEST_METHOD_SINGLE_DOMAIN, REPLY_METHOD_SINGLE_DOMAIN_VALUE)
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.CALL_SINGLE_DOMAIN_METHO_EXPECT_BAD.value:
            send_request_and_wait(settings.proxy_method_single_domain, proxy_socket, REQUEST_METHOD_SINGLE_DOMAIN, REPLY_METHOD_SINGLE_DOMAIN_BAD, SOMEIP.TYPE_ERROR, SOMEIP.RET_E_NOT_OK)
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.CALL_SINGLE_DOMAIN_METHO_EXPECT_WORSE.value:
            send_request_and_wait(settings.proxy_method_single_domain, proxy_socket, REQUEST_METHOD_SINGLE_DOMAIN, REPLY_METHOD_SINGLE_DOMAIN_WORSE, SOMEIP.TYPE_ERROR, SOMEIP.RET_E_NOT_OK)
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.CALL_MULTI_DOMAIN_METHOD_EXPECT_VALUE.value:
            send_request_and_wait(settings.proxy_method_multi_domain, proxy_socket, REQUEST_METHOD_MULTI_DOMAIN, REPLY_METHOD_MULTI_DOMAIN_VALUE)
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.CALL_MULTI_DOMAIN_METHOD_EXPECT_BAD.value:
            send_request_and_wait(settings.proxy_method_multi_domain, proxy_socket, REQUEST_METHOD_MULTI_DOMAIN, REPLY_METHOD_MULTI_DOMAIN_BAD, SOMEIP.TYPE_ERROR, SOMEIP.RET_E_NOT_OK)
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.CALL_MULTI_DOMAIN_METHOD_EXPECT_WORSE.value:
            send_request_and_wait(settings.proxy_method_multi_domain, proxy_socket, REQUEST_METHOD_MULTI_DOMAIN, REPLY_METHOD_MULTI_DOMAIN_WORSE, SOMEIP.TYPE_ERROR, SOMEIP.RET_E_NOT_OK)
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.CALL_E2E_METHOD_EXPECT_VALUE.value:
            send_request_and_wait(settings.proxy_method_e2e, proxy_socket, REQUEST_E2E_PAYLOAD_OK_0, REPLY_E2E_PAYLOAD_OK)
            control_connection.send(bytes([1]))
        elif control_message[0] == RequestType.CALL_E2E_METHOD_EXPECT_BAD.value:
            send_request_and_wait(settings.proxy_method_e2e, proxy_socket, REQUEST_E2E_PAYLOAD_OK_1, REPLY_E2E_PAYLOAD_BAD, SOMEIP.TYPE_ERROR, SOMEIP.RET_E_NOT_OK)
            control_connection.send(bytes([1]))
