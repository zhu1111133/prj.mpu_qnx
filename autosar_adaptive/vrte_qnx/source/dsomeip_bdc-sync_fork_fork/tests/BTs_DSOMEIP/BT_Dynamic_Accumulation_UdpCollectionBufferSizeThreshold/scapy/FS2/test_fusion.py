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
class someip_dynamic_Accumulation_udpCollectionBufferSizeThreshold_server():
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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00140,PRS_SOMEIP_00141,PRS_SOMEIP_00142,PRS_SOMEIP_00535,SWS_CM_10390__SOMEIP,TPS_MANI_03159__SOMEIP_00001")
def test_verify_accumulation(multicast_sd_sock, unicast_sd_sock, unicast_udp_radar_sock):
    '''
    Test Design
    -----------
    Verify the accumulation with udpCollectionBufferSizeThreshold.
    And Verify that the client can receive multiple accumulated messages.

    The accumulated messages of request are in the order of Method(0x0fa0), Field(0x0bbe), Field(0x0bb9).
    Client requests Field(0x0bb9), and then begins sending the message by the trigger of udpCollectionBufferSizeThreshold.

    The accumulated messages of response are in the order of Method(0x0fa0), Event(0x0001), Field(0x0bb8), Field(0x0bbe), Field(0x0bb9).

    The configuration is as follows:

    udpCollectionBufferSizeThreshold:68

    +--------------------------+----------------------+----------------------------+---------------+
    |                          | udpCollectionTrigger | udpCollectionBufferTimeout | message size  |
    +--------------------------+----------------------+----------------------------+---------------+
    | Method Request(0x0fa0)   | never                | 60                         | 36 Byte       |
    +--------------------------+----------------------+----------------------------+---------------+
    | Field Request(0x0bbe)    | never                | 60                         | 16 Byte       |
    +--------------------------+----------------------+----------------------------+---------------+
    | Field Request(0x0bb9)    | never                | 60                         | 16 Byte       |
    +--------------------------+----------------------+----------------------------+---------------+

    +--------------------------+----------------------+----------------------------+
    |                          | udpCollectionTrigger | udpCollectionBufferTimeout |
    +--------------------------+----------------------+----------------------------+
    | Method Response(0x0fa0)  | never                | 60                         |
    +--------------------------+----------------------+----------------------------+
    | Event(0x0001)            | never                | 60                         |
    +--------------------------+----------------------+----------------------------+
    | Field Notifier(0x0bb8)   | never                | 60                         |
    +--------------------------+----------------------+----------------------------+
    | Field Response(0x0bbe)   | never                | 60                         |
    +--------------------------+----------------------+----------------------------+
    | Field Response(0x0bb9)   | never                | 60                         |
    +--------------------------+----------------------+----------------------------+
    '''
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)

    expected_event_groups = {0x01, 0x03}
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        received_event_groups.add(event_group)
        test_step = 'Verify an Eventgroup Entry Type: Subscribe message for eventgroup '+hex(event_group)
        # Check other fields except event group here:
        utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert received_event_groups == expected_event_groups # Subscribe for all events received

    test_step = 'Receive Request accumulated message (Adjust Method Call, RearObjectDistance Get, UpdateRate Get)'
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

    payload6 = bytearray([0x00, 0x00, 0x00, 0x56,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x46])

    for i in range(70):
        payload6.append(0x10)

    m_id = 0x0fa0 # Adjust Method Call
    c_id = 0x0b00
    session_id = 0x0004
    test_step = 'Receive Request message (Adjust Method Call)'
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message(Adjust Method Call)'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, 0x00, payload6))

    # Create method(0x0fa0) response
    m_id = 0x0fa0 # Adjust Method Call
    c_id = 0x0b00
    session_id = 0x0001
    first_payload_response = bytearray([0x01]) + payload
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", first_payload_response))

    # Create event(0x0001) notification
    payload2 = bytearray([0x00, 0x00, 0x00, 0x0b, 0x01, 0x00, 0x00, 0x00, 0x06, 0x10, 0x20, 0x30, 0x40, 0x00, 0x01])
    data2 = utils.create_message(utils.someip_msg_info(0x0001, 0x00, 1, "NOTIFICATION", payload2))

    # Create event(0x0bb8) notification
    payload3 = bytearray([0x00, 0x00, 0x03, 0xe8])
    data3 = utils.create_message(utils.someip_msg_info(0x0bb8, 0x00, 2, "NOTIFICATION", payload3))

    # Create method(0x0bbe) response
    m_id = 0x0bbe # RearObjectDistance Field Get
    c_id = 0x0b00
    session_id = 0x0002
    payload4 = bytearray([0x11, 0x00])
    data4 = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", payload4))

    # Create method(0x0bb9) response
    m_id = 0x0bb9 # UpdateRate Field Get
    c_id = 0x0b00
    session_id = 0x0003
    payload5 = bytearray([0x33, 0x22, 0x11, 0x00])
    data5 = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", payload5))

    test_step = 'Send the accumulated messages (0x0fa0, 0x0001, 0x0bb8, 0x0bbe, 0x0bb9)'
    utils.send_message(data/data2/data3/data4/data5, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    # Create method(0x0fa0) response
    m_id = 0x0fa0 # Adjust Method Call
    c_id = 0x0b00
    session_id = 0x0004
    second_payload_response = bytearray([0x01]) + payload6
    test_step = 'Send Response message(0x0fa0)'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", second_payload_response))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    payload7 = bytearray([0x00, 0x00, 0x00, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])

    m_id = 0x0c12 # FireAndForget
    c_id = 0x0b00
    session_id = 0x0005
    test_step = 'Receive test results from client'
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify test results'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, 0x01, payload7))

    unicast_udp_radar_sock.close()
