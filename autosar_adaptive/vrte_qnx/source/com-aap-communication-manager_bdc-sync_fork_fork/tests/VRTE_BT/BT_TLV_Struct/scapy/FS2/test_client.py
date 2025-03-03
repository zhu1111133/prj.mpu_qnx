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
    tlv_FLF_socket = Socket(SRC_IP, 2101, TransportProtocol.UDP, True)
    tlv_DLF_socket = Socket(SRC_IP, 2102, TransportProtocol.UDP, True)
    tlv_OM_socket = Socket(SRC_IP, 2103, TransportProtocol.UDP, True)
    yield subscribe_socket, control_server_socket, tlv_FLF_socket, tlv_DLF_socket, tlv_OM_socket

@order(1)
def test_serializer_tlv(sockets, get_settings):
    subscribe_socket, control_server_socket, tlv_FLF_socket, tlv_DLF_socket, tlv_OM_socket = sockets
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
        elif control_message[0] == RequestType.OFFER_STRUCT_TLV_FIXED_LENGTH_FIELD.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_struct_tlv_fixed_length_field)
            offer_service(GlobalSockets.sd.socket, settings.instance_struct_tlv_fixed_length_field, SRC_IP)
        elif control_message[0] == RequestType.OFFER_STRUCT_TLV_DYNAMIC_LENGTH_FIELD.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_struct_tlv_dynamic_length_field)
            offer_service(GlobalSockets.sd.socket, settings.instance_struct_tlv_dynamic_length_field, SRC_IP)
        elif control_message[0] == RequestType.OFFER_STRUCT_TLV_WITH_OPTIONAL_MEMBERS.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_struct_tlv_with_optional_members)
            offer_service(GlobalSockets.sd.socket, settings.instance_struct_tlv_with_optional_members, SRC_IP)
        elif control_message[0] == RequestType.STRUCT_TLV_FIXED_LENGTH_FIELD_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_struct_tlv_fixed_length_field, settings.event_groups_flf)
        elif control_message[0] == RequestType.STRUCT_TLV_DYNAMIC_LENGTH_FIELD_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_struct_tlv_dynamic_length_field, settings.event_groups_dlf)
        elif control_message[0] == RequestType.STRUCT_TLV_WITH_OPTIONAL_MEMBERS_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_struct_tlv_with_optional_members, settings.event_groups_om)
        elif control_message[0] == RequestType.SEND_STRUCT_TLV_FIXED_LENGTH_FIELD_EVENTS.value:
            send_notification(tlv_FLF_socket.socket, settings.notification_structTlv_fixedLengthField, PAYLOAD_STRUCT_TLV_FIXED_LENGTH_FIELD)
            send_notification(tlv_FLF_socket.socket, settings.notification_structTlv_fixedLengthField, PAYLOAD_STRUCT_TLV_FIXED_LENGTH_FIELD_WITH_UNKNOW_DATA_ID)
            send_notification(tlv_FLF_socket.socket, settings.notification_structTlv_fixedLengthField, PAYLOAD_STRUCT_TLV_FIXED_LENGTH_FIELD_DUPLICATED_DATA_ID)
            send_notification(tlv_FLF_socket.socket, settings.notification_structTlv_fixedLengthField, PAYLOAD_STRUCT_TLV_FIXED_LENGTH_FIELD_WITH_MISSING_NON_OPTIONAL_MEMBER)
            send_notification(tlv_FLF_socket.socket, settings.notification_structTlv_fixedLengthField, PAYLOAD_NO_TLV_STRUCT_LENGTH_FIELD)
        elif control_message[0] == RequestType.SEND_STRUCT_TLV_DYNAMIC_LENGTH_FIELD_EVENTS.value:
            send_notification(tlv_DLF_socket.socket, settings.notification_structTlv_dynamicLengthField, PAYLOAD_STRUCT_TLV_DYNAMIC_LENGTH_FIELD)
        elif control_message[0] == RequestType.SEND_STRUCT_TLV_WITH_OPTIONAL_MEMBERS_EVENTS.value:
            send_notification(tlv_OM_socket.socket, settings.notification_structTlv_withOptionalMembers, PAYLOAD_STRUCT_TLV_WITH_MISSING_OPTIONAL_MEMBERS)
    control_connection.close()
