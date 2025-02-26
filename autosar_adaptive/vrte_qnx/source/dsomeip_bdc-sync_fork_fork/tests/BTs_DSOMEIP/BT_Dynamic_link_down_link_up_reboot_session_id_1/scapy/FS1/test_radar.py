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
class someip_dynamic_IT_DSOMEIP_Dynamic_link_down_link_up_reboot_session_id_1_radar():
    pass

class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str

class settings:
    """
    Settings class.
    """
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
    session_id = 0
    sd_session_id = 0
    event2Counter = 0xFF
    event3000Counter = 1000
    old_sd_session_id = 1
    
    """
    Timing for interface to be down
    """
    DOWN_TIME: float = 4

class TestCommand(str, Enum):
    START                    = 'S'
    SEND_OFFER               = '1'
    SEND_STOP_OFFER          = '2'
    SEND_UPDATE_RATE         = '3'
    SEND_BRAKE_EVENT         = '4'
    SEND_PARKING_BRAKE_EVENT = '5'
    EXIT                     = 'E'    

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
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_fusion_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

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
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00752,PRS_SOMEIPSD_00457")
def test_session_id_for_offer_after_stop_offer_link_down_link_up(multicast_sd_sock, control_channel: serv_sock_utils.ServSock,ssh_client):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START # tests started
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP, ttl = 50)
    test_step = "Call StopOfferService to reach Not Ready state by Service-status == down"
    control_channel.send_message(TestCommand.SEND_STOP_OFFER)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_STOP_OFFER
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Stop Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP, ttl = 0)

    test_step = 'Find OS name'
    os_name = get_os_info(ssh_client).name  
    test_step = 'Define commands needed to be run in ssh'    
    if os_name != 'QNX' :
        commands = f'ifconfig eth1 down ; ifconfig ; sleep {settings.DOWN_TIME}  ; ifconfig eth1 192.168.111.10 up'
    else:
        commands = f'ifconfig vt1 down ; ifconfig ; sleep {settings.DOWN_TIME}  ; ifconfig vt1 192.168.111.10 up'
    test_step = 'Trigger StartOfferService when link is down'
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_OFFER
    stdin, stdout, stderr = ssh_client.exec_command(commands)
    print(stdout.read().decode())
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')
    test_step = 'Wait until link is up and check if first received offer has session_id == 1'
    time.sleep(4) #allow the commands to be executed
    for i in range(4):
        data = utils.get_sd(multicast_sd_sock)
        someip = SOMEIP(data[0:len(SOMEIP())])
        assert someip.session_id == i + 1
        utils.verify_offer(data, utils.protocol_type.UDP, ttl = 50)

	
@order(2)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe(unicast_sd_sock,unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    event_groups = [0x02, 0x03]
    test_step = 'Send Subscribe eventgroup 0x02, 0x03'
    for event_group in event_groups:
        utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x03'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id]
    data = [data1, data2]
    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings)
        index +=1

@order(4)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00464")
def test_receive_initial_events(unicast_udp_fusion_sock):
    '''

    Tests whether initial events arrive after first Subscribe
    '''
    test_step = 'Wait for initial events'
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data1))

    payload1 = bytearray([0x00, 0x00, 0x00, 0x00])
    test_step = 'Verify initial events'

    utils.verify_message(data1, utils.someip_msg_info(data1.event_id, 0x00, 0, 0x02, payload1))

@order(5)
@tests("SC_DSOMEIP_LIB")
def test_notify(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    commands = [TestCommand.SEND_PARKING_BRAKE_EVENT, 
                TestCommand.SEND_UPDATE_RATE
    ]
    
    for command in commands:
        control_channel.send_message(command)
        assert control_channel.get_message(1, 1) == command

    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3'
    print(test_step)
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data1))
    data2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data2))

    # Events and Field Notification don't come in a particular order
    data_events = [data1.event_id, data2.event_id]
    data = [data1, data2]

    events = [0x02, 0xbb8]
    payload1 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    payload2 = bytearray([0x00, 0x00, 0x0b, 0xb8])
    payload = [payload1, payload2]

    # Initialize counter of 0x02 event (exact counter depend on timing of subscribe)
    assert (0x02 in data_events)
    event2Payload = data[data_events.index(0x02)].payload
    assert (len(event2Payload) == len(payload1))
    settings.event2Counter = bytes(event2Payload)[9]
    payload1[9] = settings.event2Counter

    # Initialize counter of 0xbb8 event (exact counter depend on timing of subscribe)
    assert (0xbb8 in data_events)
    event3000Payload = data[data_events.index(0xbb8)].payload
    assert (len(event3000Payload) == len(payload2))
    settings.event3000Counter = int.from_bytes(bytes(event3000Payload),"big")
    payload2[0:4] = settings.event3000Counter.to_bytes(4, byteorder='big')
    settings.event3000Counter

    # Verify Notifications received
    index = 0
    for event in events:
        assert (event in data_events)
        test_step = 'Verify Notification message '+hex (event)
        print(test_step + ' at index '+str(data_events.index(event)))
        utils.verify_message(data[data_events.index(event)], utils.someip_msg_info(event, 0x00, 0, 0x02, payload[index]))
        index +=1

@order(6)
@tests("SC_DSOMEIP_SD_LIB")
def test_after_link_down_link_up_initial_wait(ssh_client):

    test_step = 'Find OS name'
    os_name = get_os_info(ssh_client).name  

    test_step = 'Define commands needed to be run in ssh'    
    if os_name != 'QNX' :
        commands = f'ifconfig eth1 down ; ifconfig ; sleep {settings.DOWN_TIME}  ; ifconfig eth1 192.168.111.10 up'
    else:
        commands = f'ifconfig vt1 down ; ifconfig ; sleep {settings.DOWN_TIME}  ; ifconfig vt1 192.168.111.10 up'

    test_step = 'Execute commands defined above'
    stdin, stdout, stderr = ssh_client.exec_command(commands)
    print(stdout.read().decode())
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')


@order(7)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00457")
def test_session_id_and_reboot_flag(multicast_sd_sock, unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Verify if the reboot flag is set and session id == 1 after link_down_link_up
    '''
    time.sleep(4) # wait for the reboot to be performed
    print('\nwaiting to receive offer service message')
    data = utils.get_sd(multicast_sd_sock)
    someip = SOMEIP(data[0:len(SOMEIP())])
    try:
        while someip.session_id > settings.old_sd_session_id:
            settings.old_sd_session_id = someip.session_id
            data = utils.get_sd(multicast_sd_sock, timeout = 0.1)
            someip = SOMEIP(data[0:len(SOMEIP())])
    except socket.timeout:
        print(f'Flushed! {settings.old_sd_session_id - 1}')
    test_step = 'Verify Session_id and Reboot flag'
    sd = SD(data[len(SOMEIP()):len(data)])
    someip = SOMEIP(data[0:len(SOMEIP())])
    assert sd.flags == 0xc0                         #Reboot, Unicast, and EIDC flags set.
    assert someip.session_id == 1                   #Session_id specified in the PRS_SOMEIPSD_00457


@order(8)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_EXT_0000308,PRS_SOMEIPSD_EXT_0000309")
def test_subscribe_status_is_not_subscribed(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Try to read from unicast_udp_fusion_sock events before subscribe after link goes down and up again
    '''
    test_step = "Check that events are not sent before subscribe to prove that subscribe status is Not Subscribed"
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1) # Test PRS_SOMEIPSD_EXT_0000308/0309
        pytest.fail("Unexpected event before valid subscribe")

@order(9)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe_again(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe again to Event Groups, waits for Subscribe ACK
    '''

    event_groups = [0x02, 0x03]
    test_step = 'Send Subscribe eventgroup 0x02, 0x03'
    for event_group in event_groups:
        utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x02, 0x03'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id]
    data = [data1, data2]

    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings)
        index +=1

@order(10)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00464")
def test_receive_initial_events_again(unicast_udp_fusion_sock):
    '''

    Tests whether initial events arrive after 2nd Subscribe
    '''
    test_step = 'Wait for initial events'
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data1))

    payload1 = bytearray([0x00, 0x00, 0x13, 0x88])
    test_step = 'Verify initial events'

    utils.verify_message(data1, utils.someip_msg_info(data1.event_id, 0x00, 0, 0x02, payload1))

@order(11)
@tests("SC_DSOMEIP_LIB")
def test_notify_again(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    
    # Request the desired event notifications
    
    commands = [TestCommand.SEND_PARKING_BRAKE_EVENT, 
                TestCommand.SEND_UPDATE_RATE
    ]
    
    for command in commands:
        control_channel.send_message(command)
        assert control_channel.get_message(1, 3) == command

    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3'
    print(test_step)
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data1))
    data2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data2))

    # Events and Field Notification don't come in a particular order
    data_events = [data1.event_id, data2.event_id]
    data = [data1, data2]

    events = [0x02, 0xbb8]
    payload1 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfa])
    payload2 = bytearray([0x00, 0x00, 0x1b, 0x58])
    payload = [payload1, payload2]
    # Verify counter of 0x02 event (counter should decrease)
    assert (0x02 in data_events)
    event2Payload = data[data_events.index(0x02)].payload
    assert (len(event2Payload) == len(payload1))
    event2Counter = bytes(event2Payload)[9]
    assert (event2Counter < settings.event2Counter)
    payload1[9] = event2Counter

    # Verify counter of 0xbb8 event (counter should increase with 1000 steps)
    assert (0xbb8 in data_events)
    event3000Payload = data[data_events.index(0xbb8)].payload
    assert (len(event3000Payload) == len(payload2))
    event3000Counter = int.from_bytes(bytes(event3000Payload),"big")
    payload2[0:4] = event3000Counter.to_bytes(4, byteorder='big')
    index = 0
    for event in events:
        assert (event in data_events)
        test_step = 'Verify Notification message '
        print(test_step + hex (event)+' at index '+str(data_events.index(event)))
        utils.verify_message(data[data_events.index(event)], utils.someip_msg_info(event, 0x00, 0, 0x02, payload[index]))
        index +=1

@order(12)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00752,PRS_SOMEIPSD_00457")
def test_offer_did_not_come_with_link_down(multicast_sd_sock, ssh_client, control_channel):
    '''
    Test Design
    -----------

    Call start_offer_service when link is down to show stat initial_wait start after link is up
    '''
    max_timing_in_repetition = 0.8
    margin_error = 0.2
    count = 0
    test_step = 'Flush sd multicast socket'
    try:
        while True:
            data = utils.get_sd(multicast_sd_sock, 0.1)
            count +=1
    except socket.timeout:
        print(f'Flushed! {count}')

    test_step = 'Find OS name'
    os_name = get_os_info(ssh_client).name  
    test_step = 'Define commands needed to be run in ssh'    
    if os_name != 'QNX' :
        commands = f'ifconfig eth1 down ; ifconfig ; sleep {settings.DOWN_TIME}  ; ifconfig eth1 192.168.111.10 up'
    else:
        commands = f'ifconfig vt1 down ; ifconfig ; sleep {settings.DOWN_TIME}  ; ifconfig vt1 192.168.111.10 up'
    test_step = 'Execute commands defined above'
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_OFFER
    stdin, stdout, stderr = ssh_client.exec_command(commands)
    with pytest.raises(socket.timeout):
        utils.get_sd(multicast_sd_sock, timeout=max_timing_in_repetition + margin_error)
    print(stdout.read().decode())
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')
    test_step = 'Wait until link is up and check if application enter independently in Searching for Service state'
    time.sleep(3) #allow the commands to be executed
    for i in range(4):
        data = utils.get_sd(multicast_sd_sock, timeout=max_timing_in_repetition + margin_error)
        someip = SOMEIP(data[0:len(SOMEIP())])
        assert someip.session_id == i + 1