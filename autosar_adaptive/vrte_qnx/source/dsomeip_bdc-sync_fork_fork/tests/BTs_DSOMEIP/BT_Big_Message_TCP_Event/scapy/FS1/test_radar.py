# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
#
#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import serv_sock_utils
from utils import sockets
from enum import Enum

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_big_message_TCP_event_client():
    pass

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
    session_id = 1
    sd_session_id = 0

    """
    Setting values for test
    """

    m_id_brakeEvent = 0x0001            # brake Event Id
    c_id_brakeEvent = 0x0000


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

@pytest.fixture(name="unicast_tcp_fusion_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

@pytest.fixture(name="offer_service", scope="module", autouse=True)
def fixture_offer_service(multicast_sd_sock, control_channel):
    # Wait for the arrival of the offer service from radar.
    control_channel.send_message(TestCommand.SEND_OFFER)
    data = utils.get_sd(multicast_sd_sock)
    utils.verify_offer(data, utils.protocol_type.TCP)
    assert control_channel.get_message(1, 3) == TestCommand.SEND_OFFER
    yield

@pytest.fixture(name="setup_connection", scope="module", autouse=True)
def fixture_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)

def send_subscribe_eventgroup_0x01(unicast_sd_sock):
    # Send Subscribe eventgroup 0x01
    utils.send_subscribe(0x01, 23, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)
    # Receive Subscribe Ack eventgroup 0x01
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    # Verify Subscribe Ack eventgroup 0x01
    utils.verify_subscribeAck(data, 0x01, settings)

def verify_event_message(message, m_id, c_id):
    payload = bytearray([0x00, 0x00, 0x03, 0xed, 0x01, 0x00, 0x00, 0x03, 0xE8])
    for i in range(1000):
        payload.append(i % 0x100)
    utils.verify_message(message, utils.someip_msg_info(m_id, c_id, 0, 0x02, payload))

class TestCommand(str, Enum):
    SEND_OFFER                    = '0'
    SEND_BRAKE_EVENT              = '1'
    EXIT                          = 'E'

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB,CONSTR_3351")
def test_event_big_message_with_tcp(unicast_tcp_fusion_sock, unicast_sd_sock, control_channel, offer_service, setup_connection):
    '''
    Test Design
    -----------

    Send the brakeEvent Event (1009 bytes).
    Confirms that receive event messages using TCP protocol.
    In case of TCP protocol, message larger than the maximumSegmentLength (400) is not split.

    Test Config
    -----------

    <MAXIMUM-SEGMENT-LENGTH>400</MAXIMUM-SEGMENT-LENGTH>
    '''
    # Send Subscribe eventgroup 0x01
    send_subscribe_eventgroup_0x01(unicast_sd_sock)

    # Send request for brakeEvent Event
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)

    test_step = 'Verify that message greater than the maximumSegmentLength is received without being split when occur the brakeEvent event'
    # Get event message
    #   In case of protocol_type.TCP, first, the SOMEIP header is received,
    #   then the data length is obtained from the header,
    #   and the data corresponding to the data length is received.
    message = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)

    test_step = 'Verify that the content of the received event message is as expected'
    # Verify event message
    verify_event_message(message, settings.m_id_brakeEvent, settings.c_id_brakeEvent)

    assert control_channel.get_message(1, 2) == TestCommand.SEND_BRAKE_EVENT
