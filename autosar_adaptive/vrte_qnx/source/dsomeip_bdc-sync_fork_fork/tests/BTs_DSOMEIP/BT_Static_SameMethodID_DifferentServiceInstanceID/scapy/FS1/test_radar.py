# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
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
class someip_static_different_service_interface_id_radar():
    pass

class TestCommand(str, Enum):
    START                      = 'S'
    UPDATE_RATE_19             = '1'
    UPDATE_RATE_18             = '2'
    SEND_REAR_OBJECT_DISTANCE  = '3'
    OFFER_SERVICE_19           = '4'
    OFFER_SERVICE_18           = '5'
    EXIT                       = 'E'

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



@pytest.fixture(name="udp_fusion_sock", scope="module")
def fixture_unicast_udp_sock():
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
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_update_rate(udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses.
    '''
    assert control_channel.get_message(1, 5) == TestCommand.START
    control_channel.send_message(TestCommand.OFFER_SERVICE_19)
    assert control_channel.get_message(1, 1) == TestCommand.OFFER_SERVICE_19
    control_channel.send_message(TestCommand.OFFER_SERVICE_18)
    assert control_channel.get_message(1, 1) == TestCommand.OFFER_SERVICE_18

    control_channel.send_message(TestCommand.UPDATE_RATE_19)
    assert control_channel.get_message(1, 1) == TestCommand.UPDATE_RATE_19
    test_step = 'Send Request for UpdateRate Get'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@order(2)
@tests("SC_DSOMEIP_LIB,SWS_CM_10335__SOMEIP")
def test_requestresponse_update_rate2(udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses from service_id = 0x0062.
    '''
    test_step = 'Send Request for UpdateRate Get'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb02

    control_channel.send_message(TestCommand.UPDATE_RATE_18)
    assert control_channel.get_message(1, 1) == TestCommand.UPDATE_RATE_18
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None), "E_OK", 0x0062)
    utils.send_message(data, utils.protocol_type.UDP, settings, udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload), 0x0062)


@order(3)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_rear_object_distance(udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends requests for RearObjectDistance Field Get and waits for the correct responses.
    '''
    control_channel.send_message(TestCommand.SEND_REAR_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_REAR_OBJECT_DISTANCE
    test_step = 'Send Request for RearObjectDistance Get'
    m_id = 0x0bbe # RearObjectDistance Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 1 = 0x0b 0x01)
    # See: WI #9896
    c_id = 0xb01
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))


@order(4)
@tests("SC_DSOMEIP_LIB,SWS_CM_10303__SOMEIP,PRS_SOMEIP_00702")
def test_requestresponse_adjust_method_call(udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, udp_fusion_sock)       
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response message'
    payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))


@order(5)
@tests("SC_DSOMEIP_LIB,SWS_CM_10303__SOMEIP,PRS_SOMEIP_00702")
def test_requestresponse_adjust_method_call2(udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses from service_id = 0x0062.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb02
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload), "E_OK", 0x0062)
    utils.send_message(data, utils.protocol_type.UDP, settings, udp_fusion_sock)      
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response message'
    payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload), 0x0062)


@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00043")
def test_sent_2_requests_with_same_request_id_and_different_service_id(udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends 2 requests for Adjust Method Call with the same RequestID and waits for the correct responses.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, udp_fusion_sock)       
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response message'
    response_payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, response_payload))

    test_step = 'Send Request for Adjust Method Call with the same RequestID but different service_id'
    settings.session_id = settings.session_id - 1
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload), "E_OK", 0x0062)
    utils.send_message(data, utils.protocol_type.UDP, settings, udp_fusion_sock)      
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response message'
    response_payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, response_payload), 0x0062)