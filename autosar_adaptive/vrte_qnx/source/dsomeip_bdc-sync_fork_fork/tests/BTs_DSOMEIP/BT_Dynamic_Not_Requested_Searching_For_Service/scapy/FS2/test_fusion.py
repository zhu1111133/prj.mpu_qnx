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
import datetime
import time

# This acts in a similar way to radar, interacting with the fusion C++ application.


import pytest
import paramiko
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


class someip_dynamic_link_down_link_up_fusion():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_FIND_WITH_DELAY = '1'
    RECEIVED_OFFER = '2'
    SEND_STOP_FIND_SERVICE = '3'
    EXIT = 'E'

class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str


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
    Initial wait, down time and margin error
    """
    INITIAL_WAIT = 2
    MARGIN_ERROR = 0.5
    DOWN_TIME: int = 5

def get_os_info(session):
    """Get os info and return an instance of class OsInfo."""
    _, stdout, _ = session.exec_command("uname -sr", get_pty=False)
    info = stdout.readline()
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info


@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.10', 31339)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 10) == TestCommand.EXIT
    del s


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(
        network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock


@pytest.fixture(name="ssh_client", scope="module", autouse=True)
def fixture_ssh_client():
    session = paramiko.SSHClient()
    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    session.connect(hostname=network_settings.FUSION_IP,
                    username='root',
                    password='root')
    yield session
    session.close()

# ------------------------------------------------------------------------------
#                                 Tests
# ------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_EXT_0000205")
def test_service_seen_by_receiving_offer(multicast_sd_sock, control_channel: serv_sock_utils.ServSock, ssh_client):
    '''
    Test Design
    -----------

    Start test and send OfferService to be in Service Seen state
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    test_step = 'Send OfferService to trigger Service Seen state'
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock)

@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_EXT_0000205")
def test_start_find_service_after_link_down(control_channel: serv_sock_utils.ServSock, ssh_client, multicast_sd_sock):
    '''
    Test Design
    -----------

    Start FindService from fusion application while link is down and prove that after link up current state is Searching For Service
    '''
    test_step = 'Find OS name '
    os_name = get_os_info(ssh_client).name
    test_step = 'Define commands needed to be run in ssh'
    if os_name == "QNX":
        commands = f'ifconfig vt1 down ; ifconfig ; sleep {settings.DOWN_TIME} ; ifconfig vt1 192.168.111.11 up'
    else:
        commands = f'ifconfig eth1 down ; ifconfig ; sleep {settings.DOWN_TIME} ; ifconfig eth1 192.168.111.11 up'
    test_step = 'Trigger Send FindService from fusion app while link is down'
    control_channel.send_message(TestCommand.SEND_FIND_WITH_DELAY)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND_WITH_DELAY
    test_step = 'Trigger interface status down for 5 seconds and make it up again'
    stdin, stdout, stderr = ssh_client.exec_command(commands)
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')
    test_step = 'Sleep 5 seconds while link is down'
    time.sleep(settings.DOWN_TIME)
    test_step = 'Prove that current state is Searching for Service by timeout and session_id'
    data = utils.get_sd(multicast_sd_sock, timeout=settings.INITIAL_WAIT + settings.MARGIN_ERROR)
    someip = SOMEIP(data[0:len(SOMEIP())])
    assert someip.session_id == 1
    # Create proxy just to receive the confirmation in control_channel fixture that fusion_activity.cpp was closed correctly 
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER


