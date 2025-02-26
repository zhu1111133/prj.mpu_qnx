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
import pytest
from enum import Enum

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests

from utils import utils
from utils import sockets
from utils import client_sock_utils
import time
import paramiko
from utils import cpu_load_utils

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_custom_gw_multiple_deploy():
    pass

class TestCommandServer(str, Enum):
    OFFER       = '1'
    SEND_EVENTS = '2'
    QUIT        = 'Q'

class TestCommandClient(str, Enum):
    FIND      = '1'
    SUBSCRIBE = '2'
    QUIT      = 'Q'

@pytest.fixture(name="control_channel_server", scope="module", autouse=True)
def fixture_control_channel_server():
    s = client_sock_utils.ClientSock('192.168.111.10', 31338)
    yield s
    del s

@pytest.fixture(name="control_channel_client", scope="module", autouse=True)
def fixture_control_channel_client():
    s = client_sock_utils.ClientSock('192.168.111.11', 31338)
    yield s
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_receive_offerservice(control_channel_server, control_channel_client, cpu_load_radar, cpu_load_fusion):
    control_channel_server.send_message(TestCommandServer.OFFER)
    assert control_channel_server.get_message(1,30) == TestCommandServer.OFFER

    time.sleep(0.5)

    control_channel_client.send_message(TestCommandClient.FIND)
    assert control_channel_client.get_message(1,1) == TestCommandClient.FIND

    time.sleep(0.5)

    control_channel_client.send_message(TestCommandClient.SUBSCRIBE)
    assert control_channel_client.get_message(1,10) == TestCommandClient.SUBSCRIBE

    # Wait a little before sending events
    # to make sure all deployments have a client subscribed
    time.sleep(1)

    cpu_load_radar.start(event_name = "SENDING-EVENTS", delay=0.1)
    cpu_load_fusion.start(event_name = "RECV-EVENTS", delay=0.1)
    control_channel_server.send_message(TestCommandServer.SEND_EVENTS)
    assert control_channel_server.get_message(1,3600) == TestCommandServer.SEND_EVENTS

    control_channel_client.send_message(TestCommandClient.QUIT)
    assert control_channel_client.get_message(1,3600) == TestCommandClient.QUIT
    cpu_load_fusion.stop()
    cpu_load_radar.stop()

    # Give time for unsubscribe packets to arrive to the server before closing the server
    time.sleep(0.5)
    control_channel_server.send_message(TestCommandServer.QUIT)
    assert control_channel_server.get_message(1,1) == TestCommandServer.QUIT


