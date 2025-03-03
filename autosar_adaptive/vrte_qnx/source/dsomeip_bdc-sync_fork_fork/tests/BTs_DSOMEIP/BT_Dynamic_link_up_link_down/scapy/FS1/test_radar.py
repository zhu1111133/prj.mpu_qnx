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
    offer_timeout = initial_wait + 4 * margin_error
    reset_time = None

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
    EXIT = 'E'

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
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

@pytest.fixture(name="ssh_client", scope="module", autouse=True)
def fixture_ssh_client():
    session = paramiko.SSHClient()
    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    session.connect(hostname=network_settings.RADAR_IP,
                    username='root',
                    password='root')
    yield session
    session.close()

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
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00133,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_EXT_0000103,PRS_SOMEIPSD_EXT_0000104,PRS_SOMEIPSD_00751,TPS_MANI_03012")
def test_link_down_link_up(ssh_client):

    test_step = 'Find OS name '
    os_name = get_os_info(ssh_client).name
    down_time: int = 2

    test_step = 'Define commands needed to be run in ssh'
    if os_name != 'QNX':
        commands = f'ifconfig eth1 down ; ifconfig ; sleep {down_time}  ; ifconfig eth1 192.168.111.10 up'
    else:
        commands = f'ifconfig vt1 down ; ifconfig ; sleep {down_time}  ; ifconfig vt1 192.168.111.10 up'

    _, _, stderr = ssh_client.exec_command(commands) # test PRS_SOMEIPSD_EXT_0000103/0104
    test_step = 'Start countdown'
    # it takes roughly 1 second after the sleep is over for gateway to resume
    settings.reset_time = time.time() + down_time  + 1
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')
        pytest.fail('ERROR! Interface was not set down!')


@order(3)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00133,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_EXT_0000104,PRS_SOMEIPSD_00751,TPS_MANI_03012")
def test_initial_wait_after_link_down_link_up(multicast_sd_sock):
    delay = 0
    data = utils.get_sd(multicast_sd_sock, settings.offer_timeout)
    utils.verify_offer(data, utils.protocol_type.UDP) # test PRS_SOMEIPSD_EXT_0000104
    end = time.time()
    test_step = 'Stop countdown'
    delay = end - settings.reset_time
    test_step = 'Test if initial wait phase correspond to the configuration'
    assert delay > settings.initial_wait - settings.margin_error and delay < settings.initial_wait + settings.margin_error
