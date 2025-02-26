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
class someip_dynamic_RR_TP_UDP_FF_server():
    pass

class TestCommand(str, Enum):
    START_TEST           =              'S'
    SEND_METHODS_GETTER  =              '1'
    SEND_METHOD_ADJUST   =              '2'
    FIND_SERVICE         =              '3'
    ADJUST_RESPONSE_OK   =              '4'
    SEND_FIRE_AND_FORGET =              '5'
    EXIT                 =              'E'

class settings:
    """
    Settings class.
    """
    # def __init__(self) -> None:

    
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


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    msg = control_channel.get_message(1)
    if msg != TestCommand.START_TEST:
        pytest.fail('fusion failed to initialize')
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP, settings, sock = multicast_sd_sock)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 30) == TestCommand.FIND_SERVICE

@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00533,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_requestresponse_update_rate(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses
    '''
    test_step = 'Receive Request message (UpdateRate Get)'
    control_channel.send_message(TestCommand.SEND_METHODS_GETTER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHODS_GETTER
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, timeout = 1)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    

@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00181,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_rear_object_distance(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Receive Request message (RearObjectDistance Get)'
    m_id = 0x0bbe # RearObjectDistance Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings,  unicast_udp_radar_sock)


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00722,PRS_SOMEIP_00723,PRS_SOMEIP_00931,PRS_SOMEIP_00724,PRS_SOMEIP_00725,PRS_SOMEIP_00726,PRS_SOMEIP_00727,PRS_SOMEIP_00728,PRS_SOMEIP_00729,PRS_SOMEIP_00730,PRS_SOMEIP_00736,PRS_SOMEIP_00746,PRS_SOMEIP_00747,PRS_SOMEIP_00367,PRS_SOMEIP_00731,PRS_SOMEIP_00734,PRS_SOMEIP_00738,PRS_SOMEIP_00745,PRS_SOMEIP_00721,PRS_SOMEIP_00727,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03067,TPS_MANI_03068")
def test_requestresponse_adjust_method_call(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the correct responses. Use of long TP message.
    '''
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHOD_ADJUST
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    r = utils.get_message_raw(unicast_udp_radar_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Request TP message'
    if r is not None:
        payload = bytearray([0x00, 0x01, 0x00, 0x10,
                            0x10, 0x20, 0x30, 0x40,
                            0x11, 0x21, 0x31, 0x41,
                            0x12, 0x22, 0x32, 0x42,
                            0x00, 0x01, 0x00, 0x00])

        for i in range(65536):
            payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))
        payload = bytearray([0x01]) + payload
        test_step = 'Send Response TP message back'
        data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0xa0, payload))
        utils.send_message(data, utils.protocol_type.TP_UDP, settings, unicast_udp_radar_sock)
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")
    assert control_channel.get_message(1, 10) == TestCommand.ADJUST_RESPONSE_OK


@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00367")
def test_request_fireandforget_method_call(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Receive request for FireAndForget as (long) TP message.
    '''
    control_channel.send_message(TestCommand.SEND_FIRE_AND_FORGET)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIRE_AND_FORGET
    test_step = 'Receive Request message (FireAndForget Method Call)'
    m_id = 0x0c12 # FireAndForget Method Call
    c_id = 0xb00
    r = utils.get_message_raw(unicast_udp_radar_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Request TP message'
    if r is not None:
        payload = bytearray([0x00, 0x01, 0x00, 0x10,
                            0x10, 0x20, 0x30, 0x40,
                            0x11, 0x21, 0x31, 0x41,
                            0x12, 0x22, 0x32, 0x42,
                            0x00, 0x01, 0x00, 0x00])

        for i in range(65536):
            payload.append(i % 0x100)
        # PRS_SOMEIP_00367 / TP_REQUEST_NO_RETURN
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x21, payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")
    
