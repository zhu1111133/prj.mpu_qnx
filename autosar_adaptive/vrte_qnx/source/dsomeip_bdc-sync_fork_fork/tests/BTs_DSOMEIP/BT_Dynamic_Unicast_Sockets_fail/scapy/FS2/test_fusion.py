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
import socket
import struct
import pytest
import paramiko

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from enum import Enum

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_BT_Dynamic_Unicast_Sockets_fusion():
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
    Commands defined to run in SSH
    """
    commands_link_down_if2_linux = 'ifconfig eth2 10.2.0.1 down; ifconfig'
    commands_link_down_if2_qnx = 'ifconfig vt2 10.2.0.1; ifconfig vt2 down; ifconfig'
    commands_link_down_if1_linux = 'ifconfig eth1 10.2.0.1 down; ifconfig'
    commands_link_down_if1_qnx = 'ifconfig vt1 10.2.0.1; ifconfig vt1 down; ifconfig'

    commands_link_up_if2_linux = 'ifconfig eth2 10.2.0.6 up; ifconfig'
    commands_link_up_if2_qnx = ' ifconfig vt2 10.2.0.6 up; ifconfig'
    commands_link_up_if1_linux = 'ifconfig eth1 192.168.111.11 up; ifconfig'
    commands_link_up_if1_qnx = ' ifconfig vt1 192.168.111.11 up; ifconfig'

class TestCommand(str, Enum):
    START                     = 'S'
    SEND_FIND_19              = '1'
    SEND_FIND_18              = '2'
    RECEIVED_OFFER_19         = '3'
    RECEIVED_OFFER_18         = '4'
    CALL_GETTER               = '5'
    CALL_ADJUST_19            = '6'
    EXIT                      = 'E'

@pytest.fixture(name="ssh_client", scope="module", autouse=True)
def fixture_ssh_client():
    session = paramiko.SSHClient()
    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    session.connect(hostname=network_settings.FUSION_IP,
                    username='root',
                    password='root')
    yield session
    session.close()
    
@pytest.fixture(name="ssh_client_if2", scope="module")
def fixture_ssh_client_if2():
    session = paramiko.SSHClient()
    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    session.connect(hostname=network_settings.FUSION_IP2,
                    username='root',
                    password='root')
    yield session
    session.close()

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="multicast_sd_sock2", scope="module")
def fixture_multicast_sd_sock2():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address2, network_settings.MULTICAST_GROUP2)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_tcp_radar_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    assert s.get_message(1, 1) == TestCommand.START
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 10) == TestCommand.EXIT
    del s


def get_os_info(session):
    """Get os info and return an instance of class OsInfo."""
    _, stdout, _ = session.exec_command("uname -sr", get_pty=False)
    info = stdout.readline()
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info

def modify_link_state(command_linux, command_qnx, ssh_client):
    test_step = 'Find OS name'
    os_name = get_os_info(ssh_client).name 
    if os_name == 'QNX' :
        stdin, stdout, stderr = ssh_client.exec_command(command_qnx)
    else :
        stdin, stdout, stderr = ssh_client.exec_command(command_linux)

    print(stdout.read().decode())
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------
@order(1)
@tests("SC_DSOMEIP_SD_LIB,CUSTOM_PARAM_SOMEIP_00002,CUSTOM_PARAM_SOMEIP_00003")
def test_fail_unicast_sd_socket(multicast_sd_sock, multicast_sd_sock2, control_channel, ssh_client):
    '''
    Test Design
    -----------

    Trigger StartFindService for both interface when link is down for 2nd interface and wait until polling fail
    '''
    test_step = 'Link down for 2nd interface'
    modify_link_state(settings.commands_link_down_if2_linux, settings.commands_link_down_if2_qnx, ssh_client)
    test_step = 'StartFindService for both interface'
    control_channel.send_message(TestCommand.SEND_FIND_19)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_FIND_19  # find sent
    control_channel.send_message(TestCommand.SEND_FIND_18)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_FIND_18  # find sent
    test_step = 'Sleep 3s to fail Unicast SD socket for 2nd interface'
    time.sleep(3)
    test_step = 'Link up'
    modify_link_state(settings.commands_link_up_if2_linux, settings.commands_link_up_if2_qnx, ssh_client)
    test_step = 'Read from socket FindService from 1st interface'
    data = utils.get_sd(multicast_sd_sock, timeout = 3)
    utils.verify_find(data, ttl = 20)
    test_step = 'Not receive FindService for 2nd interface as Unicast SD Socket fails'
    with pytest.raises(socket.timeout):
        utils.get_sd(multicast_sd_sock2, timeout = 3)
    test_step = 'Send OfferService to create proxy'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, 80)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER_19 # callback: offer


@order(2)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_fail_UDP_socket(unicast_udp_radar_sock, control_channel, ssh_client_if2):
    '''
    Test Design
    -----------

    Trigger Update Rate request when link is down to fail UDP endpoint socket
    '''
    test_step = 'Trigger on control channel request for Update Rate'
    control_channel.send_message(TestCommand.CALL_GETTER)
    assert control_channel.get_message(1, 1) == TestCommand.CALL_GETTER
    test_step = 'Link down'
    modify_link_state(settings.commands_link_down_if1_linux, settings.commands_link_down_if1_qnx, ssh_client_if2)
    test_step = 'Sleep until UDP Socket fails'
    time.sleep(3)
    test_step = 'Link up'
    modify_link_state(settings.commands_link_up_if1_linux, settings.commands_link_up_if1_qnx, ssh_client_if2)
    test_step = 'As socket fails request is not received'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, timeout = 3)


@order(3)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_fail_TCP_socket(unicast_tcp_radar_sock, control_channel, ssh_client_if2):
    '''
    Test Design
    -----------

    Trigger Adjust request when link is down to fail TCP endpoint socket
    '''
    test_step = 'Trigger on control channel request for Adjust'
    control_channel.send_message(TestCommand.CALL_ADJUST_19)
    assert control_channel.get_message(1, 10) == TestCommand.CALL_ADJUST_19
    test_step = 'Link down'
    modify_link_state(settings.commands_link_down_if1_linux, settings.commands_link_down_if1_qnx, ssh_client_if2)
    test_step = 'Sleep until UDP Socket fails'
    time.sleep(3)
    test_step = 'Link up'
    modify_link_state(settings.commands_link_up_if1_linux, settings.commands_link_up_if1_qnx, ssh_client_if2)
    test_step = 'Prove that TCP socket polling fails'
    unicast_tcp_radar_sock.listen(2)
    unicast_tcp_radar_sock.settimeout(10)
    with pytest.raises(OSError) :
        connection, _ = unicast_tcp_radar_sock.accept()
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_tcp_radar_sock, utils.protocol_type.TCP, timeout = 3)
    
