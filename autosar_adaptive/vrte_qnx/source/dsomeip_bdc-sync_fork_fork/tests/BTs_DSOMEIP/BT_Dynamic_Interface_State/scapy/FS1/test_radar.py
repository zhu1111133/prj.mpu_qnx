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
class someip_Dynamic_1_to_1_radar():
    pass

class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
    SEND_OFFER_AGAIN = '2'
    SEND_BRAKE_EVENT = '3'
    RESET_SKELETONS = '4'
    EXIT = 'E'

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

    DOWN_TIME: float = 5

    """
    Commands defined to run in SSH
    """
    commands_if1_linux = f'ifconfig eth1 down; ifconfig ; sleep {DOWN_TIME}  ; ifconfig eth1 192.168.111.10 up'
    commands_if2_linux = f'ifconfig eth2 down; ifconfig ; sleep {DOWN_TIME}  ; ifconfig eth2 10.2.0.5 up'
    commands_if1_qnx = f'ifconfig vt1 down; ifconfig ; sleep {DOWN_TIME}  ; ifconfig vt1 192.168.111.10 up'
    commands_if2_qnx = f'ifconfig vt2 down; ifconfig ; sleep {DOWN_TIME}  ; ifconfig vt2 10.2.0.5 up'

def send_subscribe(eventGroup, ttl, sock, major_ver=0x01, reqInit = True):
    """
    Send Subscribe/ Unsubscribe (ttl = 0).
    """

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = 0x01
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    # Subscribe
    ea = SDEntry_EventGroup()
    ea.type = 0x06 #Subscribe
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = 0x0062
    ea.inst_id = 0x0012
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 0
    ea.cnt = 1
    ea.eventgroup_id = eventGroup

    oa = SDOption_IP4_EndPoint()
    oa.type = 4 #IP4 Endpoint
    oa.addr = network_settings.FUSION_IP2
    sd = SD()
    oa.l4_proto = 17    #UDP
    oa.port = network_settings.UDP_FUSION_PORT
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)

    # stop Subscribe
    ea2 = SDEntry_EventGroup()
    ea2 = copy.copy(ea)
    ea2.ttl = 0

    if (reqInit and (ttl > 0)):
        sd.set_entryArray([ea2,ea])
    else:
        sd.set_entryArray(ea)

    subscribe = sip/sd

    print('\nSending subscribe service...')
    message = bytes(subscribe)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.SD_PORT))

def send_message_multiple_network(data, protocol, settings, sock):
    message = bytes(data)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.UDP_RADAR_PORT))   
    settings.session_id2 += 1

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

@pytest.fixture(name="unicast_sd_sock2", scope="module")
def fixture_unicast_sd_sock2():
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address2, None)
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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_receive_offerservice_for_if1(multicast_sd_sock, unicast_sd_sock, control_channel, ssh_client , unicast_sd_sock2):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''

    assert control_channel.get_message(1, 5) == TestCommand.START
    test_step = 'Find OS name'
    os_name = get_os_info(ssh_client).name  
    test_step = 'Trigger StartOfferService when link is down'
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_OFFER
    time.sleep(1)
    if os_name != 'QNX' :
        stdin, stdout, stderr = ssh_client.exec_command(settings.commands_if1_linux)
    else :
        stdin, stdout, stderr = ssh_client.exec_command(settings.commands_if1_qnx)

    print(stdout.read().decode())
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')

@order(2)
def test_receive_offerservice_for_if2(multicast_sd_sock2, control_channel, ssh_client, unicast_sd_sock2, multicast_sd_sock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    services_list = [[0x63, 0x13, network_settings.RADAR_IP],[0x62, 0x12, network_settings.RADAR_IP2]]
    data1 = utils.get_sd(multicast_sd_sock)
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd(multicast_sd_sock2)
    sd2 = SD(data2[len(SOMEIP()):len(data2)])
    data_services_instances = [[sd1.entry_array[0].srv_id, sd1.entry_array[0].inst_id, sd1.option_array[0].addr], [sd2.entry_array[0].srv_id, sd2.entry_array[0].inst_id, sd2.option_array[0].addr]]
    print(data_services_instances)
    data = [data1, data2]
    index = 0
    for service in services_list: 
        assert service in data_services_instances
        test_step = 'Verify offer for each service and instance '
        print( 'index instance'+str(data_services_instances.index(service)))
        utils.verify_offer(data[data_services_instances.index(service)], utils.protocol_type.UDP, 0x0a, service[0], service[1], radar_ip=service[2])
        index +=1

@order(4)
def test_requestresponse_update_rate_client_1(udp_fusion_sock,ssh_client, control_channel, udp_fusion_sock2, multicast_sd_sock, multicast_sd_sock2):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses.
    '''
    test_step = 'Send Request for UpdateRate Get'

    control_channel.send_message(TestCommand.RESET_SKELETONS)
    assert control_channel.get_message(1, 5) == TestCommand.RESET_SKELETONS
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    os_name = get_os_info(ssh_client).name  
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    time.sleep(5)
    control_channel.send_message(TestCommand.SEND_OFFER_AGAIN)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_OFFER_AGAIN
    if os_name != 'QNX' :
        stdin, stdout, stderr = ssh_client.exec_command(settings.commands_if1_linux)
    else :
        stdin, stdout, stderr = ssh_client.exec_command(settings.commands_if1_qnx)

    print(stdout.read().decode())
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')
    services_list = [[0x63, 0x13, network_settings.RADAR_IP],[0x62, 0x12, network_settings.RADAR_IP2]]
    data1 = utils.get_sd(multicast_sd_sock)
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd(multicast_sd_sock2)
    sd2 = SD(data2[len(SOMEIP()):len(data2)])
    data_services_instances = [[sd1.entry_array[0].srv_id, sd1.entry_array[0].inst_id, sd1.option_array[0].addr], [sd2.entry_array[0].srv_id, sd2.entry_array[0].inst_id, sd2.option_array[0].addr]]
    print(data_services_instances)
    data = [data1, data2]
    index = 0
    for service in services_list:
        assert service in data_services_instances
        test_step = 'Verify offer for each service and instance '
        print( 'index instance'+str(data_services_instances.index(service)))
        utils.verify_offer(data[data_services_instances.index(service)], utils.protocol_type.UDP, (1 - index) * 10, service[0], service[1], radar_ip=service[2])
        index +=1