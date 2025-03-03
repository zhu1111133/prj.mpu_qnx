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
class someip_Dynamic_DifferentServices_SameEndpoint_fusion():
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

class TestCommand(str, Enum):
    START                     = 'S'
    SEND_FIND_19              = '1'
    SEND_FIND_18              = '2'
    RECEIVED_OFFER_19         = '3'
    RECEIVED_OFFER_18         = '4'
    SEND_UPDATE_RATE_19       = '5'
    CALL_ADJUST               = '6'
    ADJUST_RECEIVED_CORRECTLY = '7'
    EXIT                      = 'E'

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    assert s.get_message(1, 1) == TestCommand.START
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 10) == TestCommand.EXIT
    del s

def send_offerservice(protocol, settings, sock, ttl = 30, type = 0x01):
    """
    Send OfferService.
    """
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    #sip.session_id = 1
    if 'sd_session_id' in dir(settings):
        settings.sd_session_id += 1
        sip.session_id = settings.sd_session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_Service()
    ea.type = type
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_1=0x1
    ea.n_opt_2=0x0
    ea.srv_id = 0x0063
    ea.inst_id = 0x0013
    ea.major_ver = 1
    ea.ttl = ttl
    ea.minor_ver=0

    ea1 = SDEntry_Service()
    ea1.type = type
    ea1.index_1=0x0
    ea1.index_2=0x0
    ea1.n_opt_1=0x1
    ea1.n_opt_2=0x0
    ea1.srv_id = 0x0062
    ea1.inst_id = 0x0012
    ea1.major_ver = 1
    ea1.ttl = ttl
    ea1.minor_ver=0

    sd = SD()

    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.RADAR_IP
    oa.l4_proto = 17    #UDP
    oa.port = network_settings.UDP_RADAR_PORT
    sd.set_optionArray(oa)
        
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray([ea,ea1])

    offer = sip/sd

    print('\nSending offer service...')
    message = bytes(offer)
    sock.sendto(message,(network_settings.MULTICAST_GROUP,network_settings.SD_PORT))
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00350,PRS_SOMEIPSD_00261,PRS_SOMEIPSD_00835,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    services_list = [[0x13, 0x63],[0x12, 0x62]]
    control_channel.send_message(TestCommand.SEND_FIND_19)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_FIND_19  # find sent
    control_channel.send_message(TestCommand.SEND_FIND_18)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_FIND_18  # find sent
    data1 = utils.get_sd(multicast_sd_sock)
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd(multicast_sd_sock)
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    
    data_services_instances = [[sd1.entry_array[0].inst_id, sd1.entry_array[0].srv_id], [sd2.entry_array[0].inst_id, sd2.entry_array[0].srv_id]]
    print(data_services_instances)
    data = [data1, data2]
    index = 0
    for service in services_list: 
        assert service in data_services_instances
        test_step = 'Verify find for each service and instance '
        print( 'index instance'+str(data_services_instances.index(service)))
        utils.verify_find(data[data_services_instances.index(service)], False, service[0], service[1])
        index +=1
    test_step = 'Send Offer Service'
    send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, 80)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER_19 # callback: offer
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER_18 # callback: offer

@order(2)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_update_rate(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses.
    '''
    test_step = 'Receive Request message (UpdateRate Get)'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE_19)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_UPDATE_RATE_19
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)


@order(3)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_adjust_method_call(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the correct responses with service_id = 0x0062.
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb01
    control_channel.send_message(TestCommand.CALL_ADJUST)
    assert control_channel.get_message(1, 10) == TestCommand.CALL_ADJUST
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), 0x0062)
    payload = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), srv_id = 0x0062)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 10) == TestCommand.ADJUST_RECEIVED_CORRECTLY

