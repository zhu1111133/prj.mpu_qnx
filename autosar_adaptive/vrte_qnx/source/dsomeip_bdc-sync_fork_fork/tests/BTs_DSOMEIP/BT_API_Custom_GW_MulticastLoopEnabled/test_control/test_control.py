# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
#
#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
TestClientServerSameMachine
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
class someip_dynamic_custom_GW_MulticastLoopEnabled():
    pass

class TestCommandServer(str, Enum):
    OFFER                    = '1'
    SEND_BRAKE_EVENT         = '2'
    SEND_PARKING_BRAKE_EVENT = '3'
    QUIT                     = 'Q'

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

@pytest.fixture(name="control_channel_client2", scope="module", autouse=True)
def fixture_control_channel_client2():
    s = client_sock_utils.ClientSock('192.168.111.10', 31337)
    yield s
    del s


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_send_offer_and_find_services(control_channel_server, control_channel_client, control_channel_client2):

    # Send find
    control_channel_client.send_message(TestCommandClient.FIND)
    assert control_channel_client.get_message(1,5) == TestCommandClient.FIND
    control_channel_client2.send_message(TestCommandClient.FIND)
    assert control_channel_client2.get_message(1,5) == TestCommandClient.FIND

    # Send offer
    control_channel_server.send_message(TestCommandServer.OFFER)
    assert control_channel_server.get_message(1,5) == TestCommandServer.OFFER    

@order(2)
def test_multicast_loop_enable(control_channel_client2):

    # multicast_loop set to true
    # <MACHINE-DESIGN>
    #   <SHORT-NAME>MachineDesign_MA1</SHORT-NAME>
    #   <ADMIN-DATA>
    #     <SDGS>
    #       <SDG GID="DSOMEIP-CONFIG">
    #         <SD GID="multicast_loop">true</SD>
    #       </SDG>
    #     </SDGS>
    #   </ADMIN-DATA>

    # Waiting for confirmation that handler is available from the client which is on the same machine as server
    assert int.from_bytes(control_channel_client2.get_byte_array(1, 1), 'little', signed=False) == 1

@order(3)
def test_send_subscribe_and_events(control_channel_server, control_channel_client, control_channel_client2):

    # Send subscribe
    control_channel_client.send_message(TestCommandClient.SUBSCRIBE)
    assert control_channel_client.get_message(1,1) == TestCommandClient.SUBSCRIBE
    control_channel_client2.send_message(TestCommandClient.SUBSCRIBE)
    command = control_channel_client2.get_message(1,1)
    while command != TestCommandClient.SUBSCRIBE:
        command = control_channel_client2.get_message(1,1)
    assert command == TestCommandClient.SUBSCRIBE

    # Send events
    control_channel_server.send_message(TestCommandServer.SEND_BRAKE_EVENT)
    assert control_channel_server.get_message(1,1) == TestCommandServer.SEND_BRAKE_EVENT
    control_channel_server.send_message(TestCommandServer.SEND_PARKING_BRAKE_EVENT)
    assert control_channel_server.get_message(1,1) == TestCommandServer.SEND_PARKING_BRAKE_EVENT


@order(4)
def test_close_clients_and_server(control_channel_server, control_channel_client, control_channel_client2):
    time.sleep(0.2)
    control_channel_client.send_message(TestCommandClient.QUIT)
    assert control_channel_client.get_message(1,1) == TestCommandClient.QUIT
    control_channel_client2.send_message(TestCommandClient.QUIT)
    command = control_channel_client2.get_message(1,1) == TestCommandClient.QUIT
    # test_step = 'Flush control_channel_client2 socket because client2 send more than one confirmations from availability handler'
    while command != 'Q' :
        command = control_channel_client2.get_message(1,1)
    assert command == 'Q'

    control_channel_server.send_message(TestCommandServer.QUIT)
    assert control_channel_server.get_message(1,1) == TestCommandServer.QUIT