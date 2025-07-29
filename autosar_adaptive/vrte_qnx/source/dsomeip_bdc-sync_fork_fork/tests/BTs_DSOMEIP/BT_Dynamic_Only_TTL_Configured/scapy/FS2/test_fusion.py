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

import os
import sys
import pytest
import time

# Common network settings for radar/fusion
import network_settings
from enum import Enum
from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_test_only_ttl_configured_Fusion():
    pass

class TestCommand(str, Enum):
    START_TEST = 'S'
    SEND_SUBSCRIBE = '1'
    SEND_UNSUBSCRIBE = '2'
    SEND_NOTIFICATION_SETUP = '3'
    FIND_SERVICE = '4'
    EXIT = 'E'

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
    session_id = 1
 
    """
    Time definition according to the model
    """
    max_delay = 0.2

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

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

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB")
def test_subscribe(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    assert control_channel.get_message(1) == TestCommand.START_TEST
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1,1) == TestCommand.SEND_SUBSCRIBE
    event_groups = [0x01, 0x02, 0x03, 0x04]
    for event_group in event_groups:
        test_step = 'Receive Subscribe for eventgroup '+hex(event_group)
        data = utils.get_sd(unicast_sd_sock)
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)

@order(2)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00502")
def test_subscribe_after_offer_serice_with_only_ttl_configured(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    start = time.monotonic()
    event_groups = [0x01, 0x02, 0x03, 0x04]
    for event_group in event_groups:
        test_step = 'Receive Subscribe for eventgroup '+hex(event_group)
        data = utils.get_sd(unicast_sd_sock)
        end = time.monotonic()
        assert end - start < settings.max_delay
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings)