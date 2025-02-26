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
"""
TestClient
"""

import os
import sys
import socket
import struct
import pytest

sys.path.append(os.path.dirname(os.path.dirname(__file__)))
from settings import *

# Defines
order = pytest.mark.order

SRC_IP = '192.168.111.11'
DST_IP = '192.168.111.10'

@pytest.fixture(name="get_settings", scope="module")
def fixture_get_settings():
    settings = Settings(SRC_IP, DST_IP)
    yield settings

@pytest.fixture(name="sockets", scope="module")
def fixture_setup_sockets():
    subscribe_socket = Socket(SRC_IP, SD_PORT, TransportProtocol.UDP, True, True)
    control_server_socket = Socket(SRC_IP, 5200, TransportProtocol.TCP, True)
    primitive_socket = Socket(SRC_IP, 2104, TransportProtocol.UDP, True)
    string_socket = Socket(SRC_IP, 2105, TransportProtocol.UDP, True)
    vector_socket = Socket(SRC_IP, 2107, TransportProtocol.UDP, True)
    struct_socket = Socket(SRC_IP, 2109, TransportProtocol.UDP, True)
    enum_socket = Socket(SRC_IP, 2110, TransportProtocol.UDP, True)
    variant_socket = Socket(SRC_IP, 2111, TransportProtocol.UDP, True)
    array_socket = Socket(SRC_IP, 2106, TransportProtocol.UDP, True)
    yield subscribe_socket, control_server_socket, primitive_socket, string_socket, vector_socket, struct_socket, enum_socket, variant_socket, array_socket

@order(1)
def test_serializer(sockets, get_settings):
    subscribe_socket, control_server_socket, primitive_socket, string_socket, vector_socket, struct_socket, enum_socket, variant_socket, array_socket = sockets
    settings = get_settings
    control_connection, _ = control_server_socket.socket.accept()
    stop_test = False
    while not stop_test:
        control_message = control_connection.recv(1)
        if len(control_message) != 1:
            stop_test = True
        elif control_message[0] == RequestType.OFFER_PRIMITIVE.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_primitive)
            offer_service(GlobalSockets.sd.socket, settings.instance_primitive, SRC_IP)
        elif control_message[0] == RequestType.OFFER_STRING.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_string)
            offer_service(GlobalSockets.sd.socket, settings.instance_string, SRC_IP)
        elif control_message[0] == RequestType.OFFER_VECTOR.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_vector)
            offer_service(GlobalSockets.sd.socket, settings.instance_vector, SRC_IP)
        elif control_message[0] == RequestType.OFFER_STRUCT.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_struct)
            offer_service(GlobalSockets.sd.socket, settings.instance_struct, SRC_IP)
        elif control_message[0] == RequestType.OFFER_EMUN.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_enum)
            offer_service(GlobalSockets.sd.socket, settings.instance_enum, SRC_IP)
        elif control_message[0] == RequestType.OFFER_VARIANT.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_variant)
            offer_service(GlobalSockets.sd.socket, settings.instance_variant, SRC_IP)
        elif control_message[0] == RequestType.OFFER_ARRAY.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_array)
            offer_service(GlobalSockets.sd.socket, settings.instance_array, SRC_IP)
        elif control_message[0] == RequestType.PRIMITIVE_EVENT_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_primitive, settings.primitive_event_groups)
        elif control_message[0] == RequestType.STRING_EVENT_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_string, settings.string_event_groups)
        elif control_message[0] == RequestType.VECTOR_EVENT_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_vector, settings.vector_event_groups)
        elif control_message[0] == RequestType.STRUCT_EVENT_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_struct, settings.struct_event_groups)
        elif control_message[0] == RequestType.ENUM_EVENT_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_enum, settings.enum_event_groups)
        elif control_message[0] == RequestType.VARIANT_EVENT_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_variant, settings.variant_event_groups)
        elif control_message[0] == RequestType.ARRAY_EVENT_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_array, settings.array_event_groups)
        elif control_message[0] == RequestType.SEND_PRIMITIVE_EVENTS.value:
            send_notification(primitive_socket.socket, settings.notification_bool, PRIMITIVE_BOOL_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_int8, PRIMITIVE_INT8_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_int16, PRIMITIVE_INT16_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_int32, PRIMITIVE_INT32_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_int64, PRIMITIVE_INT64_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_uint8, PRIMITIVE_UINT8_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_uint16, PRIMITIVE_UINT16_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_uint32, PRIMITIVE_UINT32_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_uint64, PRIMITIVE_UINT64_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_float, PRIMITIVE_FLOAT_PAYLOAD)
            send_notification(primitive_socket.socket, settings.notification_double, PRIMITIVE_DOUBLE_PAYLOAD)
        elif control_message[0] == RequestType.SEND_STRING_EVENT.value:
            send_notification(string_socket.socket, settings.notification_string, STRING_PAYLOAD)
        elif control_message[0] == RequestType.SEND_VECTOR_EVENT.value:
            send_notification(vector_socket.socket, settings.notification_vector, VECTOR_PAYLOAD)
        elif control_message[0] == RequestType.SEND_STRUCT_EVENT.value:
            send_notification(struct_socket.socket, settings.notification_struct, STRUCT_PAYLOAD)
        elif control_message[0] == RequestType.SEND_ENUM_EVENT.value:
            send_notification(enum_socket.socket, settings.notification_enum, ENUM_PAYLOAD)
        elif control_message[0] == RequestType.SEND_VARIANT_UINT_EVENT.value:
            send_notification(variant_socket.socket, settings.notification_variant, VARIANT_UINT16_PAYLOAD)
        elif control_message[0] == RequestType.SEND_VARIANT_STRING_EVENT.value:
            send_notification(variant_socket.socket, settings.notification_variant, VARIANT_STRING_PAYLOAD)
        elif control_message[0] == RequestType.SEND_ARRAY_EVENTS.value:
            send_notification(array_socket.socket, settings.notification_array_uint8, ARRAY_UINT8_PAYLOAD)
            send_notification(array_socket.socket, settings.notification_array_uint16, ARRAY_UINT16_PAYLOAD)
            send_notification(array_socket.socket, settings.notification_array_uint32, ARRAY_UINT32_PAYLOAD)
            send_notification(array_socket.socket, settings.notification_multi_dimensional_array_uint8, ARRAY_MULTIDIMENSIONAL_UINT8_PAYLOAD)
    control_connection.close()
