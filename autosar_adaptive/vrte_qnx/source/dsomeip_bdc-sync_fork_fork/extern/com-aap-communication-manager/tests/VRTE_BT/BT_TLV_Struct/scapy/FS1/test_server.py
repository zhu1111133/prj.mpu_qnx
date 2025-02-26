# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# @copyright (c) 2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of
# its contents to others without express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
#  utility model or design.
# ============================================================================================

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
    tlv_FLF_socket = Socket(SRC_IP, 2101, TransportProtocol.UDP, True)
    tlv_DLF_socket = Socket(SRC_IP, 2102, TransportProtocol.UDP, True)
    tlv_OM_socket = Socket(SRC_IP, 2103, TransportProtocol.UDP, True)
    yield subscribe_socket, control_server_socket, tlv_FLF_socket, tlv_DLF_socket, tlv_OM_socket

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------
@order(1)
def test_tlv_fixed_length_field_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to events with fixed length field.
    3. Check that Notifications are received with correct payload.
    '''
    subscribe_socket, control_server_socket, tlv_FLF_socket, _, _ = sockets
    settings = get_settings
    settings.control_connection, _ = control_server_socket.socket.accept()

    test_step = 'Wait until service is offered'
    settings.control_connection.send(bytes([RequestType.OFFER_STRUCT_TLV_FIXED_LENGTH_FIELD.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_struct_tlv_fixed_length_field)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_struct_tlv_fixed_length_field, settings.ips, settings.event_groups_flf)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_struct_tlv_fixed_length_field, settings.event_groups_flf)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_STRUCT_TLV_FIXED_LENGTH_FIELD_EVENTS.value]))

    wait_for_notification(tlv_FLF_socket.socket, settings.notification_structTlv_fixedLengthField, PAYLOAD_STRUCT_TLV_FIXED_LENGTH_FIELD)

@order(2)
def test_tlv_dynamic_length_field_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to events with dynamic length field.
    3. Check that Notifications are received with correct payload.
    '''
    subscribe_socket, _, _, tlv_DLF_socket, _ = sockets
    settings = get_settings

    test_step = 'Wait until service is offered'
    settings.control_connection.send(bytes([RequestType.OFFER_STRUCT_TLV_DYNAMIC_LENGTH_FIELD.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_struct_tlv_dynamic_length_field)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_struct_tlv_dynamic_length_field, settings.ips, settings.event_groups_dlf)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_struct_tlv_dynamic_length_field, settings.event_groups_dlf)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_STRUCT_TLV_DYNAMIC_LENGTH_FIELD_EVENTS.value]))

    wait_for_notification(tlv_DLF_socket.socket, settings.notification_structTlv_dynamicLengthField, PAYLOAD_STRUCT_TLV_DYNAMIC_LENGTH_FIELD)

@order(3)
def test_tlv_with_optional_members_receive(sockets, get_settings):
    '''
    Test Design
    -----------

    1. Waits for Offer Service.
    2. Subscribes to events with dynamic length field and optional data.
    3. Check that Notifications are received with correct payload.
    '''
    subscribe_socket, _, _, _, tlv_OM_socket = sockets
    settings = get_settings

    test_step = 'Wait until service is offered'
    settings.control_connection.send(bytes([RequestType.OFFER_STRUCT_TLV_WITH_OPTIONAL_MEMBERS.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_struct_tlv_with_optional_members)

    test_step = 'Send Subscribe message'
    subscribe(subscribe_socket.socket, settings.instance_struct_tlv_with_optional_members, settings.ips, settings.event_groups_om)

    test_step = 'Verify SubscribeAck message'
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_struct_tlv_with_optional_members, settings.event_groups_om)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

    settings.control_connection.send(bytes([RequestType.SEND_STRUCT_TLV_WITH_OPTIONAL_MEMBERS_EVENTS.value]))

    wait_for_notification(tlv_OM_socket.socket, settings.notification_structTlv_withOptionalMembers, PAYLOAD_STRUCT_TLV_WITH_MISSING_OPTIONAL_MEMBERS)
