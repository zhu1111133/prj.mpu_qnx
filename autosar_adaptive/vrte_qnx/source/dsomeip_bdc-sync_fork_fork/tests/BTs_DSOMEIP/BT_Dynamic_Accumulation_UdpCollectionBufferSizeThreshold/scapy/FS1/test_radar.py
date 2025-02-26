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
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import socket
import struct
import pytest
from enum import Enum

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Accumulation_udpCollectionBufferSizeThreshold_client():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
    SEND_NOTIFICATIONS = '2'
    PROCESS_METHOD_ADJUST = '3'
    EXIT = 'E'

class settings:
    """
    Settings class.
    """
    
    # Set direction of messages send
    msg_source = utils.source.FUSION
    """
    IP Identification field for SD messages
    """
    next_sd_id = 1
    """
    IP Identification field for request/response messages
    """
    next_someip_id = 0xa000

    """
    SOMEIP session id
    """
    session_id = 2
    sd_session_id = 0
    event2Counter = 0xFF
    event1Counter = 1


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_fusion_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB,SWS_CM_10387__SOMEIP,SWS_CM_10388__SOMEIP,SWS_CM_10389__SOMEIP,PRS_SOMEIP_00141,TPS_MANI_03157,TPS_MANI_03158__SOMEIP_00001,TPS_MANI_03159__SOMEIP_00001")
def test_verify_accumulation(multicast_sd_sock, unicast_sd_sock, unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Verify the accumulation with udpCollectionBufferSizeThreshold.

    The accumulated messages are in the order of method (response), event, field notification, field (response), method (response).

    The configuration is as follows:

    udpCollectionBufferSizeThreshold:129

    +----------------------+----------------------+----------------------------+
    |                      | udpCollectionTrigger | udpCollectionBufferTimeout |
    +----------------------+----------------------+----------------------------+
    | Method(Response)     | never                | 60                         |
    +----------------------+----------------------+----------------------------+
    | Event                | never                | 60                         |
    +----------------------+----------------------+----------------------------+
    | Field Notifier       | never                | 60                         |
    +----------------------+----------------------+----------------------------+
    | Field(Response)      | never                | 60                         |
    +----------------------+----------------------+----------------------------+

    '''

    test_step = 'Wait for the offer service from the radar to arrive.'
    control_channel.send_message(TestCommand.SEND_OFFER)
    command = control_channel.get_message()
    assert TestCommand(command) == TestCommand.SEND_OFFER

    data = utils.get_sd(multicast_sd_sock)
    utils.verify_offer(data, utils.protocol_type.UDP)

    test_step = 'Send Subscribe eventgroup 0x01,0x03 and verify Subscribe Ack.'
    event_groups = [0x01,0x03]
    for event_group in event_groups:
        utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)
    for event_group in event_groups:
        data = utils.get_sd(unicast_sd_sock)
        utils.verify_subscribeAck(data, event_group, settings)

    test_step = 'Send Request for Adjust Method Call.'
    m_id = 0x0fa0 # Adjust Method Id
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)

    command = control_channel.get_message()
    assert TestCommand(command) == TestCommand.PROCESS_METHOD_ADJUST

    time.sleep(0.1) #Wait to make sure adjust_method_call is ready

    control_channel.send_message(TestCommand.SEND_NOTIFICATIONS)
    command = control_channel.get_message()
    assert TestCommand(command) == TestCommand.SEND_NOTIFICATIONS

    test_step = 'Send Request for UpdateRate Get.'
    m_id = 0x0bb9 # UpdateRate Field Get Id
    c_id = 0xb00
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Send Request for Adjust Method Call, its response exceeds udpCollectionBufferSizeThreshold as a trigger.'
    m_id = 0x0fa0 # Adjust Method Id
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x43,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)

    command = control_channel.get_message()
    assert TestCommand(command) == TestCommand.PROCESS_METHOD_ADJUST

    test_step = 'Receive and verify the accumulated data.'
    verify_data_1 = bytearray([
            0x01,                   # Payload
            0x00, 0x00, 0x00, 0x10, # Length Field
            0x10, 0x20, 0x30, 0x40, # Payload
            0x11, 0x21, 0x31, 0x41, # Payload
            0x12, 0x22, 0x32, 0x42, # Payload
            0x00, 0x00, 0x00, 0x00  # Payload
    ])

    verify_data_2 = bytearray([
            0x00, 0x00, 0x00, 0x0b, # Length Field
            0x01,                   # Payload
            0x00, 0x00, 0x00, 0x06, # Length Field
            0x10, 0x20, 0x30, 0x40, # Payload
            0x00, 0x01              # Payload
    ])

    verify_data_3 = bytearray([
            0x00, 0x00, 0x0b, 0xb8  # Payload
    ])

    verify_data_4 = bytearray([
            0x00, 0x11, 0x22, 0x33  # Payload
    ])

    verify_data_5 = bytearray([
            0x00, 0x00, 0x00, 0x00  # Payload
    ])

    verify_data_6 = bytearray([
            0x01,                   # Payload
            0x00, 0x00, 0x00, 0x10, # Length Field
            0x10, 0x20, 0x30, 0x40, # Payload
            0x11, 0x21, 0x31, 0x41, # Payload
            0x12, 0x22, 0x32, 0x43, # Payload
            0x00, 0x00, 0x00, 0x00  # Payload
    ])

    unicast_udp_fusion_sock.settimeout(30)
    accumulation = unicast_udp_fusion_sock.recv(network_settings.MAX_UDP_SIZE)
    
    m_id = 0x0bb8 # Initial_event
    c_id = 0x0000
    session_id = 0x0006
    message_type = 0x02
    data = accumulation[0:20]
    r = utils.convert_message(data)
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, message_type, verify_data_5))

    m_id = 0x0fa0 # Adjust Method Id
    c_id = 0x0b00
    session_id = 0x0004
    message_type = 0x80
    data = accumulation[20:57]
    r = utils.convert_message(data)
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, message_type, verify_data_1))

    m_id = 0x0001 # brake Event Id
    c_id = 0x0000
    session_id = 0x0005
    message_type = 0x02
    data = accumulation[57:88]
    r = utils.convert_message(data)
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, message_type, verify_data_2))

    m_id = 0x0bb8 # UpdateRate Field Notifier Id
    c_id = 0x0000
    session_id = 0x0006
    message_type = 0x02
    data = accumulation[88:108]
    r = utils.convert_message(data)
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, message_type, verify_data_3))

    m_id = 0x0bb9 # UpdateRate Field Get Id
    c_id = 0x0b00
    session_id = 0x0005
    message_type = 0x80
    data = accumulation[108:128]
    r = utils.convert_message(data)
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, message_type, verify_data_4))

    '''
    When sending a new message, when the total size with the accumulated message exceeds udp_collection_buffer_size_threshold,
    the accumulated message is sent, the new message is accumulated in the buffer and waits until the next trigger.

    Accumulated message will send when udpCollectionBufferTimeout, Because timeout is next trigger of send accumlated message.
    '''
    unicast_udp_fusion_sock.settimeout(4)
    accumulation2 = unicast_udp_fusion_sock.recv(network_settings.MAX_UDP_SIZE)

    m_id = 0x0fa0 # Adjust Method Id
    c_id = 0x0b00
    session_id = 0x0006
    message_type = 0x80
    data = accumulation2[0:37]
    r = utils.convert_message(data)
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, message_type, verify_data_6))
