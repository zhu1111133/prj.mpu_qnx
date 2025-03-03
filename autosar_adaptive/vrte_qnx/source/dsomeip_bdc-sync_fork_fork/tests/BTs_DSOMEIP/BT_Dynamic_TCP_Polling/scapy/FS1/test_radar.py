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
class someip_BT_Dynamic_TCP_Polling_radar():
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

    commands_link_up_if2_linux = 'ifconfig eth2 10.2.0.5 up; ifconfig'
    commands_link_up_if2_qnx = ' ifconfig vt2 10.2.0.5 up; ifconfig'

def send_message_if2(data, sock):
    message = bytes(data)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.UDP_RADAR_PORT))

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
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00002,CUSTOM_PARAM_SOMEIP_00003,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_endpoint_socket_if1_success_if2_fail(udp_fusion_sock, control_channel, ssh_client, tcp_fusion_sock, tcp_fusion_sock2, udp_fusion_sock2):
    '''
    Test Design
    -----------

    Trigger StartOfferService when if1 is up and if2 is down to prove that sockets for if1 succeed and pool for if2
    '''   
    assert control_channel.get_message(1, 5) == TestCommand.START
    os_name = get_os_info(ssh_client).name      
    test_step = 'Link down for if2'
    modify_link_state(settings.commands_link_down_if2_linux, settings.commands_link_down_if2_qnx, ssh_client)
    test_step = 'Trigger StartOfferService when if1 is up and if2 is down'
    control_channel.send_message(TestCommand.SEND_OFFER_19)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER_19
    test_step = 'Connection tcp successful because if1 is up'
    time.sleep(0.5)
    tcp_fusion_sock.connect(network_settings.tcp_radar_address)  
    test_step = 'Declare entries needed for messages'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    c_id2 = 0xb02
    test_step = 'Create request for UpdateRate field for if1'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    test_step = 'Send request'
    utils.send_message(data, utils.protocol_type.UDP, settings, udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message, so socket was created successfully'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))
    test_step = 'Trigger StartOfferService for if2 when link is down'
    control_channel.send_message(TestCommand.SEND_OFFER_18)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER_18
    test_step = 'Create request for UpdateRat2e field for if2'
    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id2, settings.session_id, "REQUEST", None), srv_id=0x0062)
    time.sleep(0.5)
    test_step = 'Send request'
    send_message_if2(data2, udp_fusion_sock2)
    test_step = 'Response is not received as socket was not created yet, as socket is still polling'
    with pytest.raises(socket.timeout):
        data = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP, timeout = 3)

    test_step = 'Connection refused because if2 is down'
    with pytest.raises(OSError) :
        tcp_fusion_sock2.connect(network_settings.tcp_radar_address2)
    test_step = 'Link up'
    modify_link_state(settings.commands_link_up_if2_linux, settings.commands_link_up_if2_qnx, ssh_client)
    time.sleep(0.5)


@order(2)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_receive_offerservice_and_test_if2_socket_endpoint_udp_socket_success(multicast_sd_sock, multicast_sd_sock2, tcp_fusion_sock2, udp_fusion_sock2, control_channel):
    '''
    Test Design
    -----------

    Wait and verify for the arrival of the offer service from radar and prove that endpoint socket was created successfully after polling was made.
    '''      
    test_step = 'Declare entries needed for messages' 
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id2 = 0xb02
    payload = bytearray([0x00, 0x11, 0x22, 0x33])

    services_list = [[0x63, 0x13, network_settings.RADAR_IP, network_settings.UDP_RADAR_PORT, network_settings.TCP_RADAR_PORT],[0x62, 0x12, network_settings.RADAR_IP2, network_settings.UDP_RADAR_PORT, network_settings.TCP_RADAR_PORT2]]
    data1 = utils.get_sd(multicast_sd_sock)
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
     
    data2 = utils.get_sd(multicast_sd_sock2)
    sd2 = SD(data2[len(SOMEIP()):len(data2)])
   
    data_services_instances = [[sd1.entry_array[0].srv_id, sd1.entry_array[0].inst_id, sd1.option_array[0].addr, sd1.option_array[0].port, sd1.option_array[1].port], [sd2.entry_array[0].srv_id, sd2.entry_array[0].inst_id, sd2.option_array[0].addr, sd2.option_array[0].port, sd2.option_array[1].port]]
    print(data_services_instances)
    data = [data1, data2]
    index = 0
    for service in services_list: 
        assert service in data_services_instances
        test_step = 'Verify offer for each service and instance '
        print( 'index instance'+str(data_services_instances.index(service)))
        utils.verify_offer(data[data_services_instances.index(service)], utils.protocol_type.UDP_TCP, 0x0a, service[0], service[1], radar_ip=service[2], port=service[3], portTcp = service[4])
        index +=1
    test_step = 'Create request for if2 and receive response back'
    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id2, settings.session_id, "REQUEST", None), srv_id=0x0062)
    send_message_if2(data2, udp_fusion_sock2)
    r = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP)
    test_step = 'Verify received response'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id2, settings.session_id, 0x80, payload),srv_id=0x0062)

    
@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00707,TPS_MANI_03051__SOMEIP_00001,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_setup_connection(tcp_fusion_sock2, control_channel):
    '''
    Test Design
    -----------

    Connect to tcp socket that was polling during link down
    '''    
    time.sleep(1)
    tcp_fusion_sock2.connect(network_settings.tcp_radar_address2)


@order(4)
@tests("SC_DSOMEIP_LIB,SWS_CM_10303__SOMEIP,PRS_SOMEIP_00702,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_requestresponse_adjust_method_call_19(tcp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, tcp_fusion_sock)       
    test_step = 'Receive Response back'
    r = utils.get_message(tcp_fusion_sock, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))


@order(5)
@tests("SC_DSOMEIP_LIB,SWS_CM_10303__SOMEIP,PRS_SOMEIP_00702,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_requestresponse_adjust_method_call_18(tcp_fusion_sock2):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses from service_id = 0x0062.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb02
    payload = bytearray([0x00,0x00,0x00,0x10,0x10,0x20,0x30,0x40,0x11,0x21,0x31,0x41,0x12,0x22,0x32,0x42,0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload), "E_OK", 0x0062)
    utils.send_message(data, utils.protocol_type.TCP, settings, tcp_fusion_sock2)      
    test_step = 'Receive Response back'
    r = utils.get_message(tcp_fusion_sock2, utils.protocol_type.TCP)
    test_step = 'Verify Response message'
    payload = bytearray([0x01]) + payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload), 0x0062)
