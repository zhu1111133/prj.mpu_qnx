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
TestServer
"""

import os
import sys
import socket
import struct
import pytest
import time

sys.path.append(os.path.dirname(os.path.dirname(__file__)))
from settings import *

# Defines
order = pytest.mark.order

SRC_IP = '192.168.111.10'
DST_IP = '192.168.111.11'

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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------
# Primitive data type Test
@order(1)
def test_serialization_primitivedata_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to primitive events.
    3. Check that Notifications are received with correct payload.
    '''
    subscribe_socket, control_server_socket, primitive_socket, _, _, _, _, _, _ = sockets
    settings = get_settings
    settings.control_connection, _ = control_server_socket.socket.accept()

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_PRIMITIVE.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_primitive)


    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_primitive, settings.ips, settings.primitive_event_groups)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_primitive, settings.primitive_event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_PRIMITIVE_EVENTS.value]))

    wait_for_notification(primitive_socket.socket, settings.notification_bool, PRIMITIVE_BOOL_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_int8, PRIMITIVE_INT8_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_int16, PRIMITIVE_INT16_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_int32, PRIMITIVE_INT32_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_int64, PRIMITIVE_INT64_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_uint8, PRIMITIVE_UINT8_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_uint16, PRIMITIVE_UINT16_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_uint32, PRIMITIVE_UINT32_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_uint64, PRIMITIVE_UINT64_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_float, PRIMITIVE_FLOAT_PAYLOAD)
    wait_for_notification(primitive_socket.socket, settings.notification_double, PRIMITIVE_DOUBLE_PAYLOAD)

# String data type Test
@order(2)
def test_serialization_stringdata_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to string event.
    3. Check that Notification is received with correct payload.
    '''
    subscribe_socket, _, _, string_socket, _, _, _, _, _ = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_STRING.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_string)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_string, settings.ips, settings.string_event_groups)


    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_string, settings.string_event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_STRING_EVENT.value]))

    wait_for_notification(string_socket.socket, settings.notification_string, STRING_PAYLOAD)

# Array data type Test
@order(3)
def test_serialization_arraydata_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to array events.
    3. Check that Notifications are received with correct payload.
    '''

    subscribe_socket, _, _, _, _, _, _, _, array_socket = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_ARRAY.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_array)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_array, settings.ips, settings.array_event_groups)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_array, settings.array_event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_ARRAY_EVENTS.value]))

    wait_for_notification(array_socket.socket, settings.notification_array_uint8, ARRAY_UINT8_PAYLOAD)
    wait_for_notification(array_socket.socket, settings.notification_array_uint16, ARRAY_UINT16_PAYLOAD)
    wait_for_notification(array_socket.socket, settings.notification_array_uint32, ARRAY_UINT32_PAYLOAD)
    wait_for_notification(array_socket.socket, settings.notification_multi_dimensional_array_uint8, ARRAY_MULTIDIMENSIONAL_UINT8_PAYLOAD)

# Vector data type Test
@order(4)
def test_serialization_vectordata_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to vector event.
    3. Check that Notification is received with correct payload.
    '''

    subscribe_socket, _, _, _, vector_socket, _, _, _, _ = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_VECTOR.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_vector)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_vector, settings.ips, settings.vector_event_groups)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_vector, settings.vector_event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_VECTOR_EVENT.value]))

    wait_for_notification(vector_socket.socket, settings.notification_vector, VECTOR_PAYLOAD)

# Struct data type Test
@order(5)
def test_serialization_structdata_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to struct event.
    3. Check that Notification is received with correct payload.
    '''

    subscribe_socket, _, _, _, _, struct_socket, _, _, _ = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_STRUCT.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_struct)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_struct, settings.ips, settings.struct_event_groups)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_struct, settings.struct_event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_STRUCT_EVENT.value]))

    wait_for_notification(struct_socket.socket, settings.notification_struct, STRUCT_PAYLOAD)

# Enum data type Test
@order(6)
def test_serialization_enumdata_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to enum event.
    3. Check that Notification is received with correct payload.
    '''

    subscribe_socket, _, _, _, _, _, enum_socket, _, _ = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_EMUN.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_enum)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_enum, settings.ips, settings.enum_event_groups)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_enum, settings.enum_event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_ENUM_EVENT.value]))

    wait_for_notification(enum_socket.socket, settings.notification_enum, ENUM_PAYLOAD)

# Variant data type Test
@order(7)
def test_serialization_variantdata_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to variant event.
    3. Check that Notification is received with correct payload.
    '''

    subscribe_socket, _, _, _, _, _, _, variant_socket, _ = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_VARIANT.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_variant)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_variant, settings.ips, settings.variant_event_groups)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_variant, settings.variant_event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)
    
    settings.control_connection.send(bytes([RequestType.SEND_VARIANT_UINT_EVENT.value]))
    wait_for_notification(variant_socket.socket, settings.notification_variant, VARIANT_UINT16_PAYLOAD)
    settings.control_connection.send(bytes([RequestType.SEND_VARIANT_STRING_EVENT.value]))
    wait_for_notification(variant_socket.socket, settings.notification_variant, VARIANT_STRING_PAYLOAD)
    settings.control_connection.close()
