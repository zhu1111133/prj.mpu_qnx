#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import socket
import struct
import pytest

from enum import Enum


# Common network settings for radar/fusion
sys.path.append(os.path.dirname(os.path.dirname(__file__)))
import network_settings

sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__)))))
from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_MultiEntry_client():
    pass


class settings:
    """
    Settings class.
    """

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
    session_id = 0
    sd_session_id = 0
    event2Counter = 0xFF
    event1Counter = 1
    
class TestCommand(str, Enum):
    START            = 'S'
    SEND_OFFER       = '1'
    EXIT             = 'E'

def send_findservice_and_subscribe(protocol, settings, eventGroups, ttl = 23, srv_id=0x0063, session_id = None, wildcard = False, major_ver = 0x1, minor_ver = 0x00000000):
    """
    Send FindService and Subscribe.
    """
    u = UDP(sport=network_settings.SD_PORT, dport=network_settings.SD_PORT)
    i = IP(src=network_settings.FUSION_IP, dst=network_settings.RADAR_IP)
    i.flags.DF = True
    i.ttl = 64
    i.id = settings.next_sd_id
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    if 'sd_session_id' in dir(settings):
        settings.sd_session_id += 1
        sip.session_id = settings.sd_session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea_list = list()
    oa_list = list()
    sd = SD()
    # make FindService entry
    eafs = SDEntry_Service()
    eafs.type = 0x00 #Find
    eafs.index_1=0x0
    eafs.index_2=0x0
    eafs.n_opt_2=0x0
    eafs.srv_id = 0x0063
    if wildcard:
        eafs.inst_id = 0xffff
        eafs.major_ver = 0xff
        eafs.ttl = 0xffffff
        eafs.minor_ver = 0xffffffff
    else:
        eafs.inst_id = 0x0013
        eafs.major_ver = major_ver
        eafs.ttl = 30
        eafs.minor_ver = minor_ver
    eafs.n_opt_1=0x0
    ea_list.append(eafs)

    # make Subscribe entries
    j = 0
    for eventGroup in eventGroups:
        ea = SDEntry_EventGroup()
        ea.type = 0x06 #Subscribe
        ea.index_1=j
        ea.index_2=0x0
        ea.n_opt_2=0x0
        ea.srv_id = srv_id
        ea.inst_id = 0x0013
        ea.major_ver = major_ver
        ea.ttl = ttl
        ea.res = 0
        ea.cnt = 1
        ea.eventgroup_id = eventGroup
        oa = SDOption_IP4_EndPoint()
        oa.type = 4 #IP4 Endpoint
        oa.addr = network_settings.FUSION_IP
        oa.l4_proto = 17    #UDP
        oa.port = network_settings.UDP_FUSION_PORT
        ea.n_opt_1=0x1
        oa_list.append(oa)
        ea_list.append(ea)
        j += 1
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea_list)
    sd.set_optionArray(oa_list)
    findservice_subscribe = i/u/sip/sd

    send(findservice_subscribe)

def verify_entry_type(sd_data, expect_type, expect_ttl):
    """
    Verify entry types of sd data.
    """
    try:
        sd = SD(sd_data[len(SOMEIP()):len(sd_data)])
        assert len(sd.entry_array) == 1
        for entry in sd.entry_array:
            assert entry.ttl == expect_ttl and entry.type == expect_type
    except (ValueError, AttributeError):
        print('Not a SD packet...')
        print(repr(sd_data))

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

@pytest.fixture(name="unicast_udp_fusion_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00263")
def test_receive_multientry_sd_message(unicast_sd_sock, multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Send SD message with FindService entry, Subscribe entry and invalid Subscribe entry(invalid event group id)
    '''
    test_step = 'Send SD message with multiple entries'
    assert control_channel.get_message(1, 1) == TestCommand.START # start the test
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER # offer service started
    data = utils.get_sd(multicast_sd_sock)
    print('Offer received!')
    print(test_step)
    event_group_id_list = [0x01,0x00]
    # Send FindService, Subscribe, invalid Subscribe in a SD message.
    send_findservice_and_subscribe(utils.protocol_type.UDP, settings, event_group_id_list)
    test_step = 'Receive SD messages in the expected order and verify entry types'
    print(test_step)
    expect_ttls = [10, 23, 0]
    expect_types = [0x01, 0x07, 0x07]
    # Verify entry types of unicast offer & SubscribeACK & SubscribeNACK
    for expect_type, expect_ttl in zip(expect_types, expect_ttls):
        try:
            data = utils.get_sd(unicast_sd_sock)
            print(data)
            verify_entry_type(data, expect_type, expect_ttl)
        except socket.timeout:
            assert False
    
