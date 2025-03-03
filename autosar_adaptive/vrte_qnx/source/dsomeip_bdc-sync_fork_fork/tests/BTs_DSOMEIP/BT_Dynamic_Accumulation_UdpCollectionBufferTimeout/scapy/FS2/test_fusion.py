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

# This acts in a similar way to radar, interacting with the fusion C++ application.

import os
import sys
import socket
import struct
import pytest
from scapy.fields import RawVal
from enum import Enum
from utils import serv_sock_utils

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Accumulation_udpCollectionBufferTimeout_server():
    pass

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
    session_id = 0


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_radar_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.10', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    msg = s.get_message()
    assert TestCommand(msg) == TestCommand.EXIT
    del s

class TestCommand(str, Enum):
    START_TEST = 'S'
    SEND_ADJUST_AND_FIELD_GETTER = '1'
    SEND_FIRE_AND_FORGET = '2'
    FIND_SERVICE = '3'
    EXIT = 'E'
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB,SWS_CM_10390__SOMEIP,TPS_MANI_03159__SOMEIP_00001")
def test_verify_accumulation(multicast_sd_sock, unicast_sd_sock, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------
    Verify the accumulation with udpCollectionBufferTimeout.

    The accumulated messages are in the order of Method(0x0fa0), Field(0x0bbe), Field(0x0bb9).
    Client requests Field(0x0bb9), and then begins sending the message by the trigger of udpCollectionBufferTimeout.

    The configuration is as follows:

    udpCollectionBufferSizeThreshold:1400

    +--------------------------+----------------------+----------------------------+
    |                          | udpCollectionTrigger | udpCollectionBufferTimeout |
    +--------------------------+----------------------+----------------------------+
    | Method Request(0x0fa0)   | never                | 36000                      |
    +--------------------------+----------------------+----------------------------+
    | Field Request(0x0bbe)    | never                | 36000                      |
    +--------------------------+----------------------+----------------------------+
    | Field Request(0x0bb9)    | never                | 0                          |
    +--------------------------+----------------------+----------------------------+
    '''
    test_step = 'Receive multicast message (Find Service)'
    msg = control_channel.get_message(1)
    if msg != TestCommand.START_TEST:
        pytest.fail('fusion failed to initialize')
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)

    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    # waiting for find service to find the proxy based on the offer above
    msg = control_channel.get_message()
    assert TestCommand(msg) == TestCommand.FIND_SERVICE

    test_step = 'Receive Request accumulated message (Adjust Method Call, RearObjectDistance Get, UpdateRate Get)'
    control_channel.send_message(TestCommand.SEND_ADJUST_AND_FIELD_GETTER)
    msg = control_channel.get_message()
    assert TestCommand(msg) == TestCommand.SEND_ADJUST_AND_FIELD_GETTER

    accumulation = utils.get_message_raw(unicast_udp_radar_sock, utils.protocol_type.UDP)

    payload = bytearray([0x00, 0x00, 0x00, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])

    m_id = 0x0fa0 # Adjust Method Call
    c_id = 0x0b00
    session_id = 0x0001
    data = accumulation[0:36]
    r = utils.convert_message(data)
    test_step = 'Verify Request message(Adjust Method Call)'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, 0x00, payload))

    m_id = 0x0bbe # RearObjectDistance Field Get
    c_id = 0x0b00
    session_id = 0x0002
    data = accumulation[36:52]
    r = utils.convert_message(data)
    test_step = 'Verify Request message(RearObjectDistance Get)'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, 0x00, None))

    m_id = 0x0bb9 # UpdateRate Field Get
    c_id = 0x0b00
    session_id = 0x0003
    data = accumulation[52:68]
    r = utils.convert_message(data)
    test_step = 'Verify Request message(UpdateRate Get)'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, 0x00, None))

    m_id = 0x0fa0 # Adjust Method Call
    c_id = 0x0b00
    session_id = 0x0001
    first_payload_response = bytearray([0x01]) + payload
    test_step = 'Send Response message back(Adjust Method Call)'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", first_payload_response))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    m_id = 0x0bbe # RearObjectDistance Field Get
    c_id = 0x0b00
    session_id = 0x0002
    payload2 = bytearray([0x11, 0x00])
    test_step = 'Send Response message back(RearObjectDistance Get)'
    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", payload2))
    utils.send_message(data2, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    m_id = 0x0bb9 # UpdateRate Field Get
    c_id = 0x0b00
    session_id = 0x0003
    payload3 = bytearray([0x33, 0x22, 0x11, 0x00])
    test_step = 'Send Response message back(UpdateRate Get)'
    data3 = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", payload3))
    utils.send_message(data3, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    control_channel.send_message(TestCommand.SEND_FIRE_AND_FORGET)
    msg = control_channel.get_message()
    assert TestCommand(msg) == TestCommand.SEND_FIRE_AND_FORGET

    payload4 = bytearray([0x00, 0x00, 0x00, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])

    m_id = 0x0c12 # FireAndForget
    c_id = 0x0b00
    session_id = 0x0004
    test_step = 'Receive test results from client'
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify test results'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, 0x01, payload4))

    unicast_udp_radar_sock.close()
