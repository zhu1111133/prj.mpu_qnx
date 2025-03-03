########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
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

# Specific network settings for radar/fusion
import network_settings.multiple_machines

import socket

from lib.marks import rqm_id, tests
from utils import utils

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_MultiServiceInstance():
    pass


class settings:
    """
    Settings class.
    """

    # Setup sd sockets
    # As only SD sockets use SD_PORT and is the source port, only on that port are sent and receive all SD Messages
    sd_server_address_multicast = (network_settings.multiple_machines.MULTICAST_GROUP, network_settings.multiple_machines.SD_PORT)
    sd_server_address_unicast = (network_settings.multiple_machines.APP_FUSION_IP2, network_settings.multiple_machines.SD_PORT)
    sd_sock_multicast = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sd_sock_unicast = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sd_sock_multicast.bind(sd_server_address_multicast)
    sd_sock_unicast.bind(sd_server_address_unicast)

    # Tell the operating system to add the socket to
    # the sd group on all interfaces.
    group = socket.inet_aton(network_settings.multiple_machines.MULTICAST_GROUP)
    mreq = struct.pack('4sL', group, socket.INADDR_ANY)
    sd_sock_multicast.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)

    # Setup fusion sockets
    fusion_sock_unicast = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    fusion_sock_unicast.bind((network_settings.multiple_machines.APP_FUSION_IP2, network_settings.multiple_machines.UDP_FUSION_PORT))

    fusion_sock_multicast = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    fusion_sock_multicast.bind((network_settings.multiple_machines.MULTICAST_GROUP, network_settings.multiple_machines.UDP_FUSION_MULTICAST_PORT))

    # # Tell the operating system to add the socket to
    # # the multicast group on all interfaces.
    # group = socket.inet_aton(network_settings.multiple_machines.MULTICAST_GROUP)
    # mreq = struct.pack('4sL', group, socket.INADDR_ANY)
    fusion_sock_multicast.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)

    """
    Setup command socket
    """
    cmd_sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    cmd_sock.bind(('', network_settings.multiple_machines.CMD_RADAR_PORT))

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

@pytest.fixture
def get_setup():
    return settings()

#Address for send_command() function
command_helper_address=(network_settings.multiple_machines.APP_FUSION_IP1,network_settings.multiple_machines.CMD_FUSION_PORT)

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00138,PRS_SOMEIP_00162,PRS_SOMEIPSD_00238,PRS_SOMEIPSD_00239")
def test_receive_offerservice(get_setup):
    '''
    Test Design
    -----------

    Wait for the communication between Fusion and Radar to end.
    '''
    test_step = 'Check the return value of Helper'

    int_val = 0
    while int_val == 0 :
        int_val = utils.status_request(0x1234, settings, settings.cmd_sock, command_helper_address)

    assert int_val == 2
