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
from scapy.fields import RawVal
from utils import sockets

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
import time


from scapy.all import *
from utils import serv_sock_utils
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_RR_MultipleEntries_1_server():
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

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    yield s
    del s

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock_first():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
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
    unicast_tcp_radar_sock.settimeout(20)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection

def send_message_custom(data, dst_port, sock):
    assert (sock is not None)   # UDP requires an explicit socket
    message = bytes(data)
    sock.sendto(message,(network_settings.FUSION_IP, dst_port))
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00350,PRS_SOMEIPSD_00261,PRS_SOMEIPSD_00833,PRS_SOMEIPSD_00341,PRS_SOMEIPSD_00342,PRS_SOMEIPSD_00343,PRS_SOMEIPSD_00835,PRS_SOMEIPSD_00481,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    services_list = [[0x13, 0x63],[0x12, 0x62]]
    data1 = utils.get_sd(multicast_sd_sock)
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd(multicast_sd_sock)
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    
    data_services_instances = [[sd1.entry_array[0].inst_id, sd1.entry_array[0].srv_id], [sd2.entry_array[0].inst_id, sd2.entry_array[0].srv_id]]
    print(data_services_instances)
    data = [data1, data2]
    for service in services_list: 
        assert service in data_services_instances
        test_step = 'Verify find for each service and instance '
        print('index instance'+str(data_services_instances.index(service)))
        utils.verify_find(data[data_services_instances.index(service)], False, service[0], service[1])
    dict = {0x0013: ((0, 0), (2, 0)), 0x0012: ((0, 0), (0, 1))}
    utils.send_offerservice_multiple_entries(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock, 80, 0x01, dict)


@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00362")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'  


@order(3)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_update_rate(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses
    '''
    test_step = 'Receive Request message (UpdateRate Get)'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    send_message_custom(data, network_settings.UDP_FUSION_PORT, unicast_udp_radar_sock)


@order(4)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_adjust_method_call_TCP(radar_connection):
    '''
    Test Design
    -----------

    Waits for request for Adjust Method Call, send response twice and then wait again for request for Adjust Method Call to confirm the last response was discarded.
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    r = utils.get_message(radar_connection, utils.protocol_type.TCP)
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
    send_message_custom(data, network_settings.TCP_FUSION_PORT, radar_connection)


@order(5)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_update_rate2(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses
    '''
    test_step = 'Receive Request message (UpdateRate Get)'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x01)
    # See: WI #9896
    c_id = 0xb01
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None), srv_id=0x0062)
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), srv_id=0x0062)
    send_message_custom(data, network_settings.UDP_FUSION_PORT, unicast_udp_radar_sock)


@order(6)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_adjust_method_call_UDP(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for request for Adjust Method Call, send response twice and then wait again for request for Adjust Method Call to confirm the last response was discarded.
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x01)
    # See: WI #9896
    c_id = 0xb01
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), srv_id=0x0062)
    payload = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), srv_id=0x0062)
    send_message_custom(data, network_settings.UDP_FUSION_PORT, unicast_udp_radar_sock)


@order(7)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_stopofferservice(multicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for StopOfferService
    '''
    
    test_step = 'Send Stop Offer'   
    dict = {0x0013: ((0, 0), (2, 0)), 0x0012: ((0, 0), (0, 1))}
    utils.send_offerservice_multiple_entries(utils.protocol_type.UDP, settings, multicast_sd_sock, 0, 0x01, dict)
  
