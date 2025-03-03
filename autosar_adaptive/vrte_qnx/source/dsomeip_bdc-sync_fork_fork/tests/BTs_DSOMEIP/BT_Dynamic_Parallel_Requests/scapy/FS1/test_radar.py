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
import socket
import struct
import pytest
from enum import Enum

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils, sockets, serv_sock_utils

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_Dynamic_Parallel_Requests_radar():
    pass

class settings:
    """
    SOMEIP session id
    """
    session_id = 1

class TestCommand(str, Enum):
    START                      = 'S'
    SEND_OFFER_19              = '1'
    SEND_OFFER_18              = '2'
    SEND_OFFER_17              = '3'
    EXIT                       = 'E'

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="udp_fusion_sock", scope="module")
def fixture_unicast_udp_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

def send_message_custom(data, dst_port, sock):
    assert (sock is not None)
    message = bytes(data)
    sock.sendto(message,(network_settings.RADAR_IP, dst_port))
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00835")
def test_receive_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    assert control_channel.get_message(1, 10) == TestCommand.START
    services_list = [[0x63, 0x13], [0x63, 0x11], [0x62, 0x12]]
    data = []

    control_channel.send_message(TestCommand.SEND_OFFER_19)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER_19
    print('\nwaiting to receive offer service message instance_id = 19')
    data1 = utils.get_sd(multicast_sd_sock)
    data.append(data1)

    control_channel.send_message(TestCommand.SEND_OFFER_18)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER_18
    print('\nwaiting to receive offer service message instance_id = 18')
    data2 = utils.get_sd(multicast_sd_sock)
    data.append(data2)
    
    print('\nwaiting to receive offer service message instance_id = 17')
    control_channel.send_message(TestCommand.SEND_OFFER_17)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER_17
    data3 = utils.get_sd(multicast_sd_sock)
    data.append(data3)

    sd1 = SD(data[0][len(SOMEIP()):len(data1)])
    sd2 = SD(data[1][len(SOMEIP()):len(data1)])
    sd3 = SD(data[2][len(SOMEIP()):len(data1)])
   
    data_services_instances = [[sd1.entry_array[0].srv_id, sd1.entry_array[0].inst_id], 
                               [sd2.entry_array[0].srv_id, sd2.entry_array[0].inst_id],
                               [sd3.entry_array[0].srv_id, sd3.entry_array[0].inst_id]]
    print(data_services_instances)
    index = 0
    for service in services_list: 
        assert service in data_services_instances
        test_step = 'Verify offer for each service and instance '
        if service[1] == 17:
            utils.verify_offer(data[data_services_instances.index(service)], utils.protocol_type.UDP, 20, service[0], service[1], port = 33112)
        else:
            utils.verify_offer(data[data_services_instances.index(service)], utils.protocol_type.UDP, 20, service[0], service[1])

@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00703")
def test_parallel_requests(udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends parallel requests
    '''
    c_id = 0xb00

    test_step = 'Same request_id, service_id, instance_id, diffferent method_id'
    m_id = 0x0fa0 # Adjust Method Call
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    send_message_custom(data, network_settings.UDP_RADAR_PORT, udp_fusion_sock)  

    m_id_2 = 0x0bb9 # UpdateRate Field Get
    data2 = utils.create_message(utils.someip_msg_info(m_id_2, c_id, settings.session_id, "REQUEST", None))
    send_message_custom(data2, network_settings.UDP_RADAR_PORT, udp_fusion_sock)  

    test_step = 'Same request_id, service_id, method_id, diffferent  instance_id'
    test_step = 'Same request_id, service_id, diffferent method_id, instance_id'
    m_id = 0x0fa0 # Adjust Method Call 
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data3 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    send_message_custom(data3, network_settings.UDP_RADAR_PORT2, udp_fusion_sock)  

    test_step = 'Same request_id, method_id, diffferent service_id, instance_id'
    test_step = 'Same request_id, different method_id, service_id, instance_id'
    data4 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload), "E_OK", 0x0062)
    send_message_custom(data4, network_settings.UDP_RADAR_PORT, udp_fusion_sock)  

    # Send response after 0.5 seconds
    results = []
    test_step = 'Receive Response back Adjust 19'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x01]) + payload
    results.append(r)

    test_step = 'Receive Response back UpdateRate 19'
    r2 = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    payload2 = bytearray([0x00, 0x11, 0x22, 0x33])
    results.append(r2)
   
    test_step = 'Receive Response back Adjust 17'
    r3 = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    results.append(r3)
    
    test_step = 'Receive Response back Adjust 18'
    r4 = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    results.append(r4)
   
    services_list2 = [[0x63, 0x0fa0], [0x63, 0x0bb9], [0x63, 0x0fa0], [0x62, 0x0fa0]]
    data_services_methods = [[results[0].srv_id, results[0].method_id], 
                             [results[1].srv_id, results[1].method_id],
                             [results[2].srv_id, results[2].method_id],
                             [results[3].srv_id, results[3].method_id]] 
    print(data_services_methods)
    index2 = 0
    for service in services_list2: 
        assert service in data_services_methods
        index2 = data_services_methods.index(service)
        test_step = 'Verify response for each service and instance'
        if service[0] == 99 and service[1] == 3001: 
            utils.verify_message(results[index2], utils.someip_msg_info(m_id_2, c_id, settings.session_id, 0x80, payload2))
        else:
            utils.verify_message(results[index2], utils.someip_msg_info(m_id, c_id, settings.session_id, 0x80, payload), service[0]) 
        # ensure that the same index isn't used again    
        data_services_methods[index2] = None