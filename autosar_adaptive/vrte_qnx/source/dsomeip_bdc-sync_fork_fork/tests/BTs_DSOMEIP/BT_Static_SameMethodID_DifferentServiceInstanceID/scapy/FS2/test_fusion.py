# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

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
import socket
import struct
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils, sockets
from utils import serv_sock_utils
from enum import Enum

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_static_different_service_interface_id_fusion():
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

class TestCommand(str, Enum):
    START                        = 'S'
    SEND_FIND_19                 = '1'
    SEND_FIND_18                 = '2'
    CREATED_PROXY_19             = '3'
    CREATED_PROXY_18             = '4'
    SEND_UPDATE_RATE_19          = '5'
    CALL_ADJUST_18               = '6'
    ADJUST_18_RECEIVED_CORRECTLY = '7'
    CALL_ADJUST_19               = '8'
    ADJUST_19_RECEIVED_CORRECTLY = '9'
    SEND_UPDATE_RATE_18          = 'A'
    EXIT                         = 'E'


@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    assert s.get_message(1, 1) == TestCommand.START
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 10) == TestCommand.EXIT
    del s


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_update_rate(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses.
    '''
    
    control_channel.send_message(TestCommand.SEND_FIND_19)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_FIND_19 
    control_channel.send_message(TestCommand.SEND_FIND_18)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_FIND_18  
    assert control_channel.get_message(1, 1) == TestCommand.CREATED_PROXY_19 
    assert control_channel.get_message(1, 1) == TestCommand.CREATED_PROXY_18 

    test_step = 'Receive Request message (UpdateRate Get)'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00 
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE_19)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_UPDATE_RATE_19
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_rear_object_distance(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses.
    '''
    test_step = 'Receive Request message (RearObjectDistance Get)'
    m_id = 0x0bbe # RearObjectDistance Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)


@order(3)
@tests("SC_DSOMEIP_LIB,SWS_CM_10303__SOMEIP,PRS_SOMEIP_00702")
def test_requestresponse_adjust_method_call(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the correct responses.
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    control_channel.send_message(TestCommand.CALL_ADJUST_19)
    assert control_channel.get_message(1, 10) == TestCommand.CALL_ADJUST_19
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))
    payload = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 10) == TestCommand.ADJUST_19_RECEIVED_CORRECTLY

@order(4)
@tests("SC_DSOMEIP_LIB,SWS_CM_10335__SOMEIP")
def test_requestresponse_update_rate2(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses with service_id = 0x0062.
    '''
    test_step = 'Receive Request message (UpdateRate Get)'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb01
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE_18)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_UPDATE_RATE_18
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None), 0x0062)
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), srv_id = 0x0062)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

@order(5)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_rear_object_distance2(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses.
    '''
    test_step = 'Receive Request message (RearObjectDistance Get)'
    m_id = 0x0bbe # RearObjectDistance Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb01
    payload = bytearray([0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None), 0x0062)
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), srv_id = 0x0062)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)


@order(6)
@tests("SC_DSOMEIP_LIB,SWS_CM_10303__SOMEIP,PRS_SOMEIP_00702")
def test_requestresponse_adjust_method_call2(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the correct responses with service_id = 0x0062.
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb01
    control_channel.send_message(TestCommand.CALL_ADJUST_18)
    assert control_channel.get_message(1, 10) == TestCommand.CALL_ADJUST_18
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), 0x0062)
    payload = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), srv_id = 0x0062)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 10) == TestCommand.ADJUST_18_RECEIVED_CORRECTLY
    time.sleep(0.1)