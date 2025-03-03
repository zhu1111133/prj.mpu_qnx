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
    instance_socket = Socket(SRC_IP, 2104, TransportProtocol.UDP, True)
    yield subscribe_socket, control_server_socket, instance_socket

@order(1)
def test_serializer_malformed(sockets, get_settings):
    subscribe_socket, control_server_socket, instance_socket = sockets
    settings = get_settings
    control_connection, _ = control_server_socket.socket.accept()
    stop_test = False
    while not stop_test:
        control_message = control_connection.recv(1)
        if len(control_message) != 1:
            stop_test = True
        elif control_message[0] == RequestType.OFFER_INSTANCE.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance)
            offer_service(GlobalSockets.sd.socket, settings.instance, SRC_IP)
        elif control_message[0] == RequestType.WAIT_FOR_EVENTS_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance, settings.event_groups)
        elif control_message[0] == RequestType.SEND_EVENTS.value:
            send_notification(instance_socket.socket, settings.notification_struct, CORRECT_STRUCT_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_struct, MALFORMED_STRUCT_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_string, CORRECT_STRING_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_string, MALFORMED_STRING_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_array, CORRECT_ARRAY_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_array, MALFORMED_ARRAY_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_variant, CORRECT_VARIANT_STRUCT_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_variant, MALFORMED_VARIANT_STRUCT_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_variant, CORRECT_VARIANT_STRING_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_variant, MALFORMED_VARIANT_STRING_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_variant, CORRECT_VARIANT_ARRAY_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_variant, MALFORMED_VARIANT_ARRAY_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_struct_tlv, CORRECT_STRUCT_STRUCT_TLV_PAYLOAD)
            send_notification(instance_socket.socket, settings.notification_struct_tlv, MALFORMED_STRUCT_STRUCT_TLV_PAYLOAD)
