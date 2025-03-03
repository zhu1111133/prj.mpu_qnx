# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
Test Fusion Empty Event
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.

from enum import Enum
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
class someip_dynamic_emptyevent_fusion():
    pass


class settings:
    """
    Settings class.
    """

    """
    IP Identification fields
    """
    next_sd_id = 1
    next_someip_id = 0xa000

    """
    SOMEIP session id
    """
    session_id = 0


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_radar_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_tcp_radar_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="radar_connection", scope="module")
def fixture_radar_connection(unicast_tcp_radar_sock):
    unicast_tcp_radar_sock.listen(2)
    old_timeout = unicast_tcp_radar_sock.gettimeout()
    unicast_tcp_radar_sock.settimeout(10)
    connection, _ = unicast_tcp_radar_sock.accept()
    unicast_tcp_radar_sock.settimeout(old_timeout)
    yield connection


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIPSD_00845")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data, major_ver=2, minor_ver=1)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock, major_ver=2, minor_ver=1)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'


@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,SWS_CM_80027,PRS_SOMEIPSD_00845")
def test_subscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for subscribe messages for zero-payload event and sends subscribe ack.
    '''
    expected_event_groups = {12: utils.protocol_type.TCP}
    utils.verify_subscribe_eventgroups(unicast_sd_sock, expected_event_groups, settings, setMajor=True, major_ver=2)
    time.sleep(1)


@order(4)
@tests("SC_DSOMEIP_LIB")
def test_send_notification(radar_connection):
    '''
    Test Design
    -----------

    Send zero-payload event.

    This should be supported according to AR21-11 SOMEIP Protocol specification:

        4.1.2.10 Payload [variable size]
        
        In the payload field the parameters are carried. The serialization of the parameters will
        be specified in the following section.
        The size of the SOME/IP payload field depends on the transport protocol used. With
        UDP the SOME/IP payload shall be between 0 and 1400 Bytes.
    '''
    test_step = 'Send event 12 (eventgroup 12) notification'
    payload = bytearray([])
    data = utils.create_message(utils.someip_msg_info(12, 0x00, settings.session_id, "NOTIFICATION", payload), iface_ver=2)
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    time.sleep(1)


@order(5)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,SWS_CM_80027,PRS_SOMEIPSD_00496,PRS_SOMEIPSD_00845")
def test_unsubscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for subscribe messages for zero-payload event.
    '''
    test_step = 'Send event 12 (eventgroup 12) notification'
    expected_event_groups = {12: utils.protocol_type.TCP}
    utils.verify_subscribe_eventgroups(unicast_sd_sock, expected_event_groups, settings, unsubscribe=True, setMajor=True, major_ver=2) # checks point 5 PRS_SOMEIPSD_00496
