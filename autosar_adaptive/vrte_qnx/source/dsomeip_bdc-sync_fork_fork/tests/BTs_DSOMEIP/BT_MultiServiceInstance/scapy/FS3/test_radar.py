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
import struct
import pytest

# Specific network settings for radar/fusion
import network_settings.multiple_machines

# Common network settings for radar/fusion
import network_settings.multiple_machines
from utils import serv_sock_utils
from enum import Enum

from lib.marks import rqm_id, tests
from utils import utils

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_MultiServiceInstance():
    pass

class TestCommand(str, Enum):
    START_CLIENT = 'C'
    START_SERVER = 'S'
    SEND_OFFER_CONTROL = '1'
    SEND_FIND = '2'
    SEND_SUBSCRIBE = '3'
    SEND_EVENT = '4'
    RECEIVED_EVENT = '5'
    SEND_OFFER_CONTROL2 = '6'
    SEND_FIND2 = '7'
    SEND_SUBSCRIBE2 = '8'
    SEND_EVENT2 = '9'
    EXIT_CLIENT = 'X'
    EXIT_SERVER = 'E'

class settings:
    """
    Settings class.
    """

@pytest.fixture
def get_setup():
    return settings()

@pytest.fixture(name="control_channel_client", scope="module")
def fixture_control_channel_client():
    s = serv_sock_utils.ServSock('192.168.111.12', 31338)
    yield s
    assert s.get_message(1, 3) == TestCommand.EXIT_CLIENT
    del s

@pytest.fixture(name="control_channel_server", scope="module")
def fixture_control_channel_server():
    s = serv_sock_utils.ServSock('192.168.111.12', 31337)
    yield s
    assert s.get_message(1, 3) == TestCommand.EXIT_SERVER
    del s

#Address for send_command() function
command_helper_address=(network_settings.multiple_machines.APP_FUSION_IP1,network_settings.multiple_machines.CMD_FUSION_PORT)

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB")
def test_start_machines(control_channel_client, control_channel_server):
    '''
    Test Design
    -----------

    Wait for radar and fusion to start
    '''
    test_step = 'Wait for client app to start'
    msg = control_channel_client.get_message()
    assert TestCommand(msg) == TestCommand.START_CLIENT

    test_step = 'Wait for server app to start'
    msg = control_channel_server.get_message()
    assert msg == TestCommand.START_SERVER


@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00138,PRS_SOMEIP_00162,PRS_SOMEIPSD_00238,PRS_SOMEIPSD_00239")
def test_primary(control_channel_client):
    '''
    Test Design
    -----------

    Test primary instance.
    '''
    test_step = 'Test primary instance'
    print("Send Offer")
    control_channel_client.send_message(TestCommand.SEND_OFFER_CONTROL)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_OFFER_CONTROL

    print("Send Find")
    control_channel_client.send_message(TestCommand.SEND_FIND)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_FIND

    print("Send Subscribe")
    control_channel_client.send_message(TestCommand.SEND_SUBSCRIBE)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_SUBSCRIBE
    
    print("Send Event")
    control_channel_client.send_message(TestCommand.SEND_EVENT)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_EVENT

    print("Receive event")
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.RECEIVED_EVENT


@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00138,PRS_SOMEIP_00162,PRS_SOMEIPSD_00238,PRS_SOMEIPSD_00239")
def test_secondary(control_channel_client, control_channel_server):
    '''
    Test Design
    -----------

    Test secondary instance.
    '''
    
    test_step = 'Test secondary instance'

    print("Send Offer secondary")
    control_channel_client.send_message(TestCommand.SEND_OFFER_CONTROL2)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_OFFER_CONTROL2

    print("Send Find secondary instance")
    control_channel_client.send_message(TestCommand.SEND_FIND2)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_FIND2

    print("Send Subscribe to secondary instance")
    control_channel_client.send_message(TestCommand.SEND_SUBSCRIBE2)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_SUBSCRIBE2

    print("Send Event from secondary instance")
    control_channel_client.send_message(TestCommand.SEND_EVENT2)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_EVENT2

    print("Receive event from secondary instance")
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.RECEIVED_EVENT

    control_channel_client.send_message(TestCommand.EXIT_CLIENT)
    control_channel_server.send_message(TestCommand.EXIT_SERVER)

