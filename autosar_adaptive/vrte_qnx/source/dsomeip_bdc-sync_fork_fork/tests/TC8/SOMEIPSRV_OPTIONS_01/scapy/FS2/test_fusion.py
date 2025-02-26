# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2024 by DENSO CORPORATION. All rights reserved.
#
#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

"""
Tester
"""

import os
import sys
import socket
import struct
import pytest
from scapy.fields import RawVal

# Common network settings
import network_settings

from utils import utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someipsrv_options_01_tester():
    pass

class settings:
    """
    Settings class.
    """

    """
    IP Identification fields
    """
    next_sd_id = 1

    """
    SOMEIP session id
    """
    session_id = 1
    sd_session_id = 0

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_unicast_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="fff0_0001_udp_port_sock", scope="module")
def fixture_fff0_0001_udp_port_sock():
    sock = sockets.udp_socket_class(network_settings.fff0_0001_udp_port_address)
    yield sock.socket
    del sock

@pytest.fixture(name="ff01_0001_udp_port_sock", scope="module")
def fixture_ff01_0001_udp_port_sock():
    sock = sockets.udp_socket_class(network_settings.ff01_0001_udp_port_address)
    yield sock.socket
    del sock

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_run(multicast_sd_sock, fff0_0001_udp_port_sock, unicast_sd_sock, ff01_0001_udp_port_sock):
    '''
    Test Design
    -----------
    The Length field of the IPv4 Endpoint Option shall be set to 0x0009
    '''

    # Receive Offer Service
    test_step = 'Receive Offer Service from DUT(Service ID=0xfff0, Instance ID=0x0001)'
    utils.receive_offerservice_for_dut_control_service(multicast_sd_sock)


    # Call ServerServiceActivate
    test_step = 'Send Request for ServerServiceActivate(Service ID=0xff01, Instance ID=0x0001)'
    payload = bytearray([0xff,0x01,0x00,0x01,0x00,0x01])
    utils.call_server_service_activate(fff0_0001_udp_port_sock, settings, payload)


    # Receive Offer Service
    test_step = 'Receive Offer Service from DUT(Service ID=0xff01, Instance ID=0x0001)'
    srv_id = 0xff01
    inst_id = 0x0001
    entry_type = 0x01
    ttl = 10
    utils.receive_sd_message(srv_id, inst_id, entry_type, ttl, multicast_sd_sock)


    # Send Find Service
    test_step = 'Send Find Service to DUT(Service ID=0xff01, Instance ID=0x0001)'
    srv_id = 0xff01
    inst_id = 0x0001
    ttl = 60
    utils.send_findservice(srv_id, inst_id, ttl, utils.protocol_type.UDP, settings, multicast_sd_sock)


    # Receive Unicast Offer Service
    test_step = 'Receive Unicast Offer Service from DUT(Service ID=0xff01, Instance ID=0x0001)'
    srv_id = 0xff01
    inst_id = 0x0001
    entry_type = 0x01
    ttl = 10
    sd_data, someip_data = utils.receive_sd_message(srv_id, inst_id, entry_type, ttl, unicast_sd_sock, 20)

    test_step = 'Verify that Length field of IPv4 Endpoint Option in the Offer Service message is 0x0009'
    option_length = 0x0009
    ret = utils.check_option_length(sd_data, option_length)
    assert ret == True


    # Call ServerServiceDeactivate
    test_step = 'Send Request for ServerServiceDeactivate(Service ID=0xff01, Instance ID=0x0001)'
    payload = bytearray([0xff,0x01,0x00,0x01,0x00,0x01])
    utils.call_server_service_deactivate(fff0_0001_udp_port_sock, settings, payload)


    # Receive Stop Offer Service
    test_step = 'Receive Stop Offer Service from DUT(Service ID=0xff01, Instance ID=0x0001)'
    srv_id = 0xff01
    inst_id = 0x0001
    entry_type = 0x01
    ttl = 0
    utils.receive_sd_message(srv_id, inst_id, entry_type, ttl, multicast_sd_sock)
