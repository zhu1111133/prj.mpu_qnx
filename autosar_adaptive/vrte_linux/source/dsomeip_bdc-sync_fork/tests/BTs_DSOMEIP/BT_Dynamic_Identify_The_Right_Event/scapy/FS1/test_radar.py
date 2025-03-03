########################################################################################################################
#
# Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
#
########################################################################################################################
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import socket
import struct
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Dynamic_Identify_The_Right_Event_client():
    pass


class settings:
    """
    Settings class.
    """

    # Setup multicast socket
    server_address = ('', network_settings.SD_PORT)
    multicast_sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    multicast_sock.bind(server_address)

    # Tell the operating system to add the socket to
    # the sd group on all interfaces.
    group = socket.inet_aton(network_settings.MULTICAST_GROUP)
    mreq = struct.pack('4sL', group, socket.INADDR_ANY)
    multicast_sock.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)

    # Setup fusion socket
    fusion_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    radar_address = (network_settings.RADAR_IP,network_settings.TCP_RADAR_PORT)
    fusion_address = (network_settings.FUSION_IP,network_settings.TCP_FUSION_PORT)
    fusion_sock.bind(fusion_address)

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
    event3000Counter = 1000


@pytest.fixture
def get_setup():
    return settings()

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


