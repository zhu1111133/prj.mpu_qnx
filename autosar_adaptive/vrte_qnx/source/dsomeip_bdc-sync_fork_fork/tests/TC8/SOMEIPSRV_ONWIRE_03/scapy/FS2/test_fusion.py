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
class someipsrv_onwire_03_tester():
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
    When generating a response message, the server has to copy the Request ID from the request to the response message.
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
    utils.receive_sd_message(srv_id, inst_id, entry_type, ttl, unicast_sd_sock, 20)


    # Call TestFieldUINT8(Getter)
    test_step = 'Send Request for TestFieldUINT8(Service ID=0xff01, Method ID=0x0026)'
    srv_id = 0xff01
    m_id = 0x0026
    c_id = 0x0003
    session_id = settings.session_id
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None), srv_id)

    port = network_settings.FF01_0001_UDP_PORT
    utils.send_message(data, utils.protocol_type.UDP, settings, ff01_0001_udp_port_sock, port)


    # Receive Response
    test_step = 'Receive Response message'
    c_id = 0x0003
    data = utils.get_message(ff01_0001_udp_port_sock, utils.protocol_type.UDP)
    test_step = 'Verify that Request ID in SOME/IP Response message is equal to Request ID in Request message'
    ret = ( utils.check_client_id(data, c_id) and utils.check_session_id(data, session_id) )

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
