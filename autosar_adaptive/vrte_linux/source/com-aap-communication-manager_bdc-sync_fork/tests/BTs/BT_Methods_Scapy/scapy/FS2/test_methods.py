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

def send_request_and_wait(proxy_method, instance_socket, request_payload, response_payload):
    proxy_method.session_id = get_next_session()
    send_request(instance_socket.socket, proxy_method, request_payload)
    wait_for_response(instance_socket.socket, proxy_method, response_payload)

def send_request_ff(proxy_method, instance_socket, request_payload):
    proxy_method.session_id = get_next_session()
    send_request(instance_socket.socket, proxy_method, request_payload)

def wait_and_send_response(skeleton_method, instance_socket, request_payload, response_payload):
    skeleton_method.session_id = get_next_session()
    wait_for_request(instance_socket.socket, skeleton_method, request_payload)
    send_response(instance_socket.socket, skeleton_method, response_payload)

def wait_and_send_control_data(skeleton_method, instance_socket, request_payload, control_connection):
    skeleton_method.session_id = get_next_session()
    wait_for_request(instance_socket.socket, skeleton_method, request_payload)
    control_connection.send(bytes([1]))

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
        elif control_message[0] == RequestType.WAIT_FOR_OFFER_SERVICE.value:
            wait_for_offer_service(GlobalSockets.sd.socket, settings.proxy)
        elif control_message[0] == RequestType.WAIT_FOR_STOP_OFFER.value:
            wait_for_stop_offer_service(GlobalSockets.sd.socket, settings.proxy)
        elif control_message[0] == RequestType.OFFER_SERVICE.value:
            offer_service(GlobalSockets.sd.socket, settings.skeleton, SRC_IP)
        elif control_message[0] == RequestType.PERFORM_E2E_METHOD_CALLS.value:
            send_request_and_wait(settings.proxy_method_e2e, proxy_socket, REQUEST_E2E_PAYLOAD_OK, RESPONSE_E2E_PAYLOAD_OK)
            send_request_and_wait(settings.proxy_method_e2e, proxy_socket, REQUEST_E2E_PAYLOAD_NOK1, None)
            send_request_and_wait(settings.proxy_method_e2e, proxy_socket, REQUEST_E2E_PAYLOAD_NOK2, None)
            send_request_ff(settings.proxy_method_ff_e2e, proxy_socket, REQUEST_E2E_FF_PAYLOAD_OK)
            send_request_ff(settings.proxy_method_ff_e2e, proxy_socket, REQUEST_E2E_FF_PAYLOAD_NOK1)
            send_request_ff(settings.proxy_method_ff_e2e, proxy_socket, REQUEST_E2E_FF_PAYLOAD_NOK2)
            send_request_ff(settings.proxy_method_ff_e2e_void_input, proxy_socket, REQUEST_E2E_FF_VOID_INPUT_PAYLOAD_OK)
            send_request_ff(settings.proxy_method_ff_e2e_void_input, proxy_socket, REQUEST_E2E_FF_VOID_INPUT_PAYLOAD_NOK1)
            send_request_ff(settings.proxy_method_ff_e2e_void_input, proxy_socket, REQUEST_E2E_FF_VOID_INPUT_PAYLOAD_NOK2)
        elif control_message[0] == RequestType.PERFORM_METHOD_MULTI_ARGS_CALLS.value:
            send_request_and_wait(settings.proxy_method_multi_args, proxy_socket, REQUEST_PAYLOAD_MULTI_ARGS, RESPONSE_PAYLOAD_MULTI_ARGS)
            send_request_ff(settings.proxy_method_ff_multi_args, proxy_socket, REQUEST_PAYLOAD_MULTI_ARGS)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_RESPONDE_OK.value:
            # Reset session id because we have started proxy tests.
            METHOD_SESSION_ID = 0
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_OK, RESPONSE_E2E_PAYLOAD_OK)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_CALL_RESPONDE_WRONG_COUNTER.value:
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_WRONG_COUNTER, RESPONSE_E2E_PAYLOAD_WRONG_COUNTER)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_1.value:
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_ERROR_1, RESPONSE_E2E_PAYLOAD_ERROR_1)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_2.value:
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_ERROR_2, RESPONSE_E2E_PAYLOAD_ERROR_2)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_3.value:
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_ERROR_3, RESPONSE_E2E_PAYLOAD_ERROR_3)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_4.value:
            wait_and_send_response(settings.skeleton_method_e2e, skeleton_socket, REQUEST_E2E_PAYLOAD_ERROR_4, RESPONSE_E2E_PAYLOAD_ERROR_4)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_FF_CALL.value:
            wait_and_send_control_data(settings.skeleton_method_ff_e2e, skeleton_socket, REQUEST_E2E_FF_PAYLOAD, control_connection)
        elif control_message[0] == RequestType.EXPECT_E2E_METHOD_FF_VOIDINPUT_CALL.value:
            wait_and_send_control_data(settings.skeleton_method_ff_e2e_void_input, skeleton_socket, REQUEST_E2E_FF_VOID_INPUT_PAYLOAD_OK, control_connection)
        elif control_message[0] == RequestType.EXPECT_METHOD_MULTI_ARGS_CALL.value:
            wait_and_send_response(settings.skeleton_method_multi_args, skeleton_socket, REQUEST_PAYLOAD_MULTI_ARGS, RESPONSE_PAYLOAD_MULTI_ARGS)
        elif control_message[0] == RequestType.EXPECT_METHOD_FF_MULTI_ARGS_CALL.value:
            wait_and_send_control_data(settings.skeleton_method_ff_multi_args, skeleton_socket, REQUEST_PAYLOAD_MULTI_ARGS, control_connection)
