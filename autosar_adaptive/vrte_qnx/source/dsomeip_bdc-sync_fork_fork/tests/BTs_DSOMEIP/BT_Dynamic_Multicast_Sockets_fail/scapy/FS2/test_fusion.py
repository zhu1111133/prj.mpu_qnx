# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023-2024 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

"""
TestServer
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.

from enum import Enum
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import tests
from utils import utils, serv_sock_utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_Dynamic_Multicast_Sockets_fail_fusion():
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
    session_id = 0

def send_offerservice(protocol, settings, sock, ttl = 30, type = 0x01, session_id = None, major_ver = 1, minor_ver = 0, srv_id = 0xffff, inst_id=0x0012):
    """
    Send OfferService.
    """

    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = srv_id
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = 1
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_Service()
    ea.type = type
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = 0x0062
    ea.inst_id = inst_id
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.minor_ver = minor_ver

    sd = SD()

    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.RADAR_IP2   
    oa.l4_proto = 17     #UDP
    oa.port = network_settings.UDP_RADAR_PORT
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    offer = sip/sd

    print('\nSending offer service...')
    message = bytes(offer)
    sock.sendto(message,(network_settings.MULTICAST_GROUP2,network_settings.SD_PORT))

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


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,CUSTOM_PARAM_SOMEIP_00002,CUSTOM_PARAM_SOMEIP_00003")
def test_receive_findservice(multicast_sd_sock, multicast_sd_sock2):
    '''
    Test Design
    -----------

    Gateway will start without eth2/vt2 interface, to poll the multicast sd socket.
    After the interface will be up again, socket will not be created as polling will fail because of timed out.
    '''
    test_step = 'Not receive FindService from the gateway as MulticastSD socket fails'
    with pytest.raises(socket.timeout):
        utils.get_sd(multicast_sd_sock2, timeout = 5)
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock, timeout = 30)
    test_step = 'Verify A Service Entry Type: Find Service message'
    utils.verify_find(data)
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, ttl = 100)
    send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock2, 80)
