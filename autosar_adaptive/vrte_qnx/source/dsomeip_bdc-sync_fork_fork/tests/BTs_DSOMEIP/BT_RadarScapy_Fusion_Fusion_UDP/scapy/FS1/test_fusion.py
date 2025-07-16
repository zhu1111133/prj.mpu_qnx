# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

"""
TestServer
"""
import sys
import os
import time

import pytest
import struct
import socket
import copy
from scapy.all import *
load_contrib('automotive.someip')

import network_settings.multiple_machines
from enum import Enum
from utils import utils, serv_sock_utils, sockets
from lib.marks import rqm_id, tests


load_contrib('automotive.someip')
# Defines
order = pytest.mark.order


# Just a metadata class for name used in .rst


class someip_dynamic_RadarScapy_Fusion_Fusion_UDP():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SUBSCRIBE = '0'
    RECEIVED_OFFER = '1'
    UNSUBSCRIBE = '2'
    FIND_SERVICE = '3'
    VERIFY_NOT_SUBSCRIBED = '4'
    VERIFY_SUBSCRIBED = '5'
    EXIT = 'E'


class settings:
    """
    Settings class.
    """
    # Set direction of messages send
    msg_source = utils.source.RADAR

    """
    IP Identification fields
    """
    next_sd_id = 1
    next_someip_id = 0xa000

    """
    SOMEIP session id
    """
    session_id_sd_unicast_receive_11 = 1
    session_id_sd_unicast_receive_12 = 1
    session_id_sd_unicast_send_11 = 1
    session_id_sd_unicast_send_12 = 1
    session_id_sd_multicast_receive_11 = 1
    session_id_sd_multicast_receive_12 = 1
    session_id_sd_multicast_send_11 = 1
    session_id_sd_multicast_send_12 = 1
    session_id = 1


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(
        network_settings.multiple_machines.sd_multicast_address, network_settings.multiple_machines.MULTICAST_GROUP)
    yield sock.socket
    del sock


@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.multiple_machines.sd_radar_address, None)
    yield sock.socket
    del sock


@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.multiple_machines.udp_radar_address)
    yield sock.socket
    del sock


@pytest.fixture(name="control_channel", scope="module", autouse=True)  # client 12
def fixture_control_channel():
    control_channel = serv_sock_utils.ServSock("192.168.111.10", 31337)
    yield control_channel
    control_channel.send_message(TestCommand.EXIT)
    assert control_channel.get_message(1, 1) == TestCommand.EXIT
    del control_channel


@pytest.fixture(name="control_channel1", scope="module", autouse=True)  # client 11
def fixture_control_channel1():
    control_channel = serv_sock_utils.ServSock("192.168.111.10", 31338)
    yield control_channel
    control_channel.send_message(TestCommand.EXIT)
    assert control_channel.get_message(1, 1) == TestCommand.EXIT
    del control_channel

def verify_subscribe(data, eventGroup, settings, session_id, ip, reqInit = True):
    """
    Verify offer.
    """
    someip = SOMEIP(data[0:len(SOMEIP())])
    sd = SD(data[len(SOMEIP()):len(data)])
    LENGTH_OF_ENTRIES_ARRAY_START_BYTE = 20
    LENGTH_OF_ENTRIES_ARRAY_END_BYTE = 23
    LENGTH_OF_OPTIONS_ARRAY_START_BYTE = 40
    LENGTH_OF_OPTIONS_ARRAY_END_BYTE = 43
    assert someip.srv_id == 0xffff
    assert someip.event_id == 0x0100
    assert someip.client_id == 0x0000
    assert someip.session_id == session_id
    session_id +=1
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type == 0x02
    assert someip.retcode == 0x00

    entryArray = copy.copy(sd.entry_array[0])

    length_of_entries_array = int.from_bytes(
        data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    if (reqInit):
        assert length_of_entries_array == 32                #Length of entries array (stop + subscribe)
    else:
        assert length_of_entries_array == 16                #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0  # Reboot, Unicast flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    assert sd.entry_array[0].type == 0x06  # Subscribe
    assert sd.entry_array[0].index_1 == 0x0  # Index1
    assert sd.entry_array[0].index_2 == 0x0  # Index2
    assert sd.entry_array[0].n_opt_2 == 0x0                 #
    assert sd.entry_array[0].srv_id == 0x63  # Service ID
    assert sd.entry_array[0].inst_id == 0x13  # Instance ID
    assert sd.entry_array[0].major_ver == 0x01  # Major Version
    if (reqInit):
        assert sd.entry_array[0].ttl == 0x0                 #stop Subscribe
    else:
        assert sd.entry_array[0].ttl == 0x17                #TTL
    assert sd.entry_array[0].res == 0                       #
    assert sd.entry_array[0].cnt == 1                       #
    assert sd.entry_array[0].eventgroup_id == eventGroup  # Event Group

    if (reqInit):
        entries = 2
        entryArray.ttl = 0x17
        assert entryArray == sd.entry_array[1]
        length_of_options_array = int.from_bytes(data[(LENGTH_OF_OPTIONS_ARRAY_START_BYTE + 16):(LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 16 + 1)], 'big')
    else:
        entries = 1
        length_of_options_array = int.from_bytes(data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')

    assert sd.entry_array[0].n_opt_1 == 0x1                 #
    # Length of options array (the single instance's options info)
    assert length_of_options_array == 12
    #assert sd.option_array[0].length == 9
    assert sd.option_array[0].type == 0x04  # IPv4
    if ip == network_settings.multiple_machines.APP_FUSION_IP1:
        assert sd.option_array[0].addr == network_settings.multiple_machines.APP_FUSION_IP1
    else:
        assert sd.option_array[0].addr == network_settings.multiple_machines.APP_FUSION_IP2
    return session_id

def verify_unsubscribe_unicast(data, eventGroup, settings, session_id):
    """
    Verify offer.
    """
    someip = SOMEIP(data[0:len(SOMEIP())])
    sd = SD(data[len(SOMEIP()):len(data)])
    LENGTH_OF_ENTRIES_ARRAY_START_BYTE = 20
    LENGTH_OF_ENTRIES_ARRAY_END_BYTE = 23
    LENGTH_OF_OPTIONS_ARRAY_START_BYTE = 40
    LENGTH_OF_OPTIONS_ARRAY_END_BYTE = 43
    assert someip.srv_id == 0xffff
    assert someip.event_id == 0x0100
    assert someip.client_id == 0x0000
    assert someip.session_id == session_id
    session_id += 1
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type == 0x02
    assert someip.retcode == 0x00
    length_of_entries_array = int.from_bytes(
        data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    # Length of entries array (a single instance discovered)
    assert length_of_entries_array == 16
    assert sd.flags == 0xc0  # Reboot, Unicast flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    assert sd.entry_array[0].type == 0x06  # Subscribe
    assert sd.entry_array[0].index_1 == 0x0  # Index1
    assert sd.entry_array[0].index_2 == 0x0  # Index2                #
    assert sd.entry_array[0].n_opt_2 == 0x0                 #
    assert sd.entry_array[0].srv_id == 0x63  # Service ID
    assert sd.entry_array[0].inst_id == 0x13  # Instance ID
    assert sd.entry_array[0].major_ver == 0x01  # Major Version
    assert sd.entry_array[0].ttl == 0  # TTL
    assert sd.entry_array[0].res == 0                       #
    assert sd.entry_array[0].cnt == 1                       #
    assert sd.entry_array[0].eventgroup_id == eventGroup  # Event Group

    length_of_options_array = int.from_bytes(
        data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')

    # Length of options array (the single instance's options info)
    assert length_of_options_array == 12
    assert sd.option_array[0].type == 0x04  # IPv4
    assert sd.entry_array[0].n_opt_1 == 0x1                 #
    assert sd.option_array[0].addr == network_settings.multiple_machines.APP_FUSION_IP1
    assert sd.option_array[0].l4_proto == 17  # UDP
    assert sd.option_array[0].port == network_settings.multiple_machines.UDP_FUSION_PORT

    return session_id

def send_message(data, settings, dst_ip, sock=None):
    assert (sock is not None)   # UDP requires an explicit socket
    settings.next_someip_id += 1
    message = bytes(data)
    if dst_ip == '11':
        sock.sendto(message,(network_settings.multiple_machines.APP_FUSION_IP1, network_settings.multiple_machines.UDP_FUSION_PORT))
    else:
        sock.sendto(message,(network_settings.multiple_machines.APP_FUSION_IP2, network_settings.multiple_machines.UDP_FUSION_PORT))


# ------------------------------------------------------------------------------
#                                 Tests
# ------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00600,PRS_SOMEIPSD_00601,PRS_SOMEIPSD_00603,PRS_SOMEIPSD_00267,PRS_SOMEIPSD_00268,PRS_SOMEIPSD_00156,PRS_SOMEIPSD_00161,PRS_SOMEIPSD_00162,PRS_SOMEIPSD_00163,PRS_SOMEIPSD_00164,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, control_channel: serv_sock_utils.ServSock, control_channel1: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    print('WAITING CONTROL CHANNEL')
    assert control_channel.get_message(1) == TestCommand.START
    assert control_channel1.get_message(1) == TestCommand.START

    control_channel.send_message(TestCommand.FIND_SERVICE)
    control_channel1.send_message(TestCommand.FIND_SERVICE)
    assert control_channel.get_message(1, 1) == TestCommand.FIND_SERVICE
    assert control_channel1.get_message(1, 1) == TestCommand.FIND_SERVICE

    test_step = 'Receive multicast message (Find Service)'
    print(test_step)
    datas = []
    for i in range(8):
        datas.append(utils.get_sd(multicast_sd_sock))
    verified12: bool = False
    verified11: bool = False
    for data in datas:
        m_sd = SD(data[len(SOMEIP()):len(data)])
        if m_sd.entry_array[0].ttl == 11 and not verified11:
            settings.session_id_sd_multicast_receive_11 = utils.verify_find(data, ttl=11, session_id = settings.session_id_sd_multicast_receive_11)
            verified11 = True
        else:
            if not verified12:
                settings.session_id_sd_multicast_receive_12 = utils.verify_find(data, ttl=12, session_id = settings.session_id_sd_multicast_receive_12)
                verified12 = True

    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER
    assert control_channel1.get_message(1, 1) == TestCommand.RECEIVED_OFFER

    settings.session_id_sd_multicast_send_11 += 1
    settings.session_id_sd_multicast_send_12 += 1


@order(2)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe_from_11_and_12(unicast_sd_sock, control_channel: serv_sock_utils.ServSock, control_channel1):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    control_channel.send_message(TestCommand.SUBSCRIBE)
    control_channel1.send_message(TestCommand.SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SUBSCRIBE
    assert control_channel1.get_message(1, 1) == TestCommand.SUBSCRIBE
    expected_event_groups = {0x01, 0x02, 0x04}
    received_event_groups_11 = set()
    received_event_groups_12 = set()
    while (received_event_groups_11 != expected_event_groups) or (received_event_groups_12 != expected_event_groups):
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        sd = SD(data[len(SOMEIP()):len(data)])
        if sd.option_array[0].addr == network_settings.multiple_machines.APP_FUSION_IP2:
            event_group = utils.get_event_group(data)
            received_event_groups_12.add(event_group)
            settings.session_id_sd_unicast_receive_12 = verify_subscribe(data, event_group, settings,
                             session_id=settings.session_id_sd_unicast_receive_12, ip=network_settings.multiple_machines.APP_FUSION_IP2)
            utils.send_subscribeAck(
                event_group, settings, unicast_sd_sock, dst_ip=network_settings.multiple_machines.APP_FUSION_IP2, ttl=0)
            settings.session_id_sd_unicast_send_12 += 1
        elif sd.option_array[0].addr == network_settings.multiple_machines.APP_FUSION_IP1:
            event_group = utils.get_event_group(data)
            received_event_groups_11.add(event_group)
            test_step = f'Verify an Eventgroup Entry Type: Subscribe message for eventgroup {hex(event_group)}'
            # check other fields except event group here:
            settings.session_id_sd_unicast_receive_11 = verify_subscribe(data, event_group, settings,
                             session_id=settings.session_id_sd_unicast_receive_11, ip=network_settings.multiple_machines.APP_FUSION_IP1)
            test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
            utils.send_subscribeAck(
                event_group, settings, unicast_sd_sock, dst_ip=network_settings.multiple_machines.APP_FUSION_IP1)
            settings.session_id_sd_unicast_send_11 += 1
    # subs for all events received
    assert expected_event_groups == received_event_groups_11
    start: float = time.monotonic()
    now: float = time.monotonic()
    poll_wait_time: float = 2
    test_step = 'Allow the client to process subscribe ACKs'
    control_channel1.send_message(TestCommand.VERIFY_SUBSCRIBED)
    msg = control_channel1.get_message(1, 0.1)
    while msg == TestCommand.EXIT and now - start < poll_wait_time:
        control_channel1.send_message(TestCommand.VERIFY_SUBSCRIBED)
        msg = control_channel1.get_message(1, 0.1)
        now = time.monotonic()
        time.sleep(0.2)  # add sleep so that the network isn't spammed too much
    assert now - start < poll_wait_time
    assert msg == TestCommand.VERIFY_SUBSCRIBED
    test_step = 'Verify that the other client is not subscribed'
    # if the client that should have subscribed managed to, then it's clear that the second client should have also have enough time to do so
    control_channel.send_message(TestCommand.VERIFY_NOT_SUBSCRIBED)
    assert control_channel.get_message(1, 1) == TestCommand.VERIFY_NOT_SUBSCRIBED


@order(3)
@tests("SC_DSOMEIP_LIB")
def test_send_notification(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock, control_channel1):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Send event 0x01 notification to fusion1'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00,
                        0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(
        0x01, 0x00, 0, "NOTIFICATION", payload))
    send_message(data, settings, dst_ip='11', sock=unicast_udp_radar_sock)
    settings.session_id_sd_unicast_send_11 += 1
    print(f'payload scapy: {payload[-5:]}')
    assert control_channel1.get_byte_array(5, 1) == payload[-5:]

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01,
                        0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(
        0x02, 0x00, 0, "NOTIFICATION", payload))
    send_message(data, settings, dst_ip='11', sock=unicast_udp_radar_sock)
    settings.session_id_sd_unicast_send_11 += 1
    assert control_channel1.get_byte_array(1, 1) == bytearray([0xfd])

    test_step = 'Send event 0xbbc notification'
    payload = bytearray([0x0ff, 0xff])
    data = utils.create_message(utils.someip_msg_info(
        0xbbc, 0x00, 0, "NOTIFICATION", payload))
    send_message(data, settings, dst_ip='11', sock=unicast_udp_radar_sock)
    settings.session_id_sd_unicast_send_11 += 1
    assert control_channel1.get_byte_array(2, 1) == bytearray(reversed(payload))


@order(4)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,PRS_SOMEIPSD_00270,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_unsubscribe(unicast_sd_sock, control_channel, control_channel1):
    '''
    Test Design
    -----------

    Waits for unsubscribe message
    '''
    control_channel1.send_message(TestCommand.UNSUBSCRIBE) # only this machine is actually subscribed
    assert control_channel1.get_message(1, 1) == TestCommand.UNSUBSCRIBE
    test_step = 'Receive UnSubscribe'
    print(test_step)
    expected_event_groups = {0x01, 0x02, 0x04}
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        m_sd = SD(data[len(SOMEIP()):len(data)])
        while m_sd.entry_array[0].ttl != 0:
            data = utils.get_sd(unicast_sd_sock)
            m_sd = SD(data[len(SOMEIP()):len(data)])
        test_step = 'Verify UnSubscribe message'
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_event_groups.add(event_group)
        # check other fields here:
        settings.session_id_sd_unicast_receive_11 = verify_unsubscribe_unicast(data, event_group, settings,
                           session_id=settings.session_id_sd_unicast_receive_11)
    assert received_event_groups == expected_event_groups  # all event subs received
    test_step = 'Wait for client to confirm subscriptions are removed and send the "stop" message.'
