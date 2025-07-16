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
    FIND_SERVICE = '2'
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

    data = utils.get_sd(multicast_sd_sock, 10)
    test_step = 'Verify Find Service message'
    utils.verify_find(data, ttl = 12, major_ver = 1, minor_ver = 0)

    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER
    assert control_channel1.get_message(1, 1) == TestCommand.RECEIVED_OFFER

    settings.session_id_sd_multicast_send_11 += 1
    settings.session_id_sd_multicast_send_12 += 1


@order(2)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe(unicast_sd_sock, multicast_sd_sock, control_channel: serv_sock_utils.ServSock, control_channel1):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    control_channel.send_message(TestCommand.SUBSCRIBE)
    control_channel1.send_message(TestCommand.SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SUBSCRIBE
    assert control_channel1.get_message(1, 1) == TestCommand.SUBSCRIBE

    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
    utils.verify_subscribe(data, 0x01, utils.protocol_type.UDP, settings)
    utils.send_subscribeAck(0x01, settings, unicast_sd_sock, dst_ip=network_settings.multiple_machines.APP_FUSION_IP1)


@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00930")
def test_send_notification(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock, control_channel1):
    '''
    Test Design
    -----------

    Waits for requests for BrakeEvent and sends the correct responses
    '''
    test_step = 'Send event 0x01 notification to fusion1'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00,
                        0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(
        0x01, 0x00, 0, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    settings.session_id_sd_unicast_send_11 += 1
    print(f'payload scapy: {payload[-5:]}')
    assert control_channel.get_byte_array(5, 1) == payload[-5:]
    assert control_channel1.get_byte_array(5, 1) == payload[-5:]
