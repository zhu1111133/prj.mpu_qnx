########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
TestServer
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.

import pytest
from enum import Enum
# Common network settings for radar/fusion
import network_settings

from utils import serv_sock_utils
from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_static_RR_UDP_server():
    pass

class TestCommand(str, Enum):
    START = 'S'
    FIELD_GETTER = '1'
    METHOD_CALL = '2'
    FIND_SERVICE = '3'
    RECEIVED_OFFER = '4'
    SEND_SUBSCRIBE = '5'
    ADJUST_RESPONSE = '6'
    EXIT = 'E'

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


@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_invalid_udp_radar_sock", scope="module")
def fixture_unicast_invalid_udp_radar_sock():
    invalid_udp_radar_address = (network_settings.RADAR_IP, 33666)
    sock = sockets.udp_socket_class(invalid_udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.10', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s 

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00533,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00470,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_requestresponse_update_rate(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses
    '''
    assert control_channel.get_message(1, 5) == TestCommand.START
    control_channel.send_message(TestCommand.FIND_SERVICE)
    assert control_channel.get_message(1, 1) == TestCommand.FIND_SERVICE
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER
    test_step = 'Have fusion execute the field getters'
    control_channel.send_message(TestCommand.FIELD_GETTER)
    assert control_channel.get_message(1, 1) == TestCommand.FIELD_GETTER
    test_step = 'Receive Request message (UpdateRate Get)'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    

@order(2)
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
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)


@order(3)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_adjust_method_call(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the correct responses
    '''
    test_step = 'Have fusion set the async method call'
    control_channel.send_message(TestCommand.METHOD_CALL)
    assert control_channel.get_message(1, 1) == TestCommand.METHOD_CALL
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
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
    assert control_channel.get_message(1, 1) == TestCommand.ADJUST_RESPONSE

@order(4)
@tests("SC_DSOMEIP_LIB")
def test_send_notification(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE

    time.sleep(0.1)
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, 0, "NOTIFICATION", payload), iface_ver=0x01)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    settings.session_id -= 1
    assert control_channel.get_byte_array(5, 1) == payload[9:]

@order(5)
@tests("SC_DSOMEIP_LIB")
def test_send_invalid_notification(unicast_invalid_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send a notification for breakeEvent from different port and expect not to process it
    '''

    test_step = 'Send event 0x01 notification on invalid port'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, 0, "NOTIFICATION", payload), iface_ver=0x01)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_invalid_udp_radar_sock)
    with pytest.raises(socket.timeout):
        control_channel.get_byte_array(5, 0.5)
    
@order(5)
@tests("SC_DSOMEIP_LIB")
def test_invalid_requestresponse_adjust_method_call(unicast_udp_radar_sock, unicast_invalid_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the response from different port and expect not to be processed
    '''
    test_step = 'Have fusion set the async method call'
    control_channel.send_message(TestCommand.METHOD_CALL)
    assert control_channel.get_message(1, 1) == TestCommand.METHOD_CALL
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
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
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_invalid_udp_radar_sock)
    with pytest.raises(socket.timeout):
        control_channel.get_message(1, 1)
