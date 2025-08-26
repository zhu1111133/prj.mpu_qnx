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

from enum import Enum
import os
import sys
import socket
import struct
import pytest
import paramiko
import scapy.all as scapy
import time
from utils import serv_sock_utils
# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

class TestCommand(str, Enum):
    START_TEST = 'S' 
    SEND_SUBSCRIBE = '1'
    SEND_NOTIFICATION_SETUP = '2'
    SEND_FIND_SERVICE = '3'
    RECEIVED_OFFER = '4'
    PROXY_ALREADY_DONE = 'P'
    EXIT = 'E'

# Just a metadata class for name used in .rst
class someip_dynamic_IT_DSOMEIP_Dynamic_link_down_link_up_reboot_session_id_1_fusion():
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
    session_id = 0

    """
    SD Timings
    """
    max_timing_in_repetition = 0.8
    margin_error = 0.2

def get_os_info(session):
    """Get os info and return an instance of class OsInfo."""
    _, stdout, _ = session.exec_command("uname -sr", get_pty=False)
    info = stdout.readline()
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_radar_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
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

@pytest.fixture(name="control_channel", scope="module")
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    assert s.get_message(1, 1) == TestCommand.START_TEST
    yield s
    s.send_message(TestCommand.EXIT)
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    control_channel.send_message(TestCommand.SEND_FIND_SERVICE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND_SERVICE  # find sent
    data = utils.get_sd(multicast_sd_sock, timeout=10)
    test_step = 'Verify Find Service message'
    print(test_step)
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    print(test_step)
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, ttl = 50)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER # callback: offer
    
@order(2)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe(unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    expected_event_groups = {0x01, 0x04}
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        received_event_groups.add(event_group)
        test_step = 'Verify an Eventgroup Entry Type: Subscribe message for eventgroup '+hex(event_group)
        # check other fields except event group here:
        utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert expected_event_groups == received_event_groups # subs for all events received

@order(3)
@tests("SC_DSOMEIP_LIB")
def test_send_notification(unicast_sd_sock, unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, 0, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    
    test_step = 'Send event 0xbbc notification'
    payload = bytearray([0x0ff, 0xff])
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, 0, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    time.sleep(1)

    count = 1
    try:
        while True:
            utils.get_sd(unicast_sd_sock)
            count += 1
    except socket.timeout:
        print(f'Flushed! {count}')


@order(4)
@tests("SC_DSOMEIP_SD_LIB")
def test_link_down_link_up(ssh_client):
    '''
    Test Design
    -----------

    Link_down and link up again
    '''
    test_step = 'Find OS name '
    os_name = get_os_info(ssh_client).name
    test_step = 'Define commands needed to be run in ssh'
    if os_name == "QNX" :
        commands =  'ifconfig vt1 down ; ifconfig ; sleep 2 ; ifconfig vt1 192.168.111.11 up'
    else :
        commands = 'ifconfig eth1 down ; ifconfig ; sleep 2; ifconfig eth1 192.168.111.11 up'
    test_step = 'Execute commands defined above'
    stdin, stdout, stderr = ssh_client.exec_command(commands)
    print(stdout.read().decode())
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')
    time.sleep(2)


@order(5)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00450")
def test_subscribe_again(multicast_sd_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER # callback: offer
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    expected_event_groups = {0x01, 0x04}
    session_id = 1
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup and test session_id if starts from 1 after link_down_link_up'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        length_of_entries_array = int.from_bytes(data[20:23 + 1], 'big') # 20 is start byte of length and 23 is end byte of length
        while length_of_entries_array != 32 :  # Flush the unsubscribe messages from the trafic from link down
            data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
            length_of_entries_array = int.from_bytes(data[20:23 + 1], 'big') # 20 is start byte of length and 23 is end byte of length
            session_id += 1
        sd = SD(data[len(SOMEIP()):len(data)])
        someip = SOMEIP(data[0:len(SOMEIP())])
        assert sd.flags == 0xc0
        assert someip.session_id == session_id
        session_id += 1
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_event_groups.add(event_group)
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        # check other fields:
        utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert received_event_groups == expected_event_groups # all event subs received

@order(6)
@tests("SC_DSOMEIP_SD_LIB, SC_DSOMEIP_LIB")
def test_send_notification_again(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, 0, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
	
    test_step = 'Send event 0xbbc notification'
    payload = bytearray([0x0ff, 0xff])
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, 0, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

@order(7)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00752")
def test_start_find_service_after_link_down_link_up_from_service_ready(multicast_sd_sock, ssh_client, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Call start_find_service when link is down to show stat initial_wait start after link is up
    '''

    count = 0
    test_step = 'Flush sd multicast socket'
    try:
        while True:
            utils.get_sd(multicast_sd_sock, timeout = 0.1)
            count += 1
    except socket.timeout:
        print(f'Flushed! {count}')
    test_step = 'Find OS name '
    os_name = get_os_info(ssh_client).name
    test_step = 'Define commands needed to be run in ssh'
    if os_name == "QNX" :
        commands =  'ifconfig vt1 down ; ifconfig ; sleep 1 ; ifconfig vt1 192.168.111.11 up'
    else :
        commands = 'ifconfig eth1 down ; ifconfig ; sleep 1 ; ifconfig eth1 192.168.111.11 up'
    test_step = 'Execute commands define above before call StartFindService in fusion application'
    stdin, stdout, stderr = ssh_client.exec_command(commands)
    test_step = 'Wait until link is up and check if application enter in Searching for Service state'
    time.sleep(2) # allow the finds to arrive. 1 seconds shall be enough
    for i in range(4):
        data = utils.get_sd(multicast_sd_sock, timeout=settings.max_timing_in_repetition + settings.margin_error)
        someip = SOMEIP(data[0:len(SOMEIP())])
        assert someip.session_id == i + 1

@order(8)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00752")
def test_start_find_service_after_link_down_link_up_from_stopped_state(multicast_sd_sock, ssh_client, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Call start_find_service when link is down to show stat initial_wait start after link is up
    '''
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER # callback: offer
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, ttl=0)
    count = 0
    test_step = 'Flush sd multicast socket'
    try:
        while True:
            utils.get_sd(multicast_sd_sock, timeout = 0.1)
            count += 1
    except socket.timeout:
        print(f'Flushed! {count}')
    test_step = 'Find OS name '
    os_name = get_os_info(ssh_client).name
    test_step = 'Define commands needed to be run in ssh'
    if os_name == "QNX" :
        commands =  'ifconfig vt1 down ; ifconfig ; sleep 1 ; ifconfig vt1 192.168.111.11 up'
    else :
        commands = 'ifconfig eth1 down ; ifconfig ; sleep 1 ; ifconfig eth1 192.168.111.11 up'
    test_step = 'Execute commands define above before call StartFindService in fusion application'
    stdin, stdout, stderr = ssh_client.exec_command(commands)
    test_step = 'Wait until link is up and check if application enter in Searching for Service state'
    time.sleep(2) # allow the finds to arrive. 2 seconds shall be enough
    for i in range(4):
        data = utils.get_sd(multicast_sd_sock, timeout=settings.max_timing_in_repetition + settings.margin_error)
        someip = SOMEIP(data[0:len(SOMEIP())])
        assert someip.session_id == i + 1
        utils.verify_find(data)

