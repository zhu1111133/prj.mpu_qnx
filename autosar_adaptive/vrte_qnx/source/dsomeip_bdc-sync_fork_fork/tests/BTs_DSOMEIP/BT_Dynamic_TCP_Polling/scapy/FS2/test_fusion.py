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
class someip_BT_Dynamic_TCP_Polling_fusion():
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
    commands_link_down_if2_linux = 'ifconfig eth2 down; ifconfig'
    commands_link_down_if2_qnx = 'ifconfig vt2 10.2.0.1; ifconfig vt2 down; ifconfig'

    commands_link_up_if2_linux = 'ifconfig eth2 10.2.0.6 up; ifconfig'
    commands_link_up_if2_qnx = ' ifconfig vt2 10.2.0.6 up; ifconfig'

class TestCommand(str, Enum):
    START                     = 'S'
    SEND_FIND_19              = '1'
    SEND_FIND_18              = '2'
    RECEIVED_OFFER_19         = '3'
    RECEIVED_OFFER_18         = '4'
    CALL_ADJUST_18            = '5'
    CALL_ADJUST_19            = '6'
    ADJUST_RECEIVED_19        = '7'
    ADJUST_RECEIVED_18        = '8'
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

@pytest.fixture(name="unicast_tcp_radar_sock2", scope="module")
def fixture_unicast_tcp_fusion_sock2():
    sock2 = sockets.tcp_socket_class(network_settings.tcp_radar_address2)
    yield sock2.socket
    del sock2

@pytest.fixture(name="unicast_tcp_radar_sock3", scope="module")
def fixture_unicast_tcp_fusion_sock3():
    addr = ('10.2.0.5', 33119)
    sock3 = sockets.tcp_socket_class(addr)
    yield sock3.socket
    del sock3

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    assert s.get_message(1, 1) == TestCommand.START
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 10) == TestCommand.EXIT
    del s

@pytest.fixture(name="radar_connection", scope="module")
def fixture_radar_connection(unicast_tcp_radar_sock, control_channel):
    unicast_tcp_radar_sock.listen(2)
    # call Adjust method in order to make the socket connect on
    # the other side
    control_channel.send_message(TestCommand.CALL_ADJUST_19)
    assert control_channel.get_message(1, 10) == TestCommand.CALL_ADJUST_19
    unicast_tcp_radar_sock.settimeout(10)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection

@pytest.fixture(name="radar_connection2", scope="module")
def fixture_radar_connection2(unicast_tcp_radar_sock2, control_channel, ssh_client):
    unicast_tcp_radar_sock2.listen(2)
    unicast_tcp_radar_sock2.settimeout(10)
    with pytest.raises(OSError) :
        connection, _ = unicast_tcp_radar_sock2.accept()
    # Link up again
    modify_link_state(settings.commands_link_up_if2_linux, settings.commands_link_up_if2_qnx, ssh_client)
    time.sleep(0.3)
    connection, _ = unicast_tcp_radar_sock2.accept()
    yield connection

@pytest.fixture(name="radar_reconnect", scope="module")
def fixture_radar_new_connection(unicast_tcp_radar_sock3, control_channel):
    unicast_tcp_radar_sock3.listen(2)
    unicast_tcp_radar_sock3.settimeout(10)  
    connection, _ = unicast_tcp_radar_sock3.accept()   
    yield connection

def get_os_info(session):
    """Get os info and return an instance of class OsInfo."""
    _, stdout, _ = session.exec_command("uname -sr", get_pty=False)
    info = stdout.readline()
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info

def send_offerservice(protocol, settings, sock, ttl = 30, type = 0x01, session_id = None, major_ver = 1, minor_ver = 0, srv_id = 0xffff, inst_id=0x0012, port = network_settings.TCP_RADAR_PORT2):
    """
    Send OfferService.
    """

    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = srv_id
    sip.method_id = 0x8100
    sip.client_id = 0x0
    if session_id != None :
        sip.session_id = session_id
        session_id +=1
    if 'sd_session_id' in dir(settings):
        settings.sd_session_id += 1
        sip.session_id = settings.sd_session_id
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
    oa.l4_proto = 6     #TCP
    oa.port = port
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    offer = sip/sd

    print('\nSending offer service...')
    message = bytes(offer)
    sock.sendto(message,(network_settings.MULTICAST_GROUP2,network_settings.SD_PORT))
    if session_id != None :
        return session_id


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
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00350,PRS_SOMEIPSD_00261,PRS_SOMEIPSD_00835,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, multicast_sd_sock2, control_channel):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    services_list = [[0x13, 0x63],[0x12, 0x62]]
    control_channel.send_message(TestCommand.SEND_FIND_19)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_FIND_19  # find sent
    control_channel.send_message(TestCommand.SEND_FIND_18)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_FIND_18  # find sent

    data1 = utils.get_sd(multicast_sd_sock)
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd(multicast_sd_sock2)
    sd2 = SD(data2[len(SOMEIP()):len(data2)])

    data_services_instances = [[sd1.entry_array[0].inst_id, sd1.entry_array[0].srv_id], [sd2.entry_array[0].inst_id, sd2.entry_array[0].srv_id]]
    print(data_services_instances)
    data = [data1, data2]
    index = 0
    for service in services_list: 
        assert service in data_services_instances
        test_step = 'Verify find for each service and instance '
        print( 'index instance'+str(data_services_instances.index(service)))
        utils.verify_find(data[data_services_instances.index(service)], False, service[0], service[1], ttl = 0x14)
        index +=1
    test_step = 'Send Offer Service'
   
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock, 80)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER_19 # callback: offer
    send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock2, 80)    
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER_18 # callback: offer


@order(2)
def test_polling_over_bind_socket(ssh_client, control_channel):
    '''
    Test Design
    -----------

    Trigger Request call for 2nd interface while link is down to prove that socket is polling over bind until interface will be up again.
    '''  
    test_step = 'Link down for 2nd interface'
    modify_link_state(settings.commands_link_down_if2_linux, settings.commands_link_down_if2_qnx, ssh_client)   
    time.sleep(0.5)
    control_channel.send_message(TestCommand.CALL_ADJUST_18)
    assert control_channel.get_message(1, 10) == TestCommand.CALL_ADJUST_18


@order(3)
def test_setup_connection2(radar_connection2):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'
    print(test_step)


@order(4)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00362,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'
    print(test_step)


@order(5)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_requestresponse_adjust_method_call_18(radar_connection2, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the correct responses with service_id = 0x0062.
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0x0600
    r = utils.get_message(radar_connection2, utils.protocol_type.TCP, 100)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), 0x0062)
    payload = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), srv_id = 0x0062)
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection2)
    assert control_channel.get_message(1, 10) == TestCommand.ADJUST_RECEIVED_18


@order(6)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_requestresponse_adjust_method_call_19(radar_connection, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the correct responses with service_id = 0x0062.
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0x0b00
    r = utils.get_message(radar_connection, utils.protocol_type.TCP, 100)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))
    payload = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, 2, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    assert control_channel.get_message(1, 10) == TestCommand.ADJUST_RECEIVED_19


@order(7)
def test_polling_over_connect_socket(multicast_sd_sock2, control_channel):
    '''
    Test Design
    -----------

    Trigger Request call for 2nd interface when the endpoint server has not been opened to show that socket is polling over connect.
    '''  
    test_step = 'Sends StopOffer Service port = 33114'
    send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock2, 0) 
    
    test_step = 'Sends Offer Service port 33119'
    send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock2, 80, port = 33119) 
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER_18 # callback: offer
    
    control_channel.send_message(TestCommand.CALL_ADJUST_18)
    assert control_channel.get_message(1, 10) == TestCommand.CALL_ADJUST_18
    time.sleep(0.5)


@order(8)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_setup_connection3(radar_reconnect):
    '''
    Test Design
    -----------
    
    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'
    print(test_step)
   
  
@order(9)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00004,CUSTOM_PARAM_SOMEIP_00005")
def test_requestresponse_adjust_method_call_18_2(radar_reconnect, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the correct responses with service_id = 0x0062.
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0x0600
    r = utils.get_message(radar_reconnect, utils.protocol_type.TCP, 100)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), 0x0062)
    payload = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), srv_id = 0x0062)
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_reconnect)
    assert control_channel.get_message(1, 10) == TestCommand.ADJUST_RECEIVED_18 




