########################################################################################################################
#
# \copyright  (c) 2024 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
from socket import socket
import sys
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


class someip_dynamic_RR_UDP_TCP_client():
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
    START = 'S'
    SEND_OFFER = '1'
    SEND_UPDATE_RATE = '2'
    SEND_FRONT_OBJECT_DISTANCE = '3'
    SEND_REAR_OBJECT_DISTANCE = '4'
    EXIT = 'E'


@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 1) == TestCommand.EXIT
    del s


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(
        network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock


@pytest.fixture(name="unicast_tcp_fusion_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address)
    yield sock.socket
    del sock


@pytest.fixture(name="unicast_udp_fusion_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock


def verify_options_array(data):
    LENGTH_OF_OPTIONS_ARRAY_START_BYTE = 40
    LENGTH_OF_OPTIONS_ARRAY_END_BYTE = 43
    for i in range(3):
        assert data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE +
                    i] == 0x00       # length of option array
    # last byte of option array
    assert data[LENGTH_OF_OPTIONS_ARRAY_END_BYTE] == 0x18
    options = data[LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1:len(data)]
    assert options[0] == 0x00
    # length of option
    assert options[1] == 0x9
    # type of option
    assert options[2] == 0x4
    # reserved
    assert options[3] == 0x00
    # first byte of IPv4 Address
    assert options[4] == 0xc0
    # second byte of IPv4 Address
    assert options[5] == 0xa8
    # third byte of IPv4 Address
    assert options[6] == 0x6f
    # fourth byte of IPv4 Address
    assert options[7] == 0x0a
    # reserved2
    assert options[8] == 0x00
    # protocol UDP-first option
    assert options[9] == 0x11
    # first byte of port
    assert options[10] == 0x81
    # second byte of port
    assert options[11] == 0x57
    # protocol TCP-second option
    assert options[21] == 0x6
    # first byte of port
    assert options[22] == 0x81
    # second byte of port
    assert options[23] == 0x58


# ------------------------------------------------------------------------------
#                                 Tests
# ------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,SWS_CM_10013__SOMEIP,PRS_SOMEIPSD_00307,TPS_MANI_03007__SOMEIP_00001,TPS_MANI_03052__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03050__SOMEIP_00001,TPS_MANI_03008__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001,TPS_MANI_03023__SOMEIP_00001,TPS_MANI_03024__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock: socket, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    test_step = 'Receive Offer Service'
    data = utils.get_sd_ignore_type(
        multicast_sd_sock, typeList=[0x00], timeout=10)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)
    verify_options_array(data)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(unicast_tcp_fusion_sock: socket):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)


@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00182,PRS_SOMEIP_00187,PRS_SOMEIP_00940,SWS_CM_10013__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_update_rate_set(unicast_tcp_fusion_sock: socket, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Set and waits for the correct responses.
    '''
    test_step = 'Send Request for UpdateRate Set'
    m_id = 0x0bba  # UpdateRate Field Set
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00, 0x00, 0x00, 0x00])
    sip = utils.create_message(utils.someip_msg_info(
        m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(sip, utils.protocol_type.TCP,
                       settings, unicast_tcp_fusion_sock)
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(
        m_id, c_id, settings.session_id - 1, 0x80, payload))


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00182,PRS_SOMEIP_00187,SWS_CM_10341__SOMEIP,SWS_CM_10013__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_object_detection_limit(unicast_tcp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for ObjectDetectionLimit Field Set and waits for the correct responses.
    '''
    test_step = 'Send Request for ObjectDetectionLimit Field Set'
    m_id = 0x0bc3  # ObjectDetectionLimit Field Set
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 1 = 0x0b 0x01)
    # See: WI #9896
    c_id = 0xb01
    payload = bytearray([0x12, 0x34])
    sip = utils.create_message(utils.someip_msg_info(
        m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(sip, utils.protocol_type.TCP,
                       settings, unicast_tcp_fusion_sock)
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(
        1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(
        m_id, c_id, settings.session_id - 1, 0x80, payload))


@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00940,SWS_CM_10341__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001")
def test_requestresponse_update_rate_get(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses.
    '''
    test_step = 'Send Request for UpdateRate Get'
    m_id = 0x0bb9  # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    data = utils.create_message(utils.someip_msg_info(
        m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP,
                       settings, unicast_udp_fusion_sock)
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(
        m_id, c_id, settings.session_id - 1, 0x80, payload))


@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00181,PRS_SOMEIP_00187,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_rear_object_distance(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for RearObjectDistance Field Get and waits for the correct responses.
    '''
    test_step = 'Send Request for RearObjectDistance Get'
    m_id = 0x0bbe  # RearObjectDistance Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 1 = 0x0b 0x01)
    # See: WI #9896
    c_id = 0xb01
    data = utils.create_message(utils.someip_msg_info(
        m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP,
                       settings, unicast_udp_fusion_sock)
    control_channel.send_message(TestCommand.SEND_REAR_OBJECT_DISTANCE)
    assert control_channel.get_message(
        1, 1) == TestCommand.SEND_REAR_OBJECT_DISTANCE
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(
        m_id, c_id, settings.session_id - 1, 0x80, payload))


@order(7)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00940,SWS_CM_10309__SOMEIP,SWS_CM_10013__SOMEIP,SWS_CM_10311__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_requestresponse_calibrate_method_call(unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Calibrate Method Call and waits for the correct responses.
    '''
    test_step = 'Send Request for Calibrate Method Call'
    m_id = 0x0faa  # Calibrate Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0, 0, 0, 0x18, 0xef, 0xbb, 0xbf])
    payload += bytes("calibration_config_1", "ascii")
    payload += bytearray([0x0, 0x4])
    sip = utils.create_message(utils.someip_msg_info(
        m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(sip, utils.protocol_type.TCP,
                       settings, unicast_tcp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(
        m_id, c_id, settings.session_id - 1, 0x80, bytearray([0x01])))


@order(8)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00940,SWS_CM_10309__SOMEIP,SWS_CM_10311__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_requestresponse_adjust_method_call(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0  # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00, 0x00, 0x00, 0x10, 0x10, 0x20, 0x30, 0x40, 0x11,
                        0x21, 0x31, 0x41, 0x12, 0x22, 0x32, 0x42, 0x00, 0x00, 0x00, 0x00])
    data = utils.create_message(utils.someip_msg_info(
        m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.UDP,
                       settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response message'
    payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(
        m_id, c_id, settings.session_id - 1, 0x80, payload))

