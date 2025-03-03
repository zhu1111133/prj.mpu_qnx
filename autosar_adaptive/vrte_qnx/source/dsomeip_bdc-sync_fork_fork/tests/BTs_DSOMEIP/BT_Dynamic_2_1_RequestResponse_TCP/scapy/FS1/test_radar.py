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
class someip_dynamic_RR_TCP_client():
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
    SEND_OFFER                 = '1'
    SEND_UPDATE_RATE           = '2'
    SEND_FRONT_OBJECT_DISTANCE = '3'
    CALL_CALIBRATE             = '4'
    EXIT                       = 'E'

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_tcp_fusion_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address)
    yield sock.socket
    del sock
    
@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s



#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,SWS_CM_10013__SOMEIP,PRS_SOMEIPSD_00351,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    utils.send_findservice(utils.protocol_type.TCP, settings, multicast_sd_sock, True)
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    test_step = 'Receive Offer Service'
    data = utils.get_sd_ignore_type(multicast_sd_sock, typeList=[0x00], timeout=10)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP)


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00707,TPS_MANI_03051__SOMEIP_00001")
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)

@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00933,TPS_MANI_03235__SOMEIP_00001")
def test_requestresponse_update_rate_wrong_session_id(unicast_tcp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests with session_id=0 for UpdateRate Field Set and waits for the wrong responses.
    '''
    test_step = 'Send Request for UpdateRate Set'
    m_id = 0x0bba # UpdateRate Field Set
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00, 0x00, 0x00, 0x00])
    test_step = 'Send wrong Request with session_id=0'
    sip = utils.create_message(utils.someip_msg_info(m_id, c_id, 0, "REQUEST", payload)) 
    utils.send_message(sip, utils.protocol_type.TCP, settings,unicast_tcp_fusion_sock)
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Check Response message if it has Magic Cookie'
    print(test_step)
    utils.verify_message(r, utils.someip_msg_info(0x0000, 0xdead, 0xbeef, 0x02, None), 0xffff)

@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00182,PRS_SOMEIP_00187,SWS_CM_10013__SOMEIP,PRS_SOMEIP_00707,PRS_SOMEIP_00708,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_update_rate(unicast_tcp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Set and waits for the correct responses.
    '''
    test_step = 'Send Request for UpdateRate Set'
    m_id = 0x0bba # UpdateRate Field Set
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00, 0x00, 0x00, 0x00])
    sip = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload)) 
    utils.send_message(sip, utils.protocol_type.TCP, settings,unicast_tcp_fusion_sock)
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00182,PRS_SOMEIP_00187,SWS_CM_10013__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_object_detection_limit(unicast_tcp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for ObjectDetectionLimit Field Set and waits for the correct responses.
    '''
    test_step = 'Send Request for ObjectDetectionLimit Field Set'
    m_id = 0x0bc3 # ObjectDetectionLimit Field Set
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 1 = 0x0b 0x01)
    # See: WI #9896
    c_id = 0xb01
    payload = bytearray([0x12, 0x34])
    sip = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload)) 
    utils.send_message(sip, utils.protocol_type.TCP, settings,unicast_tcp_fusion_sock)
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,SWS_CM_10013__SOMEIP,SWS_CM_10311__SOMEIP,PRS_SOMEIP_00707,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001")
def test_requestresponse_calibrate_method_call(unicast_tcp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for Calibrate Method Call and waits for the correct responses.
    '''
    test_step = 'Send Request for Calibrate Method Call'
    m_id = 0x0faa # Calibrate Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0,0,0,0x18,0xef,0xbb,0xbf])
    payload += bytes("calibration_config_1", "ascii")
    payload += bytearray([0x0,0x4])
    sip = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload)) 
    utils.send_message(sip, utils.protocol_type.TCP, settings,unicast_tcp_fusion_sock)
    control_channel.send_message(TestCommand.CALL_CALIBRATE)
    assert control_channel.get_message(1, 1) == TestCommand.CALL_CALIBRATE
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, bytearray([0x01])))
