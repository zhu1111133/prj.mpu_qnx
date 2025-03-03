# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
#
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
import time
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
class someip_dynamic_link_down_link_up_TTL_client():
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
    TTL defined
    """
    Offer_TTL = 4
    Subscribe_TTL = 4
    """
    SOMEIP session id
    """
    session_id = 0
    sd_session_id = 0
    event2Counter = 0xFF
    event3000Counter = 1000
    old_sd_session_id = 1

    m_id_adjust = 0x0fa0                # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id_adjust = 0xb00

    # for "Feature 54096: [COM] Sync method connection between APP and P-IPC daemon"
    fixed_54096_for_test_method_call_while_link_down = False                # for @order(5) test_method_call_while_link_down
    fixed_54096_for_test_method_call_after_ttl_expire = False               # for @order(6) test_method_call_after_ttl_expire
    fixed_54096_for_test_method_call_while_link_down_and_ttl_expire = False # for @order(7) test_method_call_while_link_down_and_ttl_expire
    # Due to this effect (Feature 54096), some tests do not give the expected results.
    # The expected results are if above flags are True. See the use of above flags in this code.

class TestCommand(str, Enum):
    START                         = 'S'
    SEND_OFFER                    = '1'
    SEND_UPDATE_RATE              = '2'
    SEND_BRAKE_EVENT              = '3'
    SEND_PARKING_BRAKE_EVENT      = '4'
    WAIT_SEND_PARKING_BRAKE_EVENT = '5'
    WAIT_ADJUST_RESPONSE          = '6'
    WAIT_ADJUST_RESPONSE_TTL      = '7'
    EXIT                          = 'E'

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

@pytest.fixture(name="unicast_tcp_fusion_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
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

@pytest.fixture(name="wait_offer_service_and_setup_connection", scope="module", autouse=True)
def fixture_wait_offer_service_and_setup_connection(control_channel, multicast_sd_sock, unicast_tcp_fusion_sock):
    assert control_channel.get_message(1, 1) == TestCommand.START # tests started

    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER

    # Receive Offer Service
    data = utils.get_sd(multicast_sd_sock)

    # Verify Offer Service message
    utils.verify_offer(data, utils.protocol_type.UDP_TCP, ttl = 4)

    # Connect tcp
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)

def send_subscribe_and_verify_subscribe_ack(unicast_sd_sock):
    event_groups = [0x02, 0x03]

    test_step = 'Send Subscribe eventgroup 0x02, 0x03'
    for event_group in event_groups: 
        utils.send_subscribe(event_group, 4, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)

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
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, ttl=4)
        index +=1

def not_receive_event(unicast_tcp_fusion_sock):
    test_step = 'Not receive event notifications from eventgroup:0x2'
    print(test_step)
    result = False
    try:
        data1 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 1)
        print("\nReceive event message")
    except socket.timeout:
        print("\nNot receive event message")
        result = True
    assert result

def receive_initial_event(unicast_tcp_fusion_sock, payload):
    # Receive initial event
    data = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 10)
    print(repr(data))

    # Verify that initial event is correct
    utils.verify_message(data, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload))

def request_events_and_receive_events(control_channel, unicast_tcp_fusion_sock, payload1, payload2):
    commands = [TestCommand.SEND_PARKING_BRAKE_EVENT,
                TestCommand.SEND_UPDATE_RATE
    ]
    
    for command in commands:
        control_channel.send_message(command)
        assert control_channel.get_message(1, 1) == command
        time.sleep(0.1)

    test_step = 'Receive event notifications'
    print(test_step)
    data1 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data1))
    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data2))

    # Events and Field Notification don't come in a particular order
    data_events = [data1.event_id, data2.event_id]
    data = [data1, data2]

    events = [0x02, 0xbb8]
    payload = [payload1, payload2]

    # Verify counter of 0x02 event
    assert (0x02 in data_events)
    event2Payload = data[data_events.index(0x02)].payload
    assert (len(event2Payload) == len(payload1))
    settings.event2Counter = bytes(event2Payload)[9]
    payload1[9] = settings.event2Counter

    # Verify counter of 0xbb8 event
    assert (0xbb8 in data_events)
    event3000Payload = data[data_events.index(0xbb8)].payload
    assert (len(event3000Payload) == len(payload2))
    settings.event3000Counter = int.from_bytes(bytes(event3000Payload),"big")
    payload2[0:4] = settings.event3000Counter.to_bytes(4, byteorder='big')

    # Verify Notifications received
    test_step = 'Verify that received event notifications are correct'
    index = 0
    for event in events:
        assert (event in data_events)
        s = 'Verify Notification message '+hex (event)
        print(s + ' at index '+str(data_events.index(event)))
        utils.verify_message(data[data_events.index(event)], utils.someip_msg_info(event, 0x00, 0, 0x02, payload[index]))
        index +=1

def receive_offer_service(control_channel, multicast_sd_sock, check_session_id = True):
    time.sleep(2) # wait for the reboot to be performed
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER

    # Receive Offer Service
    data = utils.get_sd(multicast_sd_sock)
    someip = SOMEIP(data[0:len(SOMEIP())])
    session_id = 1
    try:
        while someip.session_id > settings.old_sd_session_id:
            settings.old_sd_session_id = someip.session_id
            data = utils.get_sd(multicast_sd_sock, timeout = 0.1)
            someip = SOMEIP(data[0:len(SOMEIP())])
    except socket.timeout:
        print(f'Flushed! {settings.old_sd_session_id - 1}')
        if (check_session_id == False):
            session_id = someip.session_id

    # Verify Offer Service message (Verify Session_id and Reboot flag)
    sd = SD(data[len(SOMEIP()):len(data)])
    someip = SOMEIP(data[0:len(SOMEIP())])
    assert sd.flags == 0xc0                         #Reboot, Unicast, and EIDC flags set.
    assert someip.session_id == session_id          #Session_id specified in the PRS_SOMEIPSD_00457
    settings.old_sd_session_id = 1

def not_receive_message(unicast_tcp_fusion_sock):
    result = False
    try:
        message = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 5)
        print("\nReceive message: "+repr(message))
    except socket.timeout:
        print("\nNot receive message")
        result = True
    assert result

def send_method_call_message(unicast_tcp_fusion_sock, m_id, c_id):
    payload = bytearray([0x00,0x00,0x00,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, sock= unicast_tcp_fusion_sock)

def verify_method_call_response_message(message, m_id, c_id):
    payload = bytearray([0x01, 0x00, 0x00, 0x01, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x01, 0x00])
    for i in range(256):
        payload.append(i % 0x100)
    utils.verify_message(message, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB")
def test_event_before_subscribe(control_channel, unicast_tcp_fusion_sock, unicast_sd_sock, wait_offer_service_and_setup_connection):
    '''
    Test Design
    -----------

    Occurs a event before Subscribe.
    If not Subscribe yet, event message is cleared and not sent.
    And event that occurs before Subscribe is not notified after Subscribe.
    '''
    test_step = 'Requests the parkingBrakeEvent event to radar app before Subscribe'
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_PARKING_BRAKE_EVENT

    test_step = 'Verifies that message for the parkingBrakeEvent event is not received'
    not_receive_event(unicast_tcp_fusion_sock)

    test_step = 'Sends Subscribe and receives Subscribe ACK'
    send_subscribe_and_verify_subscribe_ack(unicast_sd_sock)

    test_step = 'Receives initial event'
    payload = bytearray([0x00, 0x00, 0x00, 0x00])
    receive_initial_event(unicast_tcp_fusion_sock, payload)

    test_step = 'Verifies that message for the parkingBrakeEvent event sent before Subscribe is not received'
    not_receive_event(unicast_tcp_fusion_sock)

    test_step = 'Requests events to radar app again after Subscribe, and then confirms that receives events messages'
    payload1 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfe])
    payload2 = bytearray([0x00, 0x00, 0x0b, 0xb8])
    request_events_and_receive_events(control_channel, unicast_tcp_fusion_sock, payload1, payload2)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_event_while_link_down(ssh_client, control_channel, unicast_tcp_fusion_sock, multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Occurs a event while link is down.
    If link is down, event message is cleared and not sent.
    And event that occurs while link is down is not notified after link is up.
    '''
    # Find OS name
    os_name = get_os_info(ssh_client).name

    # Send event after 3 seconds
    test_step = 'Requests to radar app that the parkingBrakeEvent event occurs while link is down'
    control_channel.send_message(TestCommand.WAIT_SEND_PARKING_BRAKE_EVENT)

    # Define commands needed to be run in ssh
    if os_name != 'QNX' :
        commands =  'ifconfig eth1 down ; ifconfig ; sleep 1 ; ifconfig eth1 192.168.111.10 up'
    else:
        commands = 'ifconfig vt1 down ; ifconfig ; sleep 1 ; ifconfig vt1 192.168.111.10 up'

    test_step = 'Executes link down command, and then executes link up command after sleep 5 seconds'
    stdin, stdout, stderr = ssh_client.exec_command(commands)

    # Wait until link up
    time.sleep(1)

    assert control_channel.get_message(1, 5) == TestCommand.SEND_PARKING_BRAKE_EVENT
    test_step = 'Verifies that message for the parkingBrakeEvent event sent while link is down is not received after link is up (after 10 seconds)'
    not_receive_event(unicast_tcp_fusion_sock)

    test_step = 'Receives Offer Service'
    receive_offer_service(control_channel, multicast_sd_sock)

    test_step = 'Sends Subscribe and receives Subscribe ACK'
    send_subscribe_and_verify_subscribe_ack(unicast_sd_sock)

    test_step = 'Receives initial event'
    payload = bytearray([0x00, 0x00, 0x0b, 0xb8])
    receive_initial_event(unicast_tcp_fusion_sock, payload)

    test_step = 'Verifies that message for the parkingBrakeEvent event sent while link is down is not received after Subscribe again'
    not_receive_event(unicast_tcp_fusion_sock)

    test_step = 'Requests events to radar app again after Subscribe, and then confirms that receives events messages'
    payload1 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfc])
    payload2 = bytearray([0x00, 0x00, 0x1b, 0x58])
    request_events_and_receive_events(control_channel, unicast_tcp_fusion_sock, payload1, payload2)


@order(3)
@tests("SC_DSOMEIP_LIB")
def test_event_after_ttl_expire(control_channel, unicast_tcp_fusion_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for Subscribe TTL (4 seconds) to expires. 
    And then, Occurs a event after Subscribe TTL expires.
    If Subscribe TTL expires, event message is cleared and not sent.
    And event that occurs while Subscribe TTL expires is not notified after Subscribe again.

    Test Config
    -----------

    <TIME-TO-LIVE>4</TIME-TO-LIVE>
    '''
    test_step = 'Waits 4 seconds for Subscribe TTL (4 seconds) to expires'
    time.sleep(settings.Subscribe_TTL)

    test_step = 'Requests the parkingBrakeEvent event to radar app after Subscribe TTL expires'
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 5) == TestCommand.SEND_PARKING_BRAKE_EVENT

    test_step = 'Verifies that message for the parkingBrakeEvent event sent while Subscribe TTL has expired is not received'
    not_receive_event(unicast_tcp_fusion_sock)

    test_step = 'Sends Subscribe and receives Subscribe ACK'
    send_subscribe_and_verify_subscribe_ack(unicast_sd_sock)

    test_step = 'Receives initial event'
    payload = bytearray([0x00, 0x00, 0x1b, 0x58])
    receive_initial_event(unicast_tcp_fusion_sock, payload)

    test_step = 'Verifies that message for the parkingBrakeEvent event sent while Subscribe TTL has expired is not received after Subscribe again'
    not_receive_event(unicast_tcp_fusion_sock)

    test_step = 'Requests events to radar app again after Subscribe, and then confirms that receives events messages'
    payload1 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfa])
    payload2 = bytearray([0x00, 0x00, 0x2a, 0xf8])
    request_events_and_receive_events(control_channel, unicast_tcp_fusion_sock, payload1, payload2)


@order(4)
@tests("SC_DSOMEIP_LIB")
def test_event_while_link_down_and_ttl_expire(ssh_client, control_channel, unicast_tcp_fusion_sock, multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Occurs a event while link is down.
    If link is down, event message is cleared and not sent.
    And then, If Subscribe TTL (4 seconds) expires while link is down,
    event that occurs while link is down is not notified even if link comes up.

    Test Config
    -----------

    <TIME-TO-LIVE>4</TIME-TO-LIVE>
    '''
    # Find OS name
    os_name = get_os_info(ssh_client).name

    # Send event after 2 seconds
    test_step = 'Requests to radar app that the parkingBrakeEvent event occurs while link is down'
    control_channel.send_message(TestCommand.WAIT_SEND_PARKING_BRAKE_EVENT)

    # Define commands needed to be run in ssh
    if os_name != 'QNX' :
        commands =  'ifconfig eth1 down ; ifconfig ; sleep 5 ; ifconfig eth1 192.168.111.10 up'
    else:
        commands = 'ifconfig vt1 down ; ifconfig ; sleep 5 ; ifconfig vt1 192.168.111.10 up'
    
    test_step = 'Executes link down command, and then executes link up command after sleep 4 seconds'
    stdin, stdout, stderr = ssh_client.exec_command(commands)

    # Wait until TTL expires
    time.sleep(settings.Subscribe_TTL + 1)

    assert control_channel.get_message(1, 5) == TestCommand.SEND_PARKING_BRAKE_EVENT
    test_step = 'Verifies that message for the parkingBrakeEvent event sent while link is down is not received after link is up and Subscribe TTL expires (after 5 seconds)'
    not_receive_event(unicast_tcp_fusion_sock)

    test_step = 'Receives Offer Service'
    receive_offer_service(control_channel, multicast_sd_sock)

    test_step = 'Sends Subscribe and receives Subscribe ACK'
    send_subscribe_and_verify_subscribe_ack(unicast_sd_sock)

    test_step = 'Receives initial event'
    payload = bytearray([0x00, 0x00, 0x27, 0x10])

    receive_initial_event(unicast_tcp_fusion_sock, payload)
    test_step = 'Verifies that message for the parkingBrakeEvent event sent while link is down is not received after Subscribe again'
    not_receive_event(unicast_tcp_fusion_sock)

    test_step = 'Requests events to radar app again after Subscribe, and then confirms that receives events messages'
    payload1 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xf8])
    payload2 = bytearray([0x00, 0x00, 0x3a, 0x98])
    request_events_and_receive_events(control_channel, unicast_tcp_fusion_sock, payload1, payload2)


@order(5)
@tests("SC_DSOMEIP_LIB")
def test_method_call_while_link_down(ssh_client, control_channel, unicast_tcp_fusion_sock, multicast_sd_sock):
    '''
    Test Design
    -----------

    Executes a method call while link is down.
    If link is down, response message for the method call is cleared and not sent.
    And then, confirms that response message for the method call while link is down is not sent after Offer Service after link is up.
    '''
    # Find OS name
    os_name = get_os_info(ssh_client).name

    # Define commands needed to be run in ssh
    if os_name != 'QNX' :
        commands =  'ifconfig eth1 down ; ifconfig ; sleep 3 ; ifconfig eth1 192.168.111.10 up'
    else:
        commands = 'ifconfig vt1 down ; ifconfig ; sleep 3 ; ifconfig vt1 192.168.111.10 up'

    # Send response after 2 seconds
    test_step = 'Requests to radar app that a method call response occurs while link is down (after 6 seconds)'
    control_channel.send_message(TestCommand.WAIT_ADJUST_RESPONSE)
    send_method_call_message(unicast_tcp_fusion_sock, settings.m_id_adjust, settings.c_id_adjust)

    test_step = 'Executes link down command, and then executes link up command after sleep 6 seconds'
    print(str(time.monotonic()) + " " + test_step)
    stdin, stdout, stderr = ssh_client.exec_command(commands)

    test_step = 'Verifies that method call while link is down is no response after link is up (after 6 seconds)'

    # Wait until link up
    time.sleep(settings.Offer_TTL + 2)
    print(str(time.monotonic()) + " " + test_step)

    # If problem in Feature #54096 is fixed, the following code may be better modified
    if settings.fixed_54096_for_test_method_call_while_link_down == False:
        # Receive method response back message
        message = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)

        # Verify method response back message
        verify_method_call_response_message(message, settings.m_id_adjust, settings.c_id_adjust)
    else:
        # Verify no response
        not_receive_message(unicast_tcp_fusion_sock)

    test_step = 'Receives Offer Service'
    receive_offer_service(control_channel, multicast_sd_sock)

    test_step = 'Verifies that no response after service starts'
    not_receive_message(unicast_tcp_fusion_sock)

    test_step = 'Executes a method call after service starts, and then confirms method call successful'

    # Send request for Adjust Method call
    send_method_call_message(unicast_tcp_fusion_sock, settings.m_id_adjust, settings.c_id_adjust)

    # Receive method response back message
    message = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)

    # Verify method response back message
    verify_method_call_response_message(message, settings.m_id_adjust, settings.c_id_adjust)


@order(6)
@tests("SC_DSOMEIP_LIB")
def test_method_call_after_ttl_expire(control_channel, unicast_tcp_fusion_sock, multicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for Offer Service TTL (4 seconds) to expires.
    And then, executes a method call after the service TTL expires.
    If the service TTL expires, response message for the method call is cleared and not sent.
    And then, confirms that response message for the method call while the service TTL expires is not sent after Offer Service again after the service TTL expires.

    Test Config
    -----------

    <SERVICE-OFFER-TIME-TO-LIVE>4</SERVICE-OFFER-TIME-TO-LIVE>
    '''
    test_step = 'Waits 4 seconds for Offer Service TTL (4 seconds) to expires'
    time.sleep(settings.Offer_TTL)

    test_step = 'Requests a method call to radar app after Offer Service TTL expires'
    # Sends request for Adjust Method call
    send_method_call_message(unicast_tcp_fusion_sock, settings.m_id_adjust, settings.c_id_adjust)

    test_step = 'Verifies that method call after the service TTL expires is no response'

    # If problem in Feature #54096 is fixed, the following code may be better modified
    if settings.fixed_54096_for_test_method_call_after_ttl_expire == False:
        # Receive method response back message
        message = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)

        # Verify method response back message
        verify_method_call_response_message(message, settings.m_id_adjust, settings.c_id_adjust)
    else:
        # Verify no response
        not_receive_message(unicast_tcp_fusion_sock)

    test_step = 'Receives Offer Service'
    receive_offer_service(control_channel, multicast_sd_sock, check_session_id = False)

    test_step = 'Verifies that no response after service starts'
    not_receive_message(unicast_tcp_fusion_sock)

    test_step = 'Executes a method call after service starts, and then confirms method call successful'

    # Send request for Adjust Method call
    send_method_call_message(unicast_tcp_fusion_sock, settings.m_id_adjust, settings.c_id_adjust)

    # Receive method response back message
    message = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)

    # Verify method response back message
    verify_method_call_response_message(message, settings.m_id_adjust, settings.c_id_adjust)


@order(7)
@tests("SC_DSOMEIP_LIB")
def test_method_call_while_link_down_and_ttl_expire(ssh_client, control_channel, unicast_tcp_fusion_sock, multicast_sd_sock):
    '''
    Test Design
    -----------

    Executes a method call while link is down and the service TTL expires.
    If link is down and the service TTL expires, response message for the method call is cleared and not sent.
    And then, confirms that response message for the method call while link is down and the service TTL expires is not sent after Offer Service again after link is up.

    Test Config
    -----------

    <SERVICE-OFFER-TIME-TO-LIVE>4</SERVICE-OFFER-TIME-TO-LIVE>
    '''
    # Find OS name
    os_name = get_os_info(ssh_client).name

    # Define commands needed to be run in ssh
    if os_name != 'QNX' :
        commands =  'ifconfig eth1 down ; ifconfig ; sleep 1 ; ifconfig eth1 192.168.111.10 up'
    else:
        commands = 'ifconfig vt1 down ; ifconfig ; sleep 1 ; ifconfig vt1 192.168.111.10 up'

    # Send response after 4 seconds
    test_step = 'Requests to radar app that a method call response occurs while link is down (after 4 seconds)'
    control_channel.send_message(TestCommand.WAIT_ADJUST_RESPONSE_TTL)
    send_method_call_message(unicast_tcp_fusion_sock, settings.m_id_adjust, settings.c_id_adjust)

    test_step = 'Executes link down command, and then executes link up command after sleep 4 seconds'
    print(test_step)
    stdin, stdout, stderr = ssh_client.exec_command(commands)

    test_step = 'Verifies that method call while link is down is no response after link is up (after 4 seconds)'

    # Wait until link up
    time.sleep(settings.Offer_TTL)
    print(str(time.monotonic()) + " " + test_step)

    # If problem in Feature #54096 is fixed, the following code may be better modified
    if settings.fixed_54096_for_test_method_call_while_link_down_and_ttl_expire == False:
        # Receive method response back message
        message = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)

        # Verify method response back message
        verify_method_call_response_message(message, settings.m_id_adjust, settings.c_id_adjust)
    else:
        # Verify no response
        not_receive_message(unicast_tcp_fusion_sock)

    test_step = 'Receives Offer Service'
    receive_offer_service(control_channel, multicast_sd_sock)

    test_step = 'Verifies that no response after service starts'
    not_receive_message(unicast_tcp_fusion_sock)

    test_step = 'Executes a method call after service starts, and then confirms method call successful'

    # Send request for Adjust Method call
    send_method_call_message(unicast_tcp_fusion_sock, settings.m_id_adjust, settings.c_id_adjust)

    # Receive method response back message
    message = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, timeout=50.0)

    # Verify method response back message
    verify_method_call_response_message(message, settings.m_id_adjust, settings.c_id_adjust)

