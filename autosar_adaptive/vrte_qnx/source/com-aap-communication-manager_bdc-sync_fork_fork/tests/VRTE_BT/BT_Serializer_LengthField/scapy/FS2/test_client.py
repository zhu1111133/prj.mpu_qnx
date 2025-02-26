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
TestClient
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
    l0_socket = Socket(SRC_IP, 2101, TransportProtocol.UDP, True)
    l1_socket = Socket(SRC_IP, 2102, TransportProtocol.UDP, True)
    l2_socket = Socket(SRC_IP, 2103, TransportProtocol.UDP, True)
    l4_socket = Socket(SRC_IP, 2104, TransportProtocol.UDP, True)
    lNone_socket = Socket(SRC_IP, 2105, TransportProtocol.UDP, True)
    yield subscribe_socket, control_server_socket, l0_socket, l1_socket, l2_socket, l4_socket, lNone_socket


@order(1)
def test_serializer_length_field(sockets, get_settings):
    subscribe_socket, control_server_socket, l0_socket, l1_socket, l2_socket, l4_socket, lNone_socket = sockets
    settings = get_settings
    control_connection, _ = control_server_socket.socket.accept()
    stopTest = False
    while not stopTest:
        startTime = time.time()
        print(f'Waiting for control message, time = {startTime}')
        control_message = control_connection.recv(1)
        if len(control_message) == 1:
            endtime = time.time()
            print(f'Received control message {control_message[0]} , time wait = {endtime - startTime}')

        if len(control_message) != 1:
            stopTest = True
        elif control_message[0] == RequestType.OFFER_LENGTH_FIELD0.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_length_field0)
            offer_service(GlobalSockets.sd.socket, settings.instance_length_field0, SRC_IP)
        elif control_message[0] == RequestType.OFFER_LENGTH_FIELD1.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_length_field1)
            offer_service(GlobalSockets.sd.socket, settings.instance_length_field1, SRC_IP)
        elif control_message[0] == RequestType.OFFER_LENGTH_FIELD2.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_length_field2)
            offer_service(GlobalSockets.sd.socket, settings.instance_length_field2, SRC_IP)
        elif control_message[0] == RequestType.OFFER_LENGTH_FIELD4.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_length_field4)
            offer_service(GlobalSockets.sd.socket, settings.instance_length_field4, SRC_IP)
        elif control_message[0] == RequestType.OFFER_LENGTH_FIELD_NONE.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_length_field_none)
            offer_service(GlobalSockets.sd.socket, settings.instance_length_field_none, SRC_IP)
        elif control_message[0] == RequestType.LENGTH_FIELD0_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_length_field0, settings.event_groups_l0)
        elif control_message[0] == RequestType.LENGTH_FIELD1_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_length_field1, settings.event_groups_l1)
        elif control_message[0] == RequestType.LENGTH_FIELD2_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_length_field2, settings.event_groups_l2)
        elif control_message[0] == RequestType.LENGTH_FIELD4_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_length_field4, settings.event_groups_l4)
        elif control_message[0] == RequestType.LENGTH_FIELD_NONE_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_length_field_none, settings.event_groups_lNone)
        elif control_message[0] == RequestType.SEND_LENGTH_FIELD0_EVENTS.value:
            send_notification(l0_socket.socket, settings.notification_l0_struct, PAYLOAD_L0_STRUCT)
            send_notification(l0_socket.socket, settings.notification_l0_struct, PAYLOAD_L0_STRUCT_UNEXPECTED_DATA)
            send_notification(l0_socket.socket, settings.notification_l0_string, PAYLOAD_L0_STRING)
            send_notification(l0_socket.socket, settings.notification_l0_array, PAYLOAD_L0_ARRAY)
        elif control_message[0] == RequestType.SEND_LENGTH_FIELD1_EVENTS.value:
            send_notification(l1_socket.socket, settings.notification_l1_struct, PAYLOAD_L1_STRUCT)
            send_notification(l1_socket.socket, settings.notification_l1_struct, PAYLOAD_L1_STRUCT_UNEXPECTED_DATA)
            send_notification(l1_socket.socket, settings.notification_l1_string, PAYLOAD_L1_STRING)
            send_notification(l1_socket.socket, settings.notification_l1_array, PAYLOAD_L1_ARRAY)
            send_notification(l1_socket.socket, settings.notification_l1_map, PAYLOAD_L1_MAP)
            send_notification(l1_socket.socket, settings.notification_l1_variant, PAYLOAD_L1_VARIANT)
            send_notification(l1_socket.socket, settings.notification_l1_vector, PAYLOAD_L1_VECTOR)
            send_notification(l1_socket.socket, settings.notification_l1_compare_array, PAYLOAD_L1_COMPAREARRAY)
            send_notification(l1_socket.socket, settings.notification_l1_struct_variant, PAYLOAD_L1_STRUCT_VARIANT)
            send_notification(l1_socket.socket, settings.notification_l1_struct_tlv, PAYLOAD_L1_STRUCT_TLV)
            send_notification(l1_socket.socket, settings.notification_l1_struct_tlv, PAYLOAD_L1_STRUCT_TLV_WITHOUT_OPTIONAL_MEMBER)
        elif control_message[0] == RequestType.SEND_LENGTH_FIELD2_EVENTS.value:
            send_notification(l2_socket.socket, settings.notification_l2_struct, PAYLOAD_L2_STRUCT)
            send_notification(l2_socket.socket, settings.notification_l2_struct, PAYLOAD_L2_STRUCT_UNEXPECTED_DATA)
            send_notification(l2_socket.socket, settings.notification_l2_string, PAYLOAD_L2_STRING)
            send_notification(l2_socket.socket, settings.notification_l2_array, PAYLOAD_L2_ARRAY)
            send_notification(l2_socket.socket, settings.notification_l2_map, PAYLOAD_L2_MAP)
            send_notification(l2_socket.socket, settings.notification_l2_variant, PAYLOAD_L2_VARIANT)
            send_notification(l2_socket.socket, settings.notification_l2_vector, PAYLOAD_L2_VECTOR)
            send_notification(l2_socket.socket, settings.notification_l2_struct_variant, PAYLOAD_L2_STRUCT_VARIANT)
            send_notification(l2_socket.socket, settings.notification_l2_struct_tlv, PAYLOAD_L2_STRUCT_TLV)
            send_notification(l2_socket.socket, settings.notification_l2_struct_tlv, PAYLOAD_L2_STRUCT_TLV_WITHOUT_OPTIONAL_MEMBER)
        elif control_message[0] == RequestType.SEND_LENGTH_FIELD4_EVENTS.value:
            send_notification(l4_socket.socket, settings.notification_l4_struct, PAYLOAD_L4_STRUCT)
            send_notification(l4_socket.socket, settings.notification_l4_struct, PAYLOAD_L4_STRUCT_UNEXPECTED_DATA)
            send_notification(l4_socket.socket, settings.notification_l4_string, PAYLOAD_L4_STRING)
            send_notification(l4_socket.socket, settings.notification_l4_array, PAYLOAD_L4_ARRAY)
            send_notification(l4_socket.socket, settings.notification_l4_map, PAYLOAD_L4_MAP)
            send_notification(l4_socket.socket, settings.notification_l4_variant, PAYLOAD_L4_VARIANT)
            send_notification(l4_socket.socket, settings.notification_l4_vector, PAYLOAD_L4_VECTOR)
            send_notification(l4_socket.socket, settings.notification_l4_struct_variant, PAYLOAD_L4_STRUCT_VARIANT)
            send_notification(l4_socket.socket, settings.notification_l4_struct_tlv, PAYLOAD_L4_STRUCT_TLV)
            send_notification(l4_socket.socket, settings.notification_l4_struct_tlv, PAYLOAD_L4_STRUCT_TLV_WITHOUT_OPTIONAL_MEMBER)
        elif control_message[0] == RequestType.SEND_LENGTH_FIELD_NONE_EVENTS.value:
            send_notification(lNone_socket.socket, settings.notification_lNone_struct, PAYLOAD_LNONE_STRUCT)
            send_notification(lNone_socket.socket, settings.notification_lNone_struct, PAYLOAD_L0_STRUCT_UNEXPECTED_DATA)
            send_notification(lNone_socket.socket, settings.notification_lNone_string, PAYLOAD_LNONE_STRING)
            send_notification(lNone_socket.socket, settings.notification_lNone_array, PAYLOAD_LNONE_ARRAY)
            send_notification(lNone_socket.socket, settings.notification_lNone_map, PAYLOAD_LNONE_MAP)
            send_notification(lNone_socket.socket, settings.notification_lNone_vector, PAYLOAD_LNONE_VECTOR)
    control_connection.close()
