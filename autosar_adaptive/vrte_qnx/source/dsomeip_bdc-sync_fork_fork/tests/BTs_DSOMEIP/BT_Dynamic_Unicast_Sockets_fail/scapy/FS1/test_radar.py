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
import time
import paramiko
import errno
from utils import serv_sock_utils
from enum import Enum


# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils, sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_BT_Dynamic_Unicast_Sockets_Fail_radar():
    pass

class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str

class TestCommand(str, Enum):
    START         = 'S'
    SEND_OFFER_19 = '1'
    SEND_OFFER_18 = '2'
    EXIT          = 'E'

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
    session_id2 = 1
    sd_session_id = 0

    """
    Commands defined to run in SSH
    """

    commands_link_down_if2_linux = 'ifconfig eth2 down; ifconfig'
    commands_link_down_if2_qnx = 'ifconfig vt2 10.2.0.1; ifconfig vt2 down; ifconfig'
    commands_link_down_if1_linux = 'ifconfig eth1 down; ifconfig'
    commands_link_down_if1_qnx = 'ifconfig vt1 10.2.0.1; ifconfig vt1 down; ifconfig'
    
    commands_link_up_if2_linux = 'ifconfig eth2 10.2.0.5 up; ifconfig'
    commands_link_up_if2_qnx = ' ifconfig vt2 10.2.0.5 up; ifconfig'
    commands_link_up_if1_linux = 'ifconfig eth1 192.168.111.10 up; ifconfig'
    commands_link_up_if1_qnx = ' ifconfig vt1 192.168.111.10 up; ifconfig'

def send_message_if2_udp(data, sock):
    message = bytes(data)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.UDP_RADAR_PORT))
    
def send_message_if2_tcp(data, sock):
    message = bytes(data)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.TCP_RADAR_PORT2))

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

@pytest.fixture(name="tcp_fusion_sock", scope="module")
def fixture_unicast_tcp_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="tcp_fusion_sock2", scope="module")
def fixture_unicast_tcp_sock2():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address2)
    yield sock.socket
    del sock

@pytest.fixture(name="udp_fusion_sock", scope="module")
def fixture_unicast_udp_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="udp_fusion_sock2", scope="module")
def fixture_unicast_udp_sock2():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address2)
    yield sock.socket
    del sock
    
@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

def get_os_info(session):
    """Get os info and return an instance of class OsInfo."""
    _, stdout, _ = session.exec_command("uname -sr", get_pty=False)
    info = stdout.readline()
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info

@pytest.fixture(name="ssh_client", scope="module", autouse=True)
def fixture_ssh_client():

    host = network_settings.RADAR_IP
    username = "root"
    password = "root"
    session = paramiko.SSHClient()

    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    session.connect(hostname=host,
                    username=username,
                    password=password)

    yield session
    session.close()

@pytest.fixture(name="ssh_client2", scope="module", autouse=True)
def fixture_ssh_client2():

    host = network_settings.RADAR_IP2
    username = "root"
    password = "root"
    session = paramiko.SSHClient()

    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    session.connect(hostname=host,
                    username=username,
                    password=password)

    yield session
    session.close()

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
def test_unicast_sd_socket_fail(unicast_sd_sock, multicast_sd_sock, control_channel, ssh_client2):
    '''
    Test Design
    -----------

    Trigger StartOfferService for first interface when link is down and wait until polling fail
    '''   
    assert control_channel.get_message(1, 5) == TestCommand.START
    os_name = get_os_info(ssh_client2).name      
    test_step = 'Trigger StartOfferService for if1 when link is down'
    control_channel.send_message(TestCommand.SEND_OFFER_19)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER_19
    modify_link_state(settings.commands_link_down_if1_linux, settings.commands_link_down_if1_qnx, ssh_client2)
    test_step = 'Sleep 6s to fail all 3 sockets, as polling is done for endpoint socket first'
    time.sleep(6)
    test_step = 'Extra check, send subscribe and expect not to receive response'
    utils.send_subscribe(0x01, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock, session_id = 1)
    with pytest.raises(socket.timeout) :
        utils.get_sd_ignore_type(unicast_sd_sock, [0x01], timeout = 1)
    test_step = 'Link up'
    modify_link_state(settings.commands_link_up_if1_linux, settings.commands_link_up_if1_qnx, ssh_client2)
    test_step = 'As Unicast SD socket fail, OfferService would not be sent from the gateway'
    with pytest.raises(socket.timeout) :
        data = utils.get_sd(multicast_sd_sock, timeout = 3)


@order(2)
@tests("SC_DSOMEIP_SD_LIB,CUSTOM_PARAM_SOMEIP_00002,CUSTOM_PARAM_SOMEIP_00003")
def test_endpoint_sockets_fail_and_unicast_sd_success(ssh_client, multicast_sd_sock2, tcp_fusion_sock2, udp_fusion_sock2, control_channel):
    '''
    Test Design
    -----------

    Trigger StartOfferService for 2nd interface when link is down and wait until polling fail only for endpoint sockets and Unicast SD succeed
    '''      
    os_name = get_os_info(ssh_client).name      
    test_step = 'Link down for if2'
    modify_link_state(settings.commands_link_down_if2_linux, settings.commands_link_down_if2_qnx, ssh_client)
    test_step = 'Trigger StartOfferService when link is down'
    control_channel.send_message(TestCommand.SEND_OFFER_18)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER_18
    test_step = 'Wait endpoint sockets fail and Unicast SD succeed'
    time.sleep(3)
    test_step = 'Link up'
    modify_link_state(settings.commands_link_up_if2_linux, settings.commands_link_up_if2_qnx, ssh_client)
    test_step = 'Receive OfferService as Unicast SD socket was created successfully'
    data = utils.get_sd(multicast_sd_sock2, timeout = 3)
    utils.verify_offer(data, utils.protocol_type.UDP_TCP, srv_id=0x0062, inst_id=0x0012, radar_ip=network_settings.RADAR_IP2, portTcp = network_settings.TCP_RADAR_PORT2)

@order(3)
def test_tcp_socket_fail(tcp_fusion_sock2):
    '''
    Test Design
    -----------

    Prove that polling for TCP socket fail
    '''

    test_step = 'Connection refused because TCP socket fail'
    with pytest.raises(OSError) :
        tcp_fusion_sock2.connect(network_settings.tcp_radar_address2)

@order(4)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_udp_socket_fail(udp_fusion_sock2):
    '''
    Test Design
    -----------

    Send request on UDP and expect not to receive response as UDP socket fail
    '''
    test_step = 'Define entries for creating request'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb02
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    test_step = 'Send request for 2nd interface'
    send_message_if2_udp(data, udp_fusion_sock2)
    test_step = 'Not Receive Response back'
    with pytest.raises(socket.timeout):
        r = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP, timeout = 3)