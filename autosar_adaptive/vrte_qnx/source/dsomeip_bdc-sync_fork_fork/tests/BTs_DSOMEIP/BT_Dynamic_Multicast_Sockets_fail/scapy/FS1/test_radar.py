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
class someip_Dynamic_Multicast_Sockets_fail_radar():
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
    session_id2 = 1
    sd_session_id = 0

def send_subscribe(eventGroup, ttl, sock, major_ver=0x01, reqInit = True, session_id = 1):
    """
    Send Subscribe/ Unsubscribe (ttl = 0).
    """

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    # Subscribe
    ea = SDEntry_EventGroup()
    ea.type = 0x06 #Subscribe
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = 0x0062
    ea.inst_id = 0x0012
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 0
    ea.cnt = 1
    ea.eventgroup_id = eventGroup

    oa = SDOption_IP4_EndPoint()
    oa.type = 4 #IP4 Endpoint
    oa.addr = network_settings.FUSION_IP2
    sd = SD()
    oa.l4_proto = 17    #UDP
    oa.port = network_settings.UDP_FUSION_PORT
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)

    # stop Subscribe
    ea2 = SDEntry_EventGroup()
    ea2 = copy.copy(ea)
    ea2.ttl = 0

    if (reqInit and (ttl > 0)):
        sd.set_entryArray([ea2,ea])
    else:
        sd.set_entryArray(ea)

    subscribe = sip/sd

    print('\nSending subscribe service... for eth2')
    message = bytes(subscribe)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.SD_PORT))

def send_message_if2(data, sock):
    message = bytes(data)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.UDP_RADAR_PORT))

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

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address, None)
    yield sock.socket
    del sock

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,CUSTOM_PARAM_SOMEIP_00002,CUSTOM_PARAM_SOMEIP_00003")
def test_receive_offerservice(multicast_sd_sock, multicast_sd_sock2, unicast_sd_sock):
    '''
    Test Design
    -----------

    Gateway will start without eth2/vt2 interface, to poll the multicast sd socket.
    After the interface will be up again, socket will not be created for eth2/vt2 and OfferService would not be received,
    but for first interface normal flow will continue.
    '''
    test_step = 'As Multicast SD Socket fail for 2nd interface, OfferService would not be sent from gateway'
    with pytest.raises(socket.timeout):
        data2 = utils.get_sd(multicast_sd_sock2, timeout = 3)
    test_step = 'Receive OfferService for first interface'
    data1 = utils.get_sd(multicast_sd_sock)
    utils.verify_offer(data1, utils.protocol_type.UDP)

@order(2)
def test_subscribe_for_eth1(unicast_sd_sock):
    '''
    Test Design
    -----------

    Send Subscribe on eth1 and expect receive SubscribeAck to prove that Unicast_SD for socket is bound
    '''
    test_step = 'Send Subscribe eventgroup 0x01'
    utils.send_subscribe(0x01, 30, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01'
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    utils.verify_subscribeAck(data, 0x01, settings, ttl = 30)

@order(3)
def test_receive_brake_event_for_eth1(udp_fusion_sock):
    '''
    Test Design
    -----------

    Receive Brake Event to prove that Unicast_SOMEIP for eth1 was bound
    '''
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])

    data = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP, timeout = 30)
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload))