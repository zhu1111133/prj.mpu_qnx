# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
TestFusion
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.

from enum import Enum
import os
import sys
import socket
import struct
import pytest

# Common network settings for radar/fusion
import network_settings
from lib.marks import rqm_id, tests
from utils import utils, serv_sock_utils, sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_StopOfferService_fusion():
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

    protocol_type = utils.protocol_type.UDP


@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    control_channel = serv_sock_utils.ServSock("192.168.111.10", 31339)
    yield control_channel
    del control_channel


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


@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock


@pytest.fixture(name="radar_connection", scope="module")
def fixture_radar_connection(unicast_tcp_radar_sock):
    unicast_tcp_radar_sock.listen(2)
    old_timeout = unicast_tcp_radar_sock.gettimeout()
    unicast_tcp_radar_sock.settimeout(10)
    connection, _ = unicast_tcp_radar_sock.accept()
    unicast_tcp_radar_sock.settimeout(old_timeout)
    yield connection


class TestState(str, Enum):
    SUBSCRIBING_TO_EVENTS         = '0'
    SUBSCRIBED_TO_EVENTS          = '1'
    RECEIVING_EVENTS              = '2'
    SEND_GET_SET_AFTER_STOPOFFER  = '3'
    SEND_GET_SET_AFTER_OFFER      = '4'
    SEND_GET_SET_AFTER_TTL_EXPIRE = '5'
    WAIT_FOR_FINISHING            = '6'


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(radar_connection, unicast_sd_sock):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted before receiving subscribe request'
    print(test_step)


@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462")
def test_subscribe(unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    test_step = 'Wait for subscribe messages and send ACKs'
    print(test_step)
    expected_event_groups = {0x01: utils.protocol_type.UDP,
                             0x02: utils.protocol_type.TCP,
                             0x03: utils.protocol_type.TCP,
                             0x04: utils.protocol_type.UDP}
    print(repr(unicast_sd_sock))
    utils.verify_subscribe_eventgroups(
        unicast_sd_sock, expected_event_groups, settings, unsubscribe=False)
    msg = control_channel.get_message()
    assert TestState(msg) == TestState.SUBSCRIBED_TO_EVENTS


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909")
def test_send_notification(unicast_udp_radar_sock, radar_connection, control_channel):
    '''
    Test Design
    -----------

    Sends notification on TCP and UDP for the subscribed events and fields
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    test_step = 'Send event 0xbbc notification'
    payload = bytearray([0x0ff, 0xff])
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    test_step = 'Send event 0xbb8 notification'
    payload = bytearray([0x00, 0x00, 0x03, 0xe8])
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    control_channel.send_message(TestState.RECEIVING_EVENTS)


@order(5)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_stopofferservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Send StopOfferService
    '''
    test_step = 'Send StopOffer Service'
    msg = control_channel.get_message()
    assert TestState(msg) == TestState.RECEIVING_EVENTS
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock, 0)


@order(6)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00108")
def test_requestresponse_update_rate_after_receiving_stopoffer(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Verify that a client does not send a request after receiving StopOfferService.
    '''
    test_step = 'Do not receive Request message (UpdateRateField Get)'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 2)

    test_step = 'Do not receive Request message (UpdateRateField Set)'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 2)


@order(7)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_offerservice(multicast_sd_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Sends Offer Service
    '''
    test_step = 'Send Offer Service'
    msg = control_channel.get_message()
    assert TestState(msg) == TestState.SEND_GET_SET_AFTER_OFFER
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, 10)


@order(8)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00108")
def test_requestresponse_update_rate(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests of UpdateRate Field Get and Set, then sends the correct responses.
    '''
    test_step = 'Reset SessionID for requests'
    settings.session_id = 1

    test_step = 'Receive Request message (UpdateRateField Get)'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    test_step = 'Receive Request message (UpdateRateField Set)'
    m_id = 0x0bba # UpdateRate Field Set
    payload = bytearray([0x00, 0x00, 0x00, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)


@order(9)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00108")
def test_requestresponse_update_rate_after_ttl_expire(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Verify that a client does not send a request after TTL of OfferService expires.
    '''
    test_step = 'Wait for TTL of OfferService to expire'
    time.sleep(15)
    control_channel.send_message(TestState.SEND_GET_SET_AFTER_TTL_EXPIRE)

    test_step = 'Receive Request message (UpdateRateField Get)'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 2)

    test_step = 'Receive Request message (UpdateRateField Set)'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 2)