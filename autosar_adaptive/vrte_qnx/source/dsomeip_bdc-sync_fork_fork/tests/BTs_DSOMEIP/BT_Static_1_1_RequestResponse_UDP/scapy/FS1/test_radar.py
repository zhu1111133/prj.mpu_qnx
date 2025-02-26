########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import pytest
from enum import Enum

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_static_RR_UDP_client():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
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

@pytest.fixture(name="unicast_udp_fusion_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_invalid_udp_fusion_sock", scope="module")
def fixture_unicast_invalid_udp_fusion_sock():
    udp_invalid_fusion_address = (network_settings.FUSION_IP, 5666)
    sock = sockets.udp_socket_class(udp_invalid_fusion_address)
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
def test_initial_event(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock) :
    '''
    Test Design
    -----------

    Tests whether initial events arrive after test starts
    '''
    assert control_channel.get_message(1, 5) == TestCommand.START
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    test_step = 'Declare payloads for every initial event'
    payload1 = bytearray([0x00, 0x00, 0x00, 0x00])
    payload2 = bytearray([0x00, 0x00])
    payload3 = bytearray([0x00, 0x00])
    payload4 = bytearray([0x00, 0x00])

    test_step = 'Read from the socket inital events'
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    data2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    data3 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    data4 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)

    test_step = 'Verify initial events'
    utils.verify_message(data1, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload1))
    utils.verify_message(data2, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload2))
    utils.verify_message(data3, utils.someip_msg_info(0xbbf, 0x00, 0, 0x02, payload3))
    utils.verify_message(data4, utils.someip_msg_info(0xbc2, 0x00, 0, 0x02, payload4))


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_requestresponse_update_rate(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses.
    '''
    test_step = 'Send Request for UpdateRate Get'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))


@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00181,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_rear_object_distance(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for RearObjectDistance Field Get and waits for the correct responses.
    '''
    test_step = 'Send Request for RearObjectDistance Get'
    m_id = 0x0bbe # RearObjectDistance Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 1 = 0x0b 0x01)
    # See: WI #9896
    c_id = 0xb01
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))


@order(4)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_adjust_method_call(unicast_udp_fusion_sock):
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
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)       
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response message'
    payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@order(5)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_invalid_adjust_method_call(unicast_invalid_udp_fusion_sock):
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
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_invalid_udp_fusion_sock)       
    test_step = 'Do not receive Response back'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_invalid_udp_fusion_sock, utils.protocol_type.UDP, 0.1)

