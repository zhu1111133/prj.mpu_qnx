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
class someipsrv_rpc_02_tester():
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

@pytest.fixture(name="ff02_0001_tcp_port_sock", scope="module")
def fixture_ff02_0001_tcp_port_sock():
    sock = sockets.tcp_socket_class(network_settings.ff02_0001_tcp_port_address)
    yield sock.socket
    del sock

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_run(multicast_sd_sock, unicast_sd_sock, fff0_0001_udp_port_sock, ff01_0001_udp_port_sock, ff02_0001_tcp_port_sock):
    '''
    Test Design
    -----------
    The client and server shall use a single TCP connection for all methods, events, and notifications of a service instance. NOTE: This test is for Notifications.
    '''

    # Receive Offer Service
    test_step = 'Receive Offer Service from DUT(Service ID=0xfff0, Instance ID=0x0001)'
    utils.receive_offerservice_for_dut_control_service(multicast_sd_sock)


    # Call ServerServiceActivate
    test_step = 'Send Request for ServerServiceActivate(Service ID=0xff02, Instance ID=0x0001)'
    payload = bytearray([0xff,0x02,0x00,0x01,0x00,0x01])
    utils.call_server_service_activate(fff0_0001_udp_port_sock, settings, payload)


    # Receive Offer Service
    test_step = 'Receive Offer Service from DUT(Service ID=0xff02, Instance ID=0x0001)'
    srv_id = 0xff02
    inst_id = 0x0001
    entry_type = 0x01
    ttl = 10
    utils.receive_sd_message(srv_id, inst_id, entry_type, ttl, multicast_sd_sock)


    # Send Find Service
    test_step = 'Send Find Service to DUT(Service ID=0xff02, Instance ID=0x0001)'
    srv_id = 0xff02
    inst_id = 0x0001
    ttl = 60
    utils.send_findservice(srv_id, inst_id, ttl, utils.protocol_type.UDP, settings, multicast_sd_sock)


    # TCP Socket Connect 
    ff02_0001_tcp_port_sock.connect(network_settings.ff02_0001_tcp_port_connect_address)


    # Send Subscribe
    test_step = 'Send Subscribe to DUT(Service ID=0xff02, Instance ID=0x0001)'
    srv_id = 0xff02
    inst_id = 0x0001
    ttl = 60
    event_group_id = 0x02
    port = network_settings.FF02_0001_TCP_PORT
    utils.send_subscribe(srv_id, inst_id, ttl, event_group_id, port, utils.protocol_type.TCP, settings, unicast_sd_sock, None, 0x01, False)


    # Receive Subscribe Ack
    test_step = 'Receive Subscribe Ack from DUT(Service ID=0xff02, Instance ID=0x0001)'
    srv_id = 0xff02
    inst_id = 0x0001
    entry_type = 0x07
    ttl = 60
    utils.receive_sd_message(srv_id, inst_id, entry_type, ttl, unicast_sd_sock, 10)


    # Call triggerEventUINT8Reliable
    test_step = 'Send Request for triggerEventUINT8Reliable(Service ID=0xff02, Method ID=0x0005)'
    srv_id = 0xff02
    m_id = 0x0005
    c_id = 0x0000
    payload = bytearray([0x00,0x00,0x00,0x02,0x00,0x01])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x01, payload), srv_id)

    port = network_settings.FF01_0001_UDP_PORT
    utils.send_message(data, utils.protocol_type.UDP, settings, ff01_0001_udp_port_sock, port)


    # Receive Event
    test_step = 'Receive Event message'
    srv_id = 0xff02
    retcode = 0x00 # SOMEIP_RET_CODE_E_OK
    event_id = 0x03
    receive_retry_cnt = 10
    cnt = 0
    ret = False
    while ((ret == False) and (cnt < receive_retry_cnt)):  # Avoid field event
        data = utils.get_message(ff02_0001_tcp_port_sock, utils.protocol_type.TCP)
        test_step = 'Verify that Service ID of the Event message is 0xff02'
        test_step = 'Verify that Return Code of the Event message is SOMEIP_RET_CODE_E_OK'
        test_step = 'Verify that Event ID of the Event message is 0x03'
        ret = ( utils.check_srv_id(data, srv_id) and utils.check_retcode(data, retcode) and utils.check_event_id(data, event_id) )
        cnt = cnt + 1

    assert ret == True


    # Call ServerServiceDeactivate
    test_step = 'Send Request for ServerServiceDeactivate(Service ID=0xff02, Instance ID=0x0001)'
    payload = bytearray([0xff,0x02,0x00,0x01,0x00,0x01])
    utils.call_server_service_deactivate(fff0_0001_udp_port_sock, settings, payload)


    # Receive Stop Offer Service
    test_step = 'Receive Stop Offer Service from DUT(Service ID=0xff02, Instance ID=0x0001)'
    srv_id = 0xff02
    inst_id = 0x0001
    entry_type = 0x01
    ttl = 0
    utils.receive_sd_message(srv_id, inst_id, entry_type, ttl, multicast_sd_sock)
