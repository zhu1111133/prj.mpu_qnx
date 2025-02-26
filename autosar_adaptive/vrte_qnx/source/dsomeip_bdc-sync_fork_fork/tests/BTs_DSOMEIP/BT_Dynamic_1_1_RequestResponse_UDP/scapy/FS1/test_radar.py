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
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from enum import Enum

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_RR_UDP_client():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_UPDATE_RATE = '1'
    SEND_REAR_OBJECT_DISTANCE = '2'
    OFFER_SERVICE = '3'
    EXIT = 'E'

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


@pytest.fixture(name="unicast_udp_fusion_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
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
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,PRS_SOMEIPSD_00361,PRS_SOMEIPSD_00252,PRS_SOMEIPSD_00261,PRS_SOMEIPSD_00845,PRS_SOMEIP_00031,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock, unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    assert control_channel.get_message(1, 5) == TestCommand.START
    control_channel.send_message(TestCommand.OFFER_SERVICE)
    assert control_channel.get_message(1, 1) == TestCommand.OFFER_SERVICE
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock, 3)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver = 3, minor_ver = 2)


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00943,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001")
def test_requestresponse_update_rate(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses.
    '''
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    test_step = 'Send Request for UpdateRate Get'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload), iface_ver = 3)


@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00181,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_rear_object_distance(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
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
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload), iface_ver = 3)


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00927,PRS_SOMEIP_00943,TPS_MANI_03051__SOMEIP_00001")
def test_requestresponse_adjust_method_call(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for timeout.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload), iface_ver = 3)
    test_step = 'Expect timeout from Adjust'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)  
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response message'
    payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload), iface_ver = 3)

@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00171")
def test_request_no_return_error_fire_and_forget(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests and FireAndForget messages shall not return an error.
    '''
    test_step = 'Send Request for FireAndForget Method Call'
    m_id = 0x0c12 # FireAndForget Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x43,0x12,0x22,0x32,0x43,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)  
    test_step = 'Expect no error from FireAndForget'
    with pytest.raises(socket.timeout):
        r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)

@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00189")
def test_send_invalid_fire_and_forget_expect_no_response_error(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends invalid requests and FireAndForget messages shall not return an error.
    '''
    test_step = 'Send invalid Request with wrong payload for FireAndForget Method Call'
    m_id = 0x0c12 # FireAndForget Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id,"REQUEST_NO_RETURN", payload), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)  
    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)


@order(7)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00537")
def test_send_invalid_message_id_fire_and_forget_expect_no_response_error(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends invalid requests and FireAndForget messages shall not return an error.
    '''
    test_step = 'Send invalid Request with wrong message id for FireAndForget Method Call'
    m_id = 0x0c12 # FireAndForget Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id,"NOTIFICATION", payload), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)  
    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)

@order(8)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00043,PRS_SOMEIP_00044")
def test_send_2_requests_for_adjust_method_call_expect_1_response(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends 2 requests for Adjust Method Call and waits for 1 Response.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload), iface_ver = 3)
    test_step = 'Send 2 Requests for Adjust Method Call expect 1 response back'
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back for the first Request'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Expect no Response back for the second Request'
    with pytest.raises(socket.timeout):
        r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify Response message for the first Request'
    payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 2, 0x80, payload), iface_ver = 3)
