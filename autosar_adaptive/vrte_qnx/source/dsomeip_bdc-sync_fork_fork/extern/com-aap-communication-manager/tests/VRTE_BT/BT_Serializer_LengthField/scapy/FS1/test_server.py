# =================================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------------------
# @copyright (c) 2022-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its
# contents to others without express authorization is prohibited. Offenders will be held liable for
# the payment of damages. All rights reserved in the event of the grant of a patent, utility model
# or design.
# =================================================================================================

"""
TestServer
"""

import os
import sys
import socket
import struct
import pytest
import time

# Common network settings for skeleton/proxy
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
    l0_socket = Socket(SRC_IP, 2101, TransportProtocol.UDP, True)
    l1_socket = Socket(SRC_IP, 2102, TransportProtocol.UDP, True)
    l2_socket = Socket(SRC_IP, 2103, TransportProtocol.UDP, True)
    l4_socket = Socket(SRC_IP, 2104, TransportProtocol.UDP, True)
    lNone_socket = Socket(SRC_IP, 2105, TransportProtocol.UDP, True)
    yield subscribe_socket, control_server_socket, l0_socket, l1_socket, l2_socket, l4_socket, lNone_socket

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------
@order(1)
def test_length_field_0_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to events with length field 0.
    3. Check that Notifications are received with correct payload.
    '''
    subscribe_socket, control_server_socket, l0_socket, _, _, _, _ = sockets
    settings = get_settings
    settings.control_connection, _ = control_server_socket.socket.accept()

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_LENGTH_FIELD0.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_length_field0)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_length_field0, settings.ips, settings.event_groups_l0)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_length_field0, settings.event_groups_l0)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_LENGTH_FIELD0_EVENTS.value]))

    wait_for_notification(l0_socket.socket, settings.notification_l0_struct, PAYLOAD_L0_STRUCT)
    wait_for_notification(l0_socket.socket, settings.notification_l0_string, PAYLOAD_L0_STRING)
    wait_for_notification(l0_socket.socket, settings.notification_l0_array, PAYLOAD_L0_ARRAY)

@order(2)
def test_length_field_1_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to events with length field 1.
    3. Check that Notifications are received with correct payload.
    '''
    subscribe_socket, _, _, l1_socket, _, _, _ = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_LENGTH_FIELD1.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_length_field1)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_length_field1, settings.ips, settings.event_groups_l1)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_length_field1, settings.event_groups_l1)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_LENGTH_FIELD1_EVENTS.value]))

    wait_for_notification(l1_socket.socket, settings.notification_l1_struct, PAYLOAD_L1_STRUCT)
    wait_for_notification(l1_socket.socket, settings.notification_l1_string, PAYLOAD_L1_STRING)
    wait_for_notification(l1_socket.socket, settings.notification_l1_array, PAYLOAD_L1_ARRAY)
    wait_for_notification(l1_socket.socket, settings.notification_l1_map, PAYLOAD_L1_MAP)
    wait_for_notification(l1_socket.socket, settings.notification_l1_variant, PAYLOAD_L1_VARIANT)
    wait_for_notification(l1_socket.socket, settings.notification_l1_vector, PAYLOAD_L1_VECTOR)
    wait_for_notification(l1_socket.socket, settings.notification_l1_compare_array, PAYLOAD_L1_COMPAREARRAY)
    wait_for_notification(l1_socket.socket, settings.notification_l1_struct_tlv, PAYLOAD_L1_STRUCT_TLV)
    wait_for_notification(l1_socket.socket, settings.notification_l1_struct_tlv, PAYLOAD_L1_STRUCT_TLV_WITHOUT_OPTIONAL_MEMBER)

@order(3)
def test_length_field_2_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to events with length field 2.
    3. Check that Notifications are received with correct payload.
    '''
    subscribe_socket, _, _, _, l2_socket, _, _ = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_LENGTH_FIELD2.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_length_field2)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_length_field2, settings.ips, settings.event_groups_l2)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_length_field2, settings.event_groups_l2)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_LENGTH_FIELD2_EVENTS.value]))

    wait_for_notification(l2_socket.socket, settings.notification_l2_struct, PAYLOAD_L2_STRUCT)
    wait_for_notification(l2_socket.socket, settings.notification_l2_string, PAYLOAD_L2_STRING)
    wait_for_notification(l2_socket.socket, settings.notification_l2_array, PAYLOAD_L2_ARRAY)
    wait_for_notification(l2_socket.socket, settings.notification_l2_map, PAYLOAD_L2_MAP)
    wait_for_notification(l2_socket.socket, settings.notification_l2_variant, PAYLOAD_L2_VARIANT)
    wait_for_notification(l2_socket.socket, settings.notification_l2_vector, PAYLOAD_L2_VECTOR)
    wait_for_notification(l2_socket.socket, settings.notification_l2_struct_tlv, PAYLOAD_L2_STRUCT_TLV)
    wait_for_notification(l2_socket.socket, settings.notification_l2_struct_tlv, PAYLOAD_L2_STRUCT_TLV_WITHOUT_OPTIONAL_MEMBER)

@order(4)
def test_length_field_4_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to events with length field 4.
    3. Check that Notifications are received with correct payload.
    '''
    subscribe_socket, _, _, _, _, l4_socket, _ = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_LENGTH_FIELD4.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_length_field4)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_length_field4, settings.ips, settings.event_groups_l4)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_length_field4, settings.event_groups_l4)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_LENGTH_FIELD4_EVENTS.value]))

    wait_for_notification(l4_socket.socket, settings.notification_l4_struct, PAYLOAD_L4_STRUCT)
    wait_for_notification(l4_socket.socket, settings.notification_l4_string, PAYLOAD_L4_STRING)
    wait_for_notification(l4_socket.socket, settings.notification_l4_array, PAYLOAD_L4_ARRAY)
    wait_for_notification(l4_socket.socket, settings.notification_l4_map, PAYLOAD_L4_MAP)
    wait_for_notification(l4_socket.socket, settings.notification_l4_variant, PAYLOAD_L4_VARIANT)
    wait_for_notification(l4_socket.socket, settings.notification_l4_vector, PAYLOAD_L4_VECTOR)
    wait_for_notification(l4_socket.socket, settings.notification_l4_struct_tlv, PAYLOAD_L4_STRUCT_TLV)
    wait_for_notification(l4_socket.socket, settings.notification_l4_struct_tlv, PAYLOAD_L4_STRUCT_TLV_WITHOUT_OPTIONAL_MEMBER)

@order(5)
def test_length_field_none_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to events with length field None.
    3. Check that Notifications are received with correct payload.
    '''
    subscribe_socket, _, _, _, _, _, lNone_socket = sockets
    settings = get_settings

    test_step = 'Receive multicast message (Offer Service)'
    settings.control_connection.send(bytes([RequestType.OFFER_LENGTH_FIELD_NONE.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_length_field_none)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_length_field_none, settings.ips, settings.event_groups_lNone)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_length_field_none, settings.event_groups_lNone)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_LENGTH_FIELD_NONE_EVENTS.value]))

    wait_for_notification(lNone_socket.socket, settings.notification_lNone_struct, PAYLOAD_LNONE_STRUCT)
    wait_for_notification(lNone_socket.socket, settings.notification_lNone_string, PAYLOAD_LNONE_STRING)
    wait_for_notification(lNone_socket.socket, settings.notification_lNone_array, PAYLOAD_LNONE_ARRAY)
    wait_for_notification(lNone_socket.socket, settings.notification_lNone_map, PAYLOAD_LNONE_MAP)
    wait_for_notification(lNone_socket.socket, settings.notification_lNone_vector, PAYLOAD_LNONE_VECTOR)
