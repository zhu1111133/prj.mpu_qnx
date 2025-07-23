# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
Test Radar Empty Event
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
from audioop import mul
import os
import sys
import socket
import struct
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_emptyevent_radar():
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
    event3000Counter = 1000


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

@pytest.fixture(name="unicast_tcp_fusion_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address)
    yield sock.socket
    del sock

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIPSD_00845")
def test_receive_offerservice(multicast_sd_sock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP, major_ver=2, minor_ver=1)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)
	
	
@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIPSD_00845")
def test_send_subscribe(unicast_sd_sock, unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Group with zero-payload event, waits for Subscribe ACK
    '''
    event_group = 12
    test_step = 'Send Subscribe eventgroup 12'
    utils.send_subscribe(event_group, 23, utils.protocol_type.TCP, settings, major_ver=2, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 12'
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
 
    test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
    utils.verify_subscribeAck(data, event_group, settings, major_ver=2)
 

@order(4)
@tests("SC_DSOMEIP_LIB")
def test_notify(unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Waits for zero-payload event notifications from radar after being previously subscribed.

    This should be supported according to AR21-11 SOMEIP Protocol specification:

        4.1.2.10 Payload [variable size]
        
        In the payload field the parameters are carried. The serialization of the parameters will
        be specified in the following section.
        The size of the SOME/IP payload field depends on the transport protocol used. With
        UDP the SOME/IP payload shall be between 0 and 1400 Bytes.
    '''
    test_step = 'Receive event notifications from eventgroup: 12'
    print(test_step)
    data = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data))

    event = 12
    payload = bytearray([])

    assert event == data.event_id
    eventPayload = data.payload
    assert (len(eventPayload) == len(payload))
    test_step = 'Verify Notification message '+hex (event)
    print(test_step + ' at index '+str(data))
    utils.verify_message(data, utils.someip_msg_info(event, 0x00, 0, 0x02, payload), iface_ver=2)
