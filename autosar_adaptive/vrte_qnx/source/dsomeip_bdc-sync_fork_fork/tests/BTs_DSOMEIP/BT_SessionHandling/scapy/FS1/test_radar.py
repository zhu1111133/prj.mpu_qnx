# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.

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
from time import sleep
import pytest

# Common network settings for radar/fusion
sys.path.append(os.path.dirname(os.path.dirname(__file__)))
import network_settings

sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__)))))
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
class someip_session_handling_client():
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

class TestCommand(str, Enum):
    START                      = 'S'
    SEND_PAYLOAD               = '1'
    SEND_OFFER                 = '2'
    EXIT                       = 'E'


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock


@pytest.fixture(name="unicast_udp_fusion_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address, None)
    yield sock.socket
    del sock
    
@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31337)
    assert s.get_message(1, 1) == TestCommand.START
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_receive_offerservice(control_channel, multicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver = 3, minor_ver = 2)


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00739")
def test_send_requests_for_CalculateStringSize_method_call_expect_response(control_channel, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for CalculateStringSize Method Call and waits for Response.
    '''
    test_step = 'Send Request for CalculateStringSize Method Call'
    print(test_step)
    m_id = 0x0fb4 # CalculateStringSize Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload), iface_ver = 3)

    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Receive Response back for the Request'
    print(test_step)
    
    control_channel.send_message(TestCommand.SEND_PAYLOAD)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PAYLOAD
    
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)

    test_step = 'Verify Response message for the Request'
    print(test_step)
    payload = bytearray([0x00, 0x00, 0x00, 0x01])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x80, payload), iface_ver = 3)


@order(3)
def test_send_subscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    print("\nSends Subscribe to Event Groups, waits for Subscribe ACK")
    event_group = 0x07
    test_step = 'Send Subscribe eventgroup 0x07'
    utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, major_ver=0x03, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x07'
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])

    test_step = 'Verify Subscribe Ack eventgroup 0x07'
    utils.verify_subscribeAck(data, event_group, settings, major_ver=0x03)


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00935,TPS_MANI_03235__SOMEIP_00001")
def test_notify(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for event notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x07'
    print(test_step)
    
    control_channel.send_message(TestCommand.SEND_PAYLOAD)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PAYLOAD
    
    data = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)

    event = 0x03
    payload = bytearray([
        0x00, 0x00, 0x00, 0x28,    # Length Field of Array
        0x00, 0x00, 0x00, 0x01,    # Array[0]
        0x00, 0x00, 0x00, 0x02,    # Array[1]
        0x00, 0x00, 0x00, 0x03,    # Array[2]
        0x00, 0x00, 0x00, 0x04,    # Array[3]
        0x00, 0x00, 0x00, 0x05,    # Array[4]
        0x00, 0x00, 0x00, 0x06,    # Array[5]
        0x00, 0x00, 0x00, 0x07,    # Array[6]
        0x00, 0x00, 0x00, 0x08,    # Array[7]
        0x00, 0x00, 0x00, 0x09,    # Array[8]
        0x00, 0x00, 0x00, 0x0a,    # Array[9]
    ])

    # Verify Notifications received
    test_step = 'Verify Notification message 0x03'
    print(test_step)
    utils.verify_message(data, utils.someip_msg_info(event, 0x00, 0, 0x02, payload), iface_ver = 3)
    assert data.session_id == 0
