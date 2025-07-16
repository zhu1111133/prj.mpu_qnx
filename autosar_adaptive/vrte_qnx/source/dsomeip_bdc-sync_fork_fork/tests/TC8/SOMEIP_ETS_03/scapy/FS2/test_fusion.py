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
class someip_ets_03_tester():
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

@pytest.fixture(name="fff0_0001_udp_port_sock", scope="module")
def fixture_fff0_0001_udp_port_sock():
    sock = sockets.udp_socket_class(network_settings.fff0_0001_udp_port_address)
    yield sock.socket
    del sock

@pytest.fixture(name="ff00_0001_udp_port_sock", scope="module")
def fixture_ff00_0001_udp_port_sock():
    sock = sockets.udp_socket_class(network_settings.ff00_0001_udp_port_address)
    yield sock.socket
    del sock

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_run(multicast_sd_sock, fff0_0001_udp_port_sock, ff00_0001_udp_port_sock):
    '''
    Test Design
    -----------
    Check that the DUT strips the payload of the array to the array length when the array length is shorter then the actual array.
    '''

    # Receive Offer Service
    test_step = 'Receive Offer Service from DUT(Service ID=0xfff0, Instance ID=0x0001)'
    utils.receive_offerservice_for_dut_control_service(multicast_sd_sock)


    # Call ServerServiceActivate
    test_step = 'Send Request for ServerServiceActivate(Service ID=0xff00, Instance ID=0x0001)'
    payload = bytearray([0xff,0x00,0x00,0x01,0x00,0x01])
    utils.call_server_service_activate(fff0_0001_udp_port_sock, settings, payload)


    # Receive Offer Service
    test_step = 'Receive Offer Service from DUT(Service ID=0xff00, Instance ID=0x0001)'
    srv_id = 0xff00
    inst_id = 0x0001
    entry_type = 0x01
    ttl = 10
    utils.receive_sd_message(srv_id, inst_id, entry_type, ttl, multicast_sd_sock)


    # Call echoUINT8Array
    test_step = 'Create SOME/IP Message with array length shorter then the actual array'
    srv_id = 0xff00
    m_id = 0x0009
    c_id = 0x0005
    send_payload = bytearray([0x00, 0x00, 0x00, 0x02,
                              0x0a, 0x0b, 0x0c, 0x0d])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, send_payload), srv_id)

    test_step = 'Send Request for echoUINT8Array(Service ID=0xff00, Method ID=0x0009)'
    port = network_settings.FF00_0001_UDP_PORT
    utils.send_message(data, utils.protocol_type.UDP, settings, ff00_0001_udp_port_sock, port)


    # Receive Response
    test_step = 'Receive Response message'
    data = utils.get_message(ff00_0001_udp_port_sock, utils.protocol_type.UDP)
    test_step = 'Verify that Response message has stripped payload'
    expected_payload = bytearray([0x00, 0x00, 0x00, 0x02,
                                  0x0a, 0x0b])
    assert data.load == expected_payload


    # Call ServerServiceDeactivate
    test_step = 'Send Request for ServerServiceDeactivate(Service ID=0xff00, Instance ID=0x0001)'
    payload = bytearray([0xff,0x00,0x00,0x01,0x00,0x01])
    utils.call_server_service_deactivate(fff0_0001_udp_port_sock, settings, payload)


    # Receive Stop Offer Service
    test_step = 'Receive Stop Offer Service from DUT(Service ID=0xff00, Instance ID=0x0001)'
    srv_id = 0xff00
    inst_id = 0x0001
    entry_type = 0x01
    ttl = 0
    utils.receive_sd_message(srv_id, inst_id, entry_type, ttl, multicast_sd_sock)
