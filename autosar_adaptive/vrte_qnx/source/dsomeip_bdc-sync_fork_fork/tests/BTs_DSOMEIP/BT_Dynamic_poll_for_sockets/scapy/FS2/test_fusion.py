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
import time
import paramiko
from utils import serv_sock_utils
from enum import Enum

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils, sockets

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
class someip_BT_Dynamic_poll_for_sockets_fusion():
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

    commands_link_up_if2_linux = 'ifconfig eth2 10.2.0.6 up; ifconfig'
    commands_link_up_if2_qnx = ' ifconfig vt2 10.2.0.6 up; ifconfig'

class TestCommand(str, Enum):
    START             = 'S'
    SEND_FIND_19      = '1'
    SEND_FIND_18      = '2'
    RECEIVED_OFFER_19 = '3'
    RECEIVED_OFFER_18 = '4'
    CALL_ADJUST_18    = '5'
    CALL_ADJUST_19    = '6'
    EXIT              = 'E'

    
def send_offerservice(protocol, settings, sock, ttl = 30, type = 0x01, session_id = None, major_ver = 1, minor_ver = 0, srv_id = 0xffff, inst_id=0x0012):
    """
    Send OfferService.
    """

    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = srv_id
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = 1
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_Service()
    ea.type = type
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = 0x0062
    ea.inst_id = inst_id
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.minor_ver = minor_ver

    sd = SD()

    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.RADAR_IP2   
    oa.l4_proto = 17     #UDP
    oa.port = network_settings.UDP_RADAR_PORT
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    offer = sip/sd

    print('\nSending offer service...')
    message = bytes(offer)
    sock.sendto(message,(network_settings.MULTICAST_GROUP2,network_settings.SD_PORT))

def send_message(data, sock):
        message = bytes(data)
        sock.sendto(message,(network_settings.FUSION_IP2,network_settings.UDP_FUSION_PORT))


@pytest.fixture(name="multicast_sd_sock_sending", scope="module")
def fixture_multicast_sd_sock_sending():
    sock = sockets.sd_socket_class(network_settings.sd_radar_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock
    
@pytest.fixture(name="multicast_sd_sock_receiving", scope="module")
def fixture_multicast_sd_sock_receiving():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="multicast_sd_sock2_sending", scope="module")
def fixture_multicast_sd_sock2_sending():
    sock = sockets.sd_socket_class(network_settings.sd_radar_adress2, network_settings.MULTICAST_GROUP2)
    yield sock.socket
    del sock
    
@pytest.fixture(name="multicast_sd_sock2_receiving", scope="module")
def fixture_multicast_sd_sock2_receiving():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address2, network_settings.MULTICAST_GROUP2)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_radar_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock2", scope="module")
def fixture_unicast_sd_sock2():
    sock = sockets.sd_socket_class(network_settings.sd_radar_adress2, None)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock2", scope="module")
def fixture_unicast_udp_sock2():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address_2)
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

    host = network_settings.FUSION_IP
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

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 10) == TestCommand.EXIT
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------
@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_EXT_0000201,PRS_SOMEIPSD_EXT_0000202,PRS_SOMEIPSD_EXT_0000204,PRS_SOMEIPSD_EXT_0000205,CUSTOM_PARAM_SOMEIP_00002,CUSTOM_PARAM_SOMEIP_00003")
def test_polling_for_unicast_sd_socket(multicast_sd_sock_sending, multicast_sd_sock_receiving, multicast_sd_sock2_receiving, multicast_sd_sock2_sending, control_channel, ssh_client):
    '''
    Test Design
    -----------

    Trigger StartFindService for 2nd interface while link is down to prove that socket is polling until interface will be up again.
    Read from socket FindService for both interface and verify them so it means that Unicast SD socket manage to bind successfully after link is up.
    '''
    test_step = 'Start Test'
    assert control_channel.get_message(1, 5) == TestCommand.START
    test_step = 'Link down for 2nd interface'
    modify_link_state(settings.commands_link_down_if2_linux, settings.commands_link_down_if2_qnx, ssh_client)
    services_list = [[0x13, 0x63],[0x12, 0x62]]
    test_step = 'Trigger StartFindService for both interface'
    control_channel.send_message(TestCommand.SEND_FIND_19)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_FIND_19

    control_channel.send_message(TestCommand.SEND_FIND_18)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_FIND_18

    test_step = 'Read from socket FindService from 1st interface'
    data = utils.get_sd(multicast_sd_sock_receiving, timeout = 3)
    utils.verify_find(data)
    test_step = 'FindService is not sent for 2nd interface as Unicast SD socket is polling'
    with pytest.raises(socket.timeout):
        utils.get_sd(multicast_sd_sock2_receiving, timeout = 3)
    test_step = 'Link up again'
    modify_link_state(settings.commands_link_up_if2_linux, settings.commands_link_up_if2_qnx, ssh_client)
    time.sleep(0.3)
    test_step = 'Read from socket FindService from 2nd interface'
    data = utils.get_sd(multicast_sd_sock2_receiving, timeout = 5)
    test_step = 'As get_sd succeed UnicastSD socket is open, so verify received OfferService'
    utils.verify_find(data, inst_id = 0x12, srv_id = 0x62)

    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock_sending, 80)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER_19 # callback: offer
    send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock2_sending, 80)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER_18 # callback: offer

@order(2)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_polling_for_unicast_someip_socket(control_channel, ssh_client, unicast_udp_radar_sock, unicast_udp_radar_sock2, multicast_sd_sock_sending, multicast_sd_sock2_sending):
    '''
    Test Design
    -----------
    Trigger a request message while link is down to poll the Unicast endpoint socket.
    After link up prove that request is received so socket was created and message is valid.
    '''
    test_step = 'Link down for 2nd interface'
    modify_link_state(settings.commands_link_down_if2_linux, settings.commands_link_down_if2_qnx, ssh_client)
    test_step = 'Trigger request for 1st interface'
    control_channel.send_message(TestCommand.CALL_ADJUST_19)
    assert control_channel.get_message(1, 5) == TestCommand.CALL_ADJUST_19
    m_id = 0x0fa0 # Adjust Method Call
    c_id = 0xb00
    c_id2 = 0x600
    test_step = 'Receive Request message (Adjust Method Call)'
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    test_step = 'Verify received request'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id,  0x00, payload))
    test_step = 'Trigger request for 2nd interface'
    control_channel.send_message(TestCommand.CALL_ADJUST_18)
    assert control_channel.get_message(1, 5) == TestCommand.CALL_ADJUST_18
    test_step = 'Socket is polling so request is not received'
    with pytest.raises(socket.timeout):
        r = utils.get_message(unicast_udp_radar_sock2, utils.protocol_type.UDP, timeout = 3)
    test_step = 'Link up for 2nd interface'
    modify_link_state(settings.commands_link_up_if2_linux, settings.commands_link_up_if2_qnx, ssh_client)
    time.sleep(0.3)
    test_step = 'Send OfferService to have to service offered as reboot was detected'
    send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock2_sending, 80)
    time.sleep(0.5)
    test_step = 'Receive Request message (Adjust Method Call) for 2nd interface, so socket was successfully created'
    r = utils.get_message(unicast_udp_radar_sock2, utils.protocol_type.UDP, timeout = 30)
    test_step = 'Verify Request message'
    test_step = 'Validate the received message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id2, settings.session_id, 0x00, payload), srv_id=0x0062)
