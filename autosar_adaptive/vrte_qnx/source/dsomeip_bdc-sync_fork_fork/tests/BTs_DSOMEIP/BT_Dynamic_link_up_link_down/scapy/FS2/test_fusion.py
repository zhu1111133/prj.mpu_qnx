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
    SEND_FIND = '1'
    RECEIVED_OFFER = '2'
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
    Initial wait and margin error
    """
    initial_wait = 10
    margin_error = 2
    reset_time = None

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
    assert s.get_message(1, 3) == TestCommand.EXIT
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
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_findservice(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    control_channel.send_message(TestCommand.SEND_FIND)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND  # find sent
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)

@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00397,PRS_SOMEIPSD_EXT_0000222,PRS_SOMEIPSD_EXT_0000223,PRS_SOMEIPSD_00752,TPS_MANI_03026")
def test_link_down_link_up(multicast_sd_sock, ssh_client):
    test_step = 'Find OS name '
    os_name = get_os_info(ssh_client).name
    test_step = 'Define commands needed to be run in ssh'
    down_time: int = 2
    if os_name == "QNX":
        commands = f'ifconfig vt1 down ; ifconfig ; sleep {down_time} ; ifconfig vt1 192.168.111.11 up'
    else:
        commands = f'ifconfig eth1 down ; ifconfig ; sleep {down_time} ; ifconfig eth1 192.168.111.11 up'
    test_step = 'Execute commands defined above'
    # it takes roughly 1 second after the sleep is over for gateway to resume
    settings.reset_time = time.time() + down_time + 1
    stdin, stdout, stderr = ssh_client.exec_command(commands) # Test PRS_SOMEIPSD_EXT_0000222/0223
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')
    for i in range(2): # clean the pipe
        try:
            test_step = "Removing find from before link down"
            data = utils.get_sd(multicast_sd_sock, 0.1)
        except socket.timeout:
            test_step = f"Find {i} didn't arrive"
            continue


@order(3)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00397,PRS_SOMEIPSD_EXT_0000222,PRS_SOMEIPSD_EXT_0000223,PRS_SOMEIPSD_00752,TPS_MANI_03026")
def test_inital_wait_after_link_down_link_up(multicast_sd_sock, control_channel):
    delay = 0
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock, timeout=15)
    test_step = 'Verify Find Service message'
    utils.verify_find(data) # Test PRS_SOMEIPSD_EXT_0000222/0223
    end = time.time()
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER
    test_step = 'Test if application start with initial_wait before link_down_link_up'
    delay = end - settings.reset_time
    print(f"DELAY: {delay}")
    assert settings.initial_wait + settings.margin_error > delay
    assert settings.initial_wait - settings.margin_error < delay
    for i in range(3): # clean the pipe
        try:
            data = utils.get_sd(multicast_sd_sock, 0.6)
            test_step = "Removing find from before link down"
        except socket.timeout:
            continue
