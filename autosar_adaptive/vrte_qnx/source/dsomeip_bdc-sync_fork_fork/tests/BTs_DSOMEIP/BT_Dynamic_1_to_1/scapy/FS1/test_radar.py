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
import os
import sys
import socket
import struct
import pytest
import time
from utils import serv_sock_utils
from enum import Enum


# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils, sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_Dynamic_1_to_1_radar():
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
    session_id2 = 1
    sd_session_id = 0

def send_message_multiple_network(data, protocol, settings, sock):
    message = bytes(data)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.UDP_RADAR_PORT))   
    settings.session_id2 += 1

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="multicast_sd_sock2", scope="module")
def fixture_multicast_sd_sock2():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address2, network_settings.MULTICAST_GROUP2)
    yield sock.socket
    del sock

@pytest.fixture(name="udp_fusion_sock", scope="module")
def fixture_unicast_udp_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="udp_fusion_sock2", scope="module")
def fixture_unicast_udp_sock2():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address2)
    yield sock.socket
    del sock
    
@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address, None)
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
def test_receive_offerservice(multicast_sd_sock, unicast_sd_sock, multicast_sd_sock2, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''

    assert control_channel.get_message(1, 5) == TestCommand.START
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')
    services_list = [[0x63, 0x13, network_settings.RADAR_IP],[0x62, 0x12, network_settings.RADAR_IP2]]
    data1 = utils.get_sd(multicast_sd_sock)
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
     
    data2 = utils.get_sd(multicast_sd_sock2)
    sd2 = SD(data2[len(SOMEIP()):len(data2)])
   
    data_services_instances = [[sd1.entry_array[0].srv_id, sd1.entry_array[0].inst_id, sd1.option_array[0].addr], [sd2.entry_array[0].srv_id, sd2.entry_array[0].inst_id, sd2.option_array[0].addr]]
    print(data_services_instances)
    data = [data1, data2]
    index = 0
    for service in services_list: 
        assert service in data_services_instances
        test_step = 'Verify offer for each service and instance '
        print( 'index instance'+str(data_services_instances.index(service)))
        utils.verify_offer(data[data_services_instances.index(service)], utils.protocol_type.UDP, 0x0a, service[0], service[1], radar_ip=service[2])
        index +=1

@order(2)
def test_requestresponse_update_rate_client_1(udp_fusion_sock):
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
    utils.send_message(data, utils.protocol_type.UDP, settings, udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@order(3)
def test_requestresponse_update_rate_client_2(udp_fusion_sock2):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses from service_id = 0x0062.
    '''
    test_step = 'Send Request for UpdateRate Get'
    m_id = 0x0bb9 # UpdateRate Field Get
    c_id = 0xb02
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id2, "REQUEST", None),"E_OK", 0x0062)
    send_message_multiple_network(data, utils.protocol_type.UDP, settings, udp_fusion_sock2)
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id2 - 1, 0x80, payload), 0x0062)

