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
import time
import pytest
from utils import serv_sock_utils

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils

#from utils.serv_sock_utils import *

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_test_only_ttl_configured_Radar():
    pass

class settings:
    """
    Settings class.
    """

    # Setup sd sockets
    sd_server_address_multicast = ('224.244.224.245', network_settings.SD_PORT)
    sd_server_address_unicast = ('192.168.111.11', network_settings.SD_PORT)
    sd_sock_multicast = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sd_sock_unicast = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sd_sock_multicast.bind(sd_server_address_multicast)
    sd_sock_unicast.bind(sd_server_address_unicast)

    # Tell the operating system to add the socket to
    # the sd group on all interfaces.
    group = socket.inet_aton(network_settings.MULTICAST_GROUP)
    mreq = struct.pack('4sL', group, socket.INADDR_ANY)
    sd_sock_multicast.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)

    # Setup fusion sockets
    fusion_sock_unicast = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    fusion_sock_unicast.bind(('192.168.111.11', network_settings.UDP_FUSION_PORT))


    # Setup fusion sockets
    fusion_sock_unicast = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    fusion_sock_unicast.bind(('192.168.111.11', network_settings.UDP_FUSION_PORT))

    fusion_sock_multicast = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    fusion_sock_multicast.bind(('224.244.224.245', network_settings.UDP_FUSION_PORT))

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
    event1Counter = 1
    event3000Counter = 1000
 
    """
    Time definition according to the model
    """
    repetition_base_delay = 2  # value from model when the offer should come if SOMEIP_Sd enter in Repetition Phase
    service_offer_cyclic_delay = 1 # value set acording to the model
    initial_delay_min = 8 # value set acording to the model 
    initial_delay_max = 12 #value set acording to the model
    error_margin = 1


@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    yield s
    del s

@pytest.fixture
def get_setup():
    return settings()

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------