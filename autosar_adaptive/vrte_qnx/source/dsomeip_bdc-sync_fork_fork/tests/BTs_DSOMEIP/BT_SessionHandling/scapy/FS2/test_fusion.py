# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.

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
import socket
from scapy.fields import RawVal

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
class someip_session_handling_server():
    pass

class settings:
    """
    Settings class.
    """
    # def __init__(self) -> None:

    """
    Setup sd socket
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
    
class TestCommand(str, Enum):
    START          = 'S'
    SEND_ADJUST    = '1'
    ADJUST_OK      = '2'
    SEND_SUBSCRIBE = '3'
    EVENT_OK       = '5'
    SEND_FIND      = '6'
    ADJUST_FAIL    = '7'
    EVENT_FAIL     = '8' 
    EXIT           = 'E'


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
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    assert s.get_message(1, 1) == TestCommand.START
    yield s
    s.send_message(TestCommand.EXIT)
    del s


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_findservice_send_offerservice(control_channel, multicast_sd_sock, unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND
    test_step = 'Verify Find Service message'
    utils.verify_find(data, major_ver = 3, minor_ver = 2)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, 80, major_ver = 3, minor_ver = 2)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00739")
def test_requestresponse_CalculateStringSize_method_call(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for 2 requests for CalculateStringSize Method Call, send response with correct Session ID and incorrect Session ID
    Incorrect Session ID shall be discarded
    '''
    test_step = 'Receive Request message (CalculateStringSize Method Call)'
    print(test_step)
    m_id = 0x0fb4 # CalculateStringSize Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    control_channel.send_message(TestCommand.SEND_ADJUST)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_ADJUST
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    print(test_step)
    payload = bytearray([0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), iface_ver = 3)
    first_payload_response = bytearray([0x00, 0x00, 0x00, 0x01])
    test_step = 'Send Response with correct Session ID'
    print(test_step)
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", first_payload_response), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.ADJUST_OK

    settings.session_id += 1
    test_step = 'Receive Request message again (CalculateStringSize Method Call)'
    print(test_step)
    control_channel.send_message(TestCommand.SEND_ADJUST)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_ADJUST
    r1 = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00])
    test_step = 'Verify Request message'
    print(test_step)
    utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), iface_ver = 3)
    second_payload_response = bytearray([0x00, 0x00, 0x00, 0x01])
    test_step = 'Send Response with incorrect Session ID'
    print(test_step)
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", second_payload_response), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    with pytest.raises(socket.timeout):
        assert control_channel.get_message(1, 1)
        pytest.fail('Response with incorrect session id not ignored')


@order(3)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe(unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    event_group = 0x07
    test_step = 'Receive Subscribe for eventgroup...'
    print(test_step)
    
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01], timeout=20)
    test_step = 'Verify an Eventgroup Entry Type: Subscribe message for eventgroup '+hex(event_group)
    utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings, major_ver=0x03)
    test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
    utils.send_subscribeAck(event_group, settings, unicast_sd_sock, major_ver=0x03)


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00935,TPS_MANI_03235__SOMEIP_00001")
def test_send_notification(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Send 2 event 0x07 notification with correct Session ID and incorrect Session ID
    Session handling is inactive so both should be accepted.
    '''
    test_step = 'Send event 0x07 notification'
    print(test_step)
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

    test_step = 'Send event message with correct Session ID'
    data = utils.create_message(utils.someip_msg_info(0x03, 0x00, 1, "NOTIFICATION", payload), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.EVENT_OK

    test_step = 'Send event message with incorrect Session ID'
    data = utils.create_message(utils.someip_msg_info(0x03, 0x00, 255, "NOTIFICATION", payload), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.EVENT_OK
