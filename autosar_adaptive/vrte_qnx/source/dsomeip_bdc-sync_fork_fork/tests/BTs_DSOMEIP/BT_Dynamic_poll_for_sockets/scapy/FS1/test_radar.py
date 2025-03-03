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
class someip_Dynamic_polling_for_sockets_radar():
    pass

class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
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

    """
    Commands defined to run in SSH
    """

    commands_link_down_if2_linux = 'ifconfig eth2 down; ifconfig'
    commands_link_down_if2_qnx = 'ifconfig vt2 10.2.0.1; ifconfig vt2 down; ifconfig'

    commands_link_up_if2_linux = 'ifconfig eth2 10.2.0.5 up; ifconfig'
    commands_link_up_if2_qnx = ' ifconfig vt2 10.2.0.5 up; ifconfig'

def send_subscribe(eventGroup, ttl, sock, major_ver=0x01, reqInit = True, session_id = 1):
    """
    Send Subscribe/ Unsubscribe (ttl = 0).
    """

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = session_id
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

    print('\nSending subscribe service... for eth2')
    message = bytes(subscribe)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.SD_PORT))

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
def test_unicast_sd_polling_for_2nd_if(unicast_sd_sock, control_channel, ssh_client , unicast_sd_sock2):
    '''
    Test Design
    -----------

    Cut the interface before trigger StartOfferService() to recreate polling of the socket,
    prove that socket is not created while link is down and after link up socket is created and flow is normal.
    
    '''
    test_step = 'Start test'
    assert control_channel.get_message(1, 5) == TestCommand.START
    test_step = 'Link down for 2nd interface'
    modify_link_state(settings.commands_link_down_if2_linux, settings.commands_link_down_if2_qnx, ssh_client)
    test_step = 'Trigger StartOfferService with delay when link is down for 2nd interface'
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_OFFER
    test_step = 'Send subscribe and demonstrate that SubscribeAck is not received for 2nd interface'
    send_subscribe(0x01, 23, sock=unicast_sd_sock2, session_id = 1)
    with pytest.raises(socket.timeout):
        utils.get_sd_ignore_type(unicast_sd_sock2, [0x01], timeout = 1)
    test_step = 'Send subscribe and demonstrate that SubscribeAck is received for 1st interface'
    utils.send_subscribe(0x01, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock, session_id = 1)
    test_step = 'Prove that gateway is blocked on binding Unicast SD and Unicast SOMEIP'
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01], timeout = 1)
    utils.verify_subscribeAck(data, 0x01, settings)
    test_step = 'Link up for 1st interface'
    modify_link_state(settings.commands_link_up_if2_linux, settings.commands_link_up_if2_qnx, ssh_client)
    time.sleep(1)
    test_step = 'Send subscribe and demonstrate that SubscribeAck is received for 2nd interface, so Unicast SD socket was binded successfully'
    send_subscribe(0x01, 23, sock=unicast_sd_sock2, session_id = 1)
    data = utils.get_sd_ignore_type(unicast_sd_sock2, [0x01], timeout = 3)
    utils.verify_subscribeAck(data, 0x01, settings, srv_id=0x0062, inst_id=0x0012)
    
@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_EXT_0000101,PRS_SOMEIPSD_EXT_0000103,CUSTOM_PARAM_SOMEIP_00002,CUSTOM_PARAM_SOMEIP_00003")
def test_receive_offerservice(multicast_sd_sock2, multicast_sd_sock):
    '''
    Test Design
    -----------
    This test is just a double check for socket creation.
    Read and verify from both sockets OfferService packets.
    If succeed, it means that Unicast SD socket was successfully created.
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