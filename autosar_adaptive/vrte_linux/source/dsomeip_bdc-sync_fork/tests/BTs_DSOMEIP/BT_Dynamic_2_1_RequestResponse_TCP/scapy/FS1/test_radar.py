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

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests

from utils import utils
from utils import sockets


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


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,SWS_CM_10013,PRS_SOMEIPSD_00351")
def test_receive_offerservice(multicast_sd_sock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    time.sleep(2)
    utils.send_findservice(utils.protocol_type.TCP, settings, multicast_sd_sock, True)
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP)


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00707")
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)

@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00182,PRS_SOMEIP_00187,SWS_CM_10013,PRS_SOMEIP_00707,PRS_SOMEIP_00708")
def test_requestresponse_update_rate(unicast_tcp_fusion_sock):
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
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00182,PRS_SOMEIP_00187,SWS_CM_10013")
def test_requestresponse_object_detection_limit(unicast_tcp_fusion_sock):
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
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,SWS_CM_10013,SWS_CM_10311,PRS_SOMEIP_00707")
def test_requestresponse_calibrate_method_call(unicast_tcp_fusion_sock):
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
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, bytearray([0x01])))
