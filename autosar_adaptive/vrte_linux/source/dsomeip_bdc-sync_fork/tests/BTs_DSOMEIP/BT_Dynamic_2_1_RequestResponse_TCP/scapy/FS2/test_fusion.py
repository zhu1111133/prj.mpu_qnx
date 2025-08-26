########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
TestServer
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.

from csv import Sniffer
import os
import sys
from time import sleep
import pytest
import scapy.all as scapy


# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests

from utils import utils
from utils import sockets

import time

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_RR_TCP_server():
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

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_tcp_radar_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_radar_address)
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
    
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,SWS_CM_10013,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00825,PRS_SOMEIPSD_00268,PRS_SOMEIPSD_00826")
def test_receive_findservice_send_offerservice(multicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    print(test_step)
    data = utils.get_sd(multicast_sd_sock, 10)
    test_step = 'Verify Find Service message'
    print(test_step)
    utils.verify_find(data, True)
    test_step = 'Send Offer Service'
    print(test_step)
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock)

@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00362")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'
    print(test_step)

@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00533,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00182,PRS_SOMEIP_00187,SWS_CM_10013,PRS_SOMEIP_00708,PRS_SOMEIP_00707")
def test_requestresponse_update_rate(radar_connection):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Set and sends the correct responses
    '''
    test_step = 'Receive Request message (UpdateRateField Set)'
    print(test_step)
    m_id = 0x0bba # UpdateRate Field Set
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00, 0x00, 0x00, 0x00])
    r = utils.get_message(radar_connection, utils.protocol_type.TCP)
    test_step = 'Verify Request message'
    print(test_step)
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))
    test_step = 'Send Response message back'
    print(test_step)
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    

@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00533,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00182,PRS_SOMEIP_00187,SWS_CM_10013")
def test_requestresponse_object_detection_limit(radar_connection):
    '''
    Test Design
    -----------

    Waits for requests for ObjectDetectionLimit Field Set and sends the correct responses
    '''
    test_step = 'Receive Request message (ObjectDetectionLimit Set)'
    m_id = 0x0bc3 # ObjectDetectionLimit Field Set
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x12, 0x34])
    r = utils.get_message(radar_connection, utils.protocol_type.TCP)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)


@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00368,PRS_SOMEIP_00369,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00533,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,SWS_CM_10013,PRS_SOMEIP_00707")
def test_requestresponse_calibrate_method_call(radar_connection):
    '''
    Test Design
    -----------

    Waits for requests for Calibrate Method Call and sends the correct responses
    '''
    test_step = 'Receive Request message (Calibrate Method Call)'
    m_id = 0x0faa # Calibrate Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    r = utils.get_message(radar_connection, utils.protocol_type.TCP)
    test_step = 'Verify Request message'
    payload = bytearray([0,0,0,0x18,0xef,0xbb,0xbf])
    payload += bytes("calibration_config_1", "ascii")
    payload += bytearray([0x0,0x4])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))    
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", bytearray([0x01])))
    utils.send_message(data, utils.protocol_type.TCP, settings,radar_connection)
    

@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00710")
def test_requestresponse_close_connection(radar_connection, multicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for requests for Calibrate Method Call and sends the correct responses
    '''
    test_step = 'Receive Request message (Calibrate Method Call)'
    m_id = 0x0faa # Calibrate Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    r = utils.get_message(radar_connection, utils.protocol_type.TCP)
    test_step = 'Verify Request message'
    payload = bytearray([0,0,0,0x18,0xef,0xbb,0xbf])
    payload += bytes("calibration_config_1", "ascii")
    payload += bytearray([0x0,0x4])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))    
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", bytearray([0x01])))
    utils.send_message(data, utils.protocol_type.TCP, settings,radar_connection)    
    test_step ='Capture packets after the connection is closed'   
    utils.verify_close_connection(settings, multicast_sd_sock)
    
