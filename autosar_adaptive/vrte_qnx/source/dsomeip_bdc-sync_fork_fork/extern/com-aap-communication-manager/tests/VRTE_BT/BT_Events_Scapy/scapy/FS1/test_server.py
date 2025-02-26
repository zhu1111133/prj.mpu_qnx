#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2024 by DENSO CORPORATION and ETAS GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and ETAS GmbH.
# Any unauthorized copy, use or distribution is an offensive act against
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

from e2e_calculations import *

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
    each_profiles_events_socket = Socket(SRC_IP, 2104, TransportProtocol.UDP, True)
    yield subscribe_socket, control_server_socket, each_profiles_events_socket

def wait_for_e2e_notification(socket, control_connection, notification_settings, profile, counter, data_id, payload, data_id_mode=DataIdMode.BOTH, timeout=5):
    """
    Helper function that waits for a notification sent from the adaptive app.
    """
    raw_message = get_raw_message(socket, timeout)

    sip = SOMEIP()
    sip.srv_id = notification_settings.instance.service_id
    sip.sub_id = 1 # EVENT_ID
    sip.event_id = notification_settings.event.event_id
    sip.session_id = notification_settings.session_id
    sip.msg_type = SOMEIP.TYPE_NOTIFICATION
    sip.retcode = SOMEIP.RET_E_OK

    if profile == ProfileType.PROFILE04.value:
        e2e_data = get_profile_4_notification_payload(counter, sip, payload, data_id)
    elif profile == ProfileType.PROFILE05.value:
        e2e_data = get_profile_5_notification_payload(counter, sip, payload, data_id)
    elif profile == ProfileType.PROFILE06.value:
        e2e_data = get_profile_6_notification_payload(counter, sip, payload, data_id)
    elif profile == ProfileType.PROFILE07.value:
        e2e_data = get_profile_7_notification_payload(counter, sip, payload, data_id)
    elif profile == ProfileType.PROFILE11.value:
        e2e_data = get_profile_11_notification_payload(counter, sip, payload, data_id, data_id_mode)

    sip.add_payload(bytes(e2e_data))

    expected_data  = bytes(sip)
    if raw_message == expected_data:
        if profile == ProfileType.PROFILE04.value:
            control_connection.send(bytes([RequestTypeServer.CHECK_PROFILE04_OK.value]))
        elif profile == ProfileType.PROFILE05.value:
            control_connection.send(bytes([RequestTypeServer.CHECK_PROFILE05_OK.value]))
        elif profile == ProfileType.PROFILE06.value:
            control_connection.send(bytes([RequestTypeServer.CHECK_PROFILE06_OK.value]))
        elif profile == ProfileType.PROFILE07.value:
            control_connection.send(bytes([RequestTypeServer.CHECK_PROFILE07_OK.value]))
        elif profile == ProfileType.PROFILE11.value:
            control_connection.send(bytes([RequestTypeServer.CHECK_PROFILE11_OK.value]))
    else:
        control_connection.send(bytes([RequestTypeServer.CHECK_FAIL.value]))

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------
@order(1)
def test_each_profiles_events_receive(sockets, get_settings):
    subscribe_socket, control_server_socket, each_profiles_events_socket = sockets
    settings = get_settings
    settings.control_connection, _ = control_server_socket.socket.accept()

    # Receive multicast message (Offer Service)
    settings.control_connection.send(bytes([RequestTypeServer.OFFER_INSTANCE.value]))
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance)

    # Send Subscribe message
    subscribe(subscribe_socket.socket, settings.instance, settings.ips, settings.event_groups)

    # Verify SubscribeAck message
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance, settings.event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)
    settings.control_connection.send(bytes([RequestTypeServer.SEND_EACH_PROFILES_EVENTS.value]))

    # Profile5,6,11 does not include DataID in E2EHeader, so use CRC to check if it is as expected
    # Wait notification and check the data
    wait_for_e2e_notification(each_profiles_events_socket.socket, settings.control_connection, settings.notification_profile04, ProfileType.PROFILE04.value, [0x00, 0x00], [0x00, 0x00, 0x04, 0x60], CORRECT_STRING_PAYLOAD)
    wait_for_e2e_notification(each_profiles_events_socket.socket, settings.control_connection, settings.notification_profile05, ProfileType.PROFILE05.value, [0x00], [0x04, 0x61], CORRECT_STRING_PAYLOAD)
    wait_for_e2e_notification(each_profiles_events_socket.socket, settings.control_connection, settings.notification_profile06, ProfileType.PROFILE06.value, [0x00], [0x04, 0x62], CORRECT_STRING_PAYLOAD)
    wait_for_e2e_notification(each_profiles_events_socket.socket, settings.control_connection, settings.notification_profile07, ProfileType.PROFILE07.value, [0x00, 0x00, 0x00, 0x00], [0x00, 0x00, 0x04, 0x63], CORRECT_STRING_PAYLOAD)
    wait_for_e2e_notification(each_profiles_events_socket.socket, settings.control_connection, settings.notification_profile11, ProfileType.PROFILE11.value, [0x00], [0x04, 0x64], CORRECT_STRING_PAYLOAD)
    wait_for_stop_offer_service(GlobalSockets.sd.socket, settings.instance)
