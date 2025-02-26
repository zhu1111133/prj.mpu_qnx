########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import pytest
import time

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
class someip_dynamic_RR_2TP_UDP_FF_client():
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
    SEND_UPDATE_RATE           = '1'
    SEND_FRONT_OBJECT_DISTANCE = '2'
    SEND_OFFER                 = '3'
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
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock, unicast_udp_fusion_sock, control_channel):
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
    utils.verify_offer(data, utils.protocol_type.UDP)


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00741,PRS_SOMEIP_00746,PRS_SOMEIP_00744")
def test_requestresponse_adjust_method_call(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses. Use of 2 consecutive long TP messages.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload1 = bytearray([0x00,0x00,0x40,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x40,0x00])

    for i in range(16384):
        payload1.append(0xFF)

    data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload1))
    session_ID1 = settings.session_id
    utils.send_message(data1, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    #send complete second TP message
    payload2 = bytearray([0x00,0x00,0x40,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x40,0x00])

    for i in range(16384):
        payload2.append(0x00)

    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload2))
    session_ID2 = settings.session_id
    utils.send_message(data2, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Receive Response back'
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    r1 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message'
    if r1 is not None:
        payload_r1 = bytearray([0x01, 0x00, 0x00, 0xC0, 0x10,
                            0x10, 0x20, 0x30, 0x40,
                            0x11, 0x21, 0x31, 0x41,
                            0x12, 0x22, 0x32, 0x42,
                            0x00, 0x00, 0xC0, 0x00])

        for i in range(16384):
            payload_r1.append(0xFF)
        for i in range(32768):
            payload_r1.append(i % 0x100)

        utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, session_ID1, 0xa0, payload_r1))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")

    test_step = 'Receive Response back second'
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    
    r2 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify second Response TP message'
    if r2 is not None:
        payload_r2 = bytearray([0x01, 0x00, 0x00, 0xC0, 0x10,
                            0x10, 0x20, 0x30, 0x40,
                            0x11, 0x21, 0x31, 0x41,
                            0x12, 0x22, 0x32, 0x42,
                            0x00, 0x00, 0xC0, 0x00])

        for i in range(16384):
            payload_r2.append(0x00)
        for i in range(32768):
            payload_r2.append(i % 0x100)

        utils.verify_message(r2, utils.someip_msg_info(m_id, c_id, session_ID2, 0xa0, payload_r2))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")
