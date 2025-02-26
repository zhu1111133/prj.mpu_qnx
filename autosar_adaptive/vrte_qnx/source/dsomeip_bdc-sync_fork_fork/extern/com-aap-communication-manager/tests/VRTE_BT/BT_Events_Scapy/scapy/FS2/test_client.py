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

import os
import sys
import socket
import struct
import pytest

from scapy.contrib.automotive.someip import *
from e2e_calculations import *

sys.path.append(os.path.dirname(os.path.dirname(__file__)))
from settings import *

# Defines
order = pytest.mark.order

SRC_IP = '192.168.111.11'
DST_IP = '192.168.111.10'

def send_e2e_notification(socket, notification_settings, profile, counter, data_id, payload, data_id_mode=DataIdMode.BOTH, insert_error=False):
    """
    Helper function to send notifications.
    Should be used after the adaptive application has subscribed to the notification.
    """
    sip = SOMEIP()
    sip.srv_id = notification_settings.instance.service_id
    sip.sub_id = "EVENT_ID"
    sip.event_id = notification_settings.event.event_id
    sip.client_id = 0x0
    sip.session_id = notification_settings.session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    if profile == ProfileType.PROFILE04.value:
        e2e_data = get_profile_4_notification_payload(counter, sip, payload, data_id, insert_error)
    elif profile == ProfileType.PROFILE05.value:
        e2e_data = get_profile_5_notification_payload(counter, sip, payload, data_id, insert_error)
    elif profile == ProfileType.PROFILE06.value:
        e2e_data = get_profile_6_notification_payload(counter, sip, payload, data_id, insert_error)
    elif profile == ProfileType.PROFILE07.value:
        e2e_data = get_profile_7_notification_payload(counter, sip, payload, data_id, insert_error)
    elif profile == ProfileType.PROFILE11.value:
        e2e_data = get_profile_11_notification_payload(counter, sip, payload, data_id, data_id_mode, insert_error)

    sip.add_payload(bytes(e2e_data))

    if notification_settings.event.transport_protocol == TransportProtocol.UDP:
        port = notification_settings.instance.udp_port
        if notification_settings.multicast_port > 0:
            port = notification_settings.multicast_port
        socket.sendto(bytes(sip), (notification_settings.ips.dst_ip, port))
    else:
        socket.sendall(bytes(sip))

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

def wait_for_subscribes_and_not_send_subscribeAck(socket, instance, event_groups, ignore_cyclic_sd_messages = True):
    """
    Helper function that waits until the adaptive app perform subscribe.
    """
    i = 0
    receive_event_groups = set()
    expected_group_ids = set([x.group_id for x in event_groups])
    while i < len(event_groups):
        _, sd = get_sd_message(socket, 30)
        # skip over startOffer, stopOffer and unsubscribe messages
        if (ignore_cyclic_sd_messages and (sd.entry_array[0].type == 0x01 or sd.entry_array[0].type == 0x00)) or (len(sd.entry_array) == 1 and sd.entry_array[0].ttl == 0):
            continue
        if len(sd.entry_array) == 1: # If len(sd.entry_array) == 1, the subscribe message is at sd.entry_array[0]
            sd_event_group = sd.entry_array[0]
        else: # Else, the subscribe message is at sd.entry_array[1]
            sd_event_group = sd.entry_array[1]
        # Check that this sd message is a subscribe
        assert sd_event_group.type == 0x06
        # Check that is the expected service_id
        assert sd_event_group.srv_id == instance.service_id
        # Check that is the expected instance_id
        assert sd_event_group.inst_id == instance.instance_id
        # Check that is one of the eventGroupIds
        event_group = [x for x in event_groups if x.group_id == sd_event_group.eventgroup_id]
        assert len(event_group) == 1
        receive_event_groups.add(sd_event_group.eventgroup_id)
        i += 1
    assert receive_event_groups == expected_group_ids

@order(1)
def test_profile_check_status(sockets, get_settings):
    subscribe_socket, control_server_socket, instance_socket = sockets
    settings = get_settings
    control_connection, _ = control_server_socket.socket.accept()
    stop_test = False
    max_delta_counter = 14
    profile04_counter = 0
    profile05_counter = 0
    while not stop_test:
        control_message = control_connection.recv(1)
        if len(control_message) != 1:
            stop_test = True
        elif control_message[0] == RequestTypeClient.OFFER_INSTANCE.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance)
            offer_service(GlobalSockets.sd.socket, settings.instance, SRC_IP)
        elif control_message[0] == RequestTypeClient.WAIT_FOR_EVENTS_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance, settings.event_groups)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE04_KOK_EVENTS.value:
            counter_bytes = list(struct.pack('>H', profile04_counter))
            send_e2e_notification(instance_socket.socket, settings.notification_profile04, ProfileType.PROFILE04.value, counter_bytes, [0x00, 0x00, 0x04, 0x60], CORRECT_STRING_PAYLOAD)
            profile04_counter += 1
        elif control_message[0] == RequestTypeClient.SEND_PROFILE04_KREPEATED_EVENTS.value:
            counter_bytes = list(struct.pack('>H', profile04_counter - 1))
            send_e2e_notification(instance_socket.socket, settings.notification_profile04, ProfileType.PROFILE04.value, counter_bytes, [0x00, 0x00, 0x04, 0x60], CORRECT_STRING_PAYLOAD)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE04_KWRONGSEQUENCE_EVENTS.value:
            counter_bytes = list(struct.pack('>H', profile04_counter + max_delta_counter + 1))
            send_e2e_notification(instance_socket.socket, settings.notification_profile04, ProfileType.PROFILE04.value, counter_bytes, [0x00, 0x00, 0x04, 0x60], CORRECT_STRING_PAYLOAD)
            profile04_counter += max_delta_counter + 2
        elif control_message[0] == RequestTypeClient.SEND_PROFILE04_KERROR_EVENTS.value:
            counter_bytes = list(struct.pack('>H', profile04_counter))
            send_e2e_notification(instance_socket.socket, settings.notification_profile04, ProfileType.PROFILE04.value, counter_bytes, [0x00, 0x00, 0x04, 0x60], CORRECT_STRING_PAYLOAD, insert_error=True)
            profile04_counter += 1 
        elif control_message[0] == RequestTypeClient.SEND_PROFILE05_KOK_EVENTS.value:
            counter_bytes = list(struct.pack('>B', profile05_counter))
            send_e2e_notification(instance_socket.socket, settings.notification_profile05, ProfileType.PROFILE05.value, counter_bytes, [0x04, 0x61], CORRECT_STRING_PAYLOAD)
            profile05_counter += 1
        elif control_message[0] == RequestTypeClient.SEND_PROFILE05_KREPEATED_EVENTS.value:
            counter_bytes = list(struct.pack('>B', profile05_counter - 1))
            send_e2e_notification(instance_socket.socket, settings.notification_profile05, ProfileType.PROFILE05.value, counter_bytes, [0x04, 0x61], CORRECT_STRING_PAYLOAD)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE05_KWRONGSEQUENCE_EVENTS.value:
            counter_bytes = list(struct.pack('>B', profile05_counter + max_delta_counter + 1))
            send_e2e_notification(instance_socket.socket, settings.notification_profile05, ProfileType.PROFILE05.value, counter_bytes, [0x04, 0x61], CORRECT_STRING_PAYLOAD)
            profile05_counter += max_delta_counter + 2
        elif control_message[0] == RequestTypeClient.SEND_PROFILE05_KERROR_EVENTS.value:
            counter_bytes = list(struct.pack('>B', profile05_counter))
            send_e2e_notification(instance_socket.socket, settings.notification_profile05, ProfileType.PROFILE05.value, counter_bytes, [0x04, 0x61], CORRECT_STRING_PAYLOAD, insert_error=True)
            profile05_counter += 1
        elif control_message[0] == RequestTypeClient.SEND_PROFILE06_KOK_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile06, ProfileType.PROFILE06.value, [0x00], [0x04, 0x62], CORRECT_STRING_PAYLOAD)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE06_KREPEATED_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile06, ProfileType.PROFILE06.value, [0x00], [0x04, 0x62], CORRECT_STRING_PAYLOAD)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE06_KWRONGSEQUENCE_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile06, ProfileType.PROFILE06.value, [0xff], [0x04, 0x62], CORRECT_STRING_PAYLOAD)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE06_KERROR_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile06, ProfileType.PROFILE06.value, [0xff], [0x04, 0x62], CORRECT_STRING_PAYLOAD, insert_error=True)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE07_KOK_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile07, ProfileType.PROFILE07.value, [0x00, 0x00, 0x00, 0x00], [0x00, 0x00, 0x04, 0x63], CORRECT_STRING_PAYLOAD)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE07_KREPEATED_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile07, ProfileType.PROFILE07.value, [0x00, 0x00, 0x00, 0x00], [0x00, 0x00, 0x04, 0x63], CORRECT_STRING_PAYLOAD)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE07_KWRONGSEQUENCE_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile07, ProfileType.PROFILE07.value, [0x00, 0x00, 0x00, 0xff], [0x00, 0x00, 0x04, 0x63], CORRECT_STRING_PAYLOAD)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE07_KERROR_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile07, ProfileType.PROFILE07.value, [0x00, 0x00, 0x00, 0xff], [0x00, 0x00, 0x04, 0x63], CORRECT_STRING_PAYLOAD, insert_error=True)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE11_KOK_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile11, ProfileType.PROFILE11.value, [0x00], [0x04, 0x64], CORRECT_STRING_PAYLOAD, DataIdMode.BOTH)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE11_KREPEATED_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile11, ProfileType.PROFILE11.value, [0x00], [0x04, 0x64], CORRECT_STRING_PAYLOAD, DataIdMode.BOTH)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE11_KWRONGSEQUENCE_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile11, ProfileType.PROFILE11.value, [0x0e], [0x04, 0x64], CORRECT_STRING_PAYLOAD, DataIdMode.BOTH)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE11_KERROR_EVENTS.value:
            send_e2e_notification(instance_socket.socket, settings.notification_profile11, ProfileType.PROFILE11.value, [0x0e], [0x04, 0x64], CORRECT_STRING_PAYLOAD, DataIdMode.BOTH, True)
        elif control_message[0] == RequestTypeClient.SEND_PROFILE_DISABLED_EVENTS.value:
            send_notification(instance_socket.socket, settings.notification_profileDisabled, CORRECT_STRING_PAYLOAD)
        elif control_message[0] == RequestTypeClient.RESET_COUNTER.value:
            profile04_counter = 0
            profile05_counter = 0
        elif control_message[0] == RequestTypeClient.CHECK_SUBSCRIBESTATE_PENDING.value:
            wait_for_subscribes_and_not_send_subscribeAck(subscribe_socket.socket, settings.instance, settings.event_groups)
        elif control_message[0] == RequestTypeClient.CHECK_SUBSCRIBESTATE_SUBSCRIBED.value:
            send_subscribe_ack(subscribe_socket.socket, settings.instance, DST_IP, settings.event_groups[:1][0])