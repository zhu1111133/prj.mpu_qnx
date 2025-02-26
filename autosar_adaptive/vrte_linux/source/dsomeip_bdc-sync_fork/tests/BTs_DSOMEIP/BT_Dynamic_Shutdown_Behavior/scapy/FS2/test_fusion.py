# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
TestServer
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.
import sys
import os
import pytest
import struct
import socket
from scapy.all import *
load_contrib('automotive.someip')

import network_settings

from utils import utils, serv_sock_utils, sockets
from lib.marks import rqm_id, tests

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst


class someip_dynamic_shutdown_behavior_fusion():
    pass


class settings:
    """
    Settings class.
    """

    # Set direction of messages send
    msg_source = utils.source.RADAR

    """
    IP Identification fields
    """
    next_sd_id = 1
    next_someip_id = 0xa000

    """
    SOMEIP session id
    """
    session_id = 0


@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    control_channel = serv_sock_utils.ServSock("192.168.111.10", 31339)
    yield control_channel
    del control_channel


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


# ------------------------------------------------------------------------------
#                                 Tests
# -----------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    time.sleep(2)
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service with an invalid type'
    utils.send_offerservice(utils.protocol_type.TCP,
                            settings, multicast_sd_sock, ttl=30, type=0x19)
    time.sleep(2)
    test_step = 'Listen on SD socket. If it comes find, OfferService of invalid type was ignored'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify find'
    utils.verify_find(data)
    test_step = 'Send the correct OfferService'
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted before receiving subscribe request'


@order(3)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    test_step = 'Verify subscribe requests for brakeEvent and parkingBrakeEvent and send Subscribe ACK.'
    expected_event_groups = {0x01: utils.protocol_type.TCP, 0x02: utils.protocol_type.TCP}
    utils.verify_subscribe_eventgroups(
        unicast_sd_sock, expected_event_groups, settings)
    test_step = 'Allow the client to process subscribe ACKs'
    data = control_channel.get_message()
    assert data == '1'


@order(4)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00429,PRS_SOMEIPSD_00435")
def test_send_stop_offer(control_channel: serv_sock_utils.ServSock, multicast_sd_sock):
    test_step = 'Send StopOffer service.'
    utils.send_offerservice(utils.protocol_type.TCP,
                            settings, multicast_sd_sock, ttl=00, type=0x19)
    test_step = 'Wait for client to confirm subscriptions are removed and send the "stop" message.'
    data = control_channel.get_message()
    assert data == '2'
