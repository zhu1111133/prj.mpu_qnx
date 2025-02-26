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
TestServer
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.

import os
import sys
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from enum import Enum
from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_BigMessage_TCP_server():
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
    session_id = 1

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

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

@pytest.fixture(name="unicast_tcp_radar_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="radar_connection", scope="module")
def fixture_radar_connection(unicast_tcp_radar_sock, control_channel):
    unicast_tcp_radar_sock.listen(2)
    #send 2 subscribes in order to establish the connection
    control_channel.send_message(TestCommand.SUBSCRIBE_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SUBSCRIBE_BRAKE_EVENT
    control_channel.send_message(TestCommand.SUBSCRIBE_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SUBSCRIBE_UPDATE_RATE
    unicast_tcp_radar_sock.settimeout(20)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection

@pytest.fixture(name="find_service", scope="module", autouse=True)
def fixture_find_service(multicast_sd_sock, control_channel):
    # Waits for Find Service and then sends Offer Service
    msg = control_channel.get_message(1)
    if msg != TestCommand.START_TEST:
        pytest.fail('fusion failed to initialize')
    data = utils.get_sd(multicast_sd_sock)
    utils.verify_find(data, ttl = 700)
    utils.send_offerservice(utils.protocol_type.TCP, settings, sock = multicast_sd_sock, ttl = 700)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 30) == TestCommand.SEND_FIND
    yield

@pytest.fixture(name="setup_connection", scope="module", autouse=True)
def fixture_setup_connection(radar_connection):
    test_step = 'Verify that TCP connection can be accepted'
    print(test_step)

class TestCommand(str, Enum):
    START_TEST           =              'S'
    SUBSCRIBE_BRAKE_EVENT    =          '1',
    SUBSCRIBE_UPDATE_RATE    =          '2',
    SEND_METHOD_ADJUST_2 =              '3'
    SEND_FIND            =              '4'
    UPDATE_RATE_RESPONSE_OK  =          '5'
    BRAKE_RESPONSE_OK =                 '6'
    EXIT                 =              'E'

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB,CONSTR_3352")
def test_request_adjust2_method_call(unicast_sd_sock, radar_connection, control_channel, find_service, setup_connection):
    '''
    Test Design
    -----------

    Wait for request for the Adjust2 method call and send the correct response (1020 bytes).
    Confirm received message using TCP protocol is not split when the message length is larger than the MaximumSegmentLengthRequest (400).

    Test Config
    -----------

    <MAXIMUM-SEGMENT-LENGTH-REQUEST>400</MAXIMUM-SEGMENT-LENGTH-REQUEST>
    '''
    # Call Adjust2 Method
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST_2)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHOD_ADJUST_2

    m_id = 0x0fbe # Adjust2 Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00

    test_step = 'Receive Request message (Adjust2 Method Call)'
    r = utils.get_message(radar_connection, utils.protocol_type.TCP)
    
    test_step = 'Verify Request TCP message matches expected value'
    if r is not None:
        payload = bytearray([0x00, 0x00, 0x03, 0xf8,
                            0x10, 0x20, 0x30, 0x40,
                            0x11, 0x21, 0x31, 0x41,
                            0x12, 0x22, 0x32, 0x42,
                            0x00, 0x00, 0x03, 0xe8])

        for i in range(1000):
            payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))

        test_step = 'Send Response TCP message back'
        first_payload_response = bytearray([0x01]) + payload
        data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x80, payload))
        utils.send_message(data, utils.protocol_type.TCP, settings, sock = radar_connection)
    else:
        pytest.fail("Verify request failed due to missing or incomplete received TCP message")
