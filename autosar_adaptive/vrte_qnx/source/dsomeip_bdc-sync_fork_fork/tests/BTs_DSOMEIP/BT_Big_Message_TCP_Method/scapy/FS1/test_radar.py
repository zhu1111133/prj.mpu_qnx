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
class someip_dynamic_BigMessage_TCP_client():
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
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

@pytest.fixture(name="offer_service", scope="module", autouse=True)
def fixture_offer_service(multicast_sd_sock, unicast_tcp_fusion_sock, control_channel):
    # Wait for the arrival of the offer service from radar.
    control_channel.send_message(TestCommand.SEND_OFFER)
    data = utils.get_sd(multicast_sd_sock)
    utils.verify_offer(data, utils.protocol_type.TCP)
    assert control_channel.get_message(1, 3) == TestCommand.SEND_OFFER
    yield

@pytest.fixture(name="setup_connection", scope="module", autouse=True)
def fixture_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)

class TestCommand(str, Enum):
    SEND_OFFER               = '0'
    SEND_UPDATE_RATE         = '1'
    SEND_REAR_OBJECT         = '2'
    SEND_BRAKE_EVENT         = '3'
    EXIT                     = 'E'

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB,CONSTR_3352")
def test_response_adjust_method_call(unicast_tcp_fusion_sock, control_channel, offer_service, setup_connection):
    '''
    Test Design
    -----------

    Send request message for the Adjust method call and wait for the correct response message (2069 bytes).
    Confirm received response back message using TCP protocol is not split when the message length is larger than the MaximumSegmentLengthResponse (1392).

    Test Config
    -----------

    <MAXIMUM-SEGMENT-LENGTH-RESPONSE>1392</MAXIMUM-SEGMENT-LENGTH-RESPONSE>
    '''
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00

    payload = bytearray([0x00,0x00,0x00,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x00,0x00])

    test_step = 'Verify the message is not split when received a message larger than MaximumSegmentLengthRequest.'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, sock=unicast_tcp_fusion_sock)
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, timeout = 2)

    test_step = 'Verify the received payload matches expected value'
    if r is not None:
        r_payload = bytearray([0x01, 0x00, 0x00, 0x08, 0x10,
                              0x10, 0x20, 0x30, 0x40,
                              0x11, 0x21, 0x31, 0x41,
                              0x12, 0x22, 0x32, 0x42,
                              0x00, 0x00, 0x08, 0x00])
        for i in range(2048):
            r_payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, r_payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TCP message")
