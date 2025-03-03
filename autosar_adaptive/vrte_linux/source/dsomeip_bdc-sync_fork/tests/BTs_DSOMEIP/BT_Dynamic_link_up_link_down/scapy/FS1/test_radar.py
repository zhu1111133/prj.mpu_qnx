# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import socket
import struct
import pytest
import paramiko
import time
from typing import List, NamedTuple, Optional, Callable
from enum import Enum
# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst


class someip_dynamic_link_down_link_up_radar():
    pass


class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str


class settings:
    """
    Settings class.
    """

    # Set direction of messages send
    msg_source = utils.source.FUSION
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
    session_id = 1
    sd_session_id = 0

    """
    Initial wait and margin error
    """
    initial_wait = 10
    margin_error = initial_wait / 5

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
    EXIT = 'E'

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 1) == TestCommand.EXIT
    del s

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

def get_os_info(session):
    """Get os info and return an instance of class OsInfo."""
    _, stdout, _ = session.exec_command("uname -sr", get_pty=False)
    info = stdout.readline()
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info


# ------------------------------------------------------------------------------
#                                 Tests
# ------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    test_step = 'Receive Offer Service'
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 2) == TestCommand.SEND_OFFER
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)


@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00133,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_00434,PRS_SOMEIPSD_00751")
def test_after_link_down_link_up_initial_wait():

    test_step = 'Define variables needed to connect to ssh using paramiko'
    host = network_settings.RADAR_IP
    username = "root"
    password = "root"
    session = paramiko.SSHClient()

    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    test_step = 'Connect to ssh using paramiko'
    session.connect(hostname=host,
                    username=username,
                    password=password)

    test_step = 'Find OS name '
    os_name = get_os_info(session).name

    test_step = 'Define commands needed to be run in ssh'
    if os_name != 'QNX':
        commands = 'ifconfig eth1 down ; ifconfig ; sleep 2 ; ifconfig eth1 192.168.111.10 up'
    else:
        commands = 'ifconfig vt1 down ; ifconfig ; sleep 2 ; ifconfig vt1 192.168.111.10 up'

    test_step = 'Execute commands defined above'
    stdin, stdout, stderr = session.exec_command(commands)
    print(stdout.read().decode())
    err = stderr.read().decode()
    if err:
        print(err)

    test_step = 'Close connection'
    session.close()


@order(3)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00133,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_00434,PRS_SOMEIPSD_00751")
def initial_wait_after_link_down_link_up(multicast_sd_sock, control_channel):
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')
    delay = 0.2
    while delay < 5:
        test_step = 'Start a monotonic clock to test initial wait timing'
        start = time.monotonic()
        data = utils.get_sd(multicast_sd_sock)
        end = time.monotonic()
        delay = end - start
    utils.verify_offer(data, utils.protocol_type.UDP)
    test_step = 'Test if initial wait phase correspond to the configuration'
    assert delay > settings.initial_wait - settings.margin_error and delay < settings.initial_wait + settings.margin_error
