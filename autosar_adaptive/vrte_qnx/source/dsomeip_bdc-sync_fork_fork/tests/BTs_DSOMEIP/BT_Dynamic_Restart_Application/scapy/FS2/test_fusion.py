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
import time
# This acts in a similar way to radar, interacting with the fusion C++ application.

import os
import sys
import pytest
from enum import Enum
import paramiko

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *

from utils import serv_sock_utils
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Restart_Application_server():
    pass

class TestCommand(str, Enum):
    START_TEST         = 'S'
    SEND_SUBSCRIBE     = '1'
    RECEIVED_OFFER     = '2'
    START_LAUNCHER     = '3'
    KILL_GATEWAY       = '4'
    GATEWAY_KILLED     = '5'
    EXIT               = 'E'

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

@pytest.fixture(name="unicast_tcp_radar_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="radar_reconnect", scope="module")
def fixture_radar_connection_new(unicast_tcp_radar_sock, control_channel):
    unicast_tcp_radar_sock.listen(2)
    # send subscribe in order to trigger the tcp connection from order(3)
    # this command also serves as the command for order(4)
    # you must send the subscribes after listen(2) but before accept
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 2) == TestCommand.SEND_SUBSCRIBE
    unicast_tcp_radar_sock.settimeout(2)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection

@pytest.fixture(name="radar_connection", scope="module")
def fixture_radar_connection(unicast_tcp_radar_sock, control_channel):
    unicast_tcp_radar_sock.listen(2)
    # send subscribe in order to trigger the tcp connection from order(3)
    # this command also serves as the command for order(4)
    # you must send the subscribes after listen(2) but before accept
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 2) == TestCommand.SEND_SUBSCRIBE
    unicast_tcp_radar_sock.settimeout(2)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_tcp_radar_sock_reconnect", scope="module")
def fixture_unicast_tcp_radar_sock_reconnect():
    sock = sockets.udp_socket_class(network_settings.tcp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    del s

@pytest.fixture(name="control_channel_launcher", scope="module")
def fixture_control_channel_launcher():
    s = serv_sock_utils.ServSock('', 31340)
    yield s
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    msg = control_channel.get_message(1)
    assert msg == TestCommand.START_TEST
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock, ttl=3)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 2) == TestCommand.RECEIVED_OFFER

 
@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_tcp_connection(radar_connection):
    '''
    Test Design
    -----------
    The fixture waits for a subscribe to a tcp eventgroup to connect, it won't work otherwise
    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'
 

@order(3)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = {
        0x01: utils.protocol_type.UDP,
        0x02: utils.protocol_type.TCP,
    }
    # subscribe command has been sent in order(2) when the fixture was made
    expected_events = set(expected_event_groups.keys())
    received_events = set()
    while received_events < expected_events:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_events.add(event_group)
        event_group_protocol = expected_event_groups[event_group]
        # check other fields except event group here:
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        utils.verify_subscribe(data, event_group, event_group_protocol, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert received_events == expected_events

@order(4)
@tests("SC_DSOMEIP_LIB")
def test_send_notification(radar_connection, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends notification on TCP and UDP for the subscribed events and fields
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

@order(5)
@tests("SC_DSOMEIP_SD_LIB, SC_DSOMEIP_LIB")
def test_stop_application_and_verify_stop_subscribe(radar_connection, multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send the exit signal on control_channel to stop application and waits for unsubscribe message to confirm that applicaiton is stopped
    '''
    control_channel.send_message(TestCommand.EXIT)
    assert control_channel.get_message(1, 1) == TestCommand.EXIT
    test_step = 'Test if tcp socket is closed in less than 2s after killing the application'
    utils.verify_close_tcp_connection(settings, multicast_sd_sock, timeout = 1.5)
    test_step = 'Receive UnSubscribe'
    print(test_step)

    expected_event_groups = {
        0x01: utils.protocol_type.UDP,
        0x02: utils.protocol_type.TCP,
    }
    expected_events = set(expected_event_groups.keys())
    received_events = set()
    while received_events < expected_events:
        data = utils.get_sd_ignore_type(unicast_sd_sock,[0x00, 0x01])
        test_step = 'Verify UnSubscribe message'
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_events.add(event_group)
        event_group_protocol = expected_event_groups[event_group]
        # check the other fields:
        utils.verify_unsubscribe(data, event_group, event_group_protocol, settings)
    assert received_events == expected_events
    radar_connection.close()

@order(6)
def test_restart_application(control_channel: serv_sock_utils.ServSock, control_channel_launcher):
    '''
    Test Design
    -----------

    Send to the launcher message to trigger starting of the application and test if it starts
    '''
    test_step = 'Send message to launcher to trigger starting the application'
    control_channel_launcher.send_message(TestCommand.START_LAUNCHER)
    test_step = 'Create the socket for control_channel again'
    print(test_step)
    control_channel.accept()
    test_step = 'Receive the start signal that confirm that application started'
    assert control_channel.get_message(1, 3) == TestCommand.START_TEST 

@order(7)
@tests("SC_DSOMEIP_SD_LIB")
def test_create_proxy_again(multicast_sd_sock, control_channel: serv_sock_utils.ServSock, unicast_tcp_radar_sock_reconnect) :
    '''
    Test Design
    -----------

    Send Offer Service and create proxy
    '''
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock, ttl=3)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 2) == TestCommand.RECEIVED_OFFER


@order(8)
@tests("SC_DSOMEIP_LIB")
def test_setup_tcp_connection_again(radar_reconnect):
    '''
    Test Design
    -----------

    The fixture waits for a subscribe to a tcp eventgroup to connect, it won't work otherwise
    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''

    test_step = 'Verify that TCP connection can be accepted'


@order(9)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe_again(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = {
        0x01: utils.protocol_type.UDP,
        0x02: utils.protocol_type.TCP,
    }
    # subscribe command has been sent in order(8) when the fixture was made
    expected_events = set(expected_event_groups.keys())
    received_events = set()
    while received_events < expected_events:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_events.add(event_group)
        event_group_protocol = expected_event_groups[event_group]
        # check other fields except event group here:
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        utils.verify_subscribe(data, event_group, event_group_protocol, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert received_events == expected_events

@order(10)
@tests("SC_DSOMEIP_LIB")
def test_send_notification_again(unicast_udp_radar_sock, radar_reconnect , control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends notification on TCP and UDP for the subscribed events and fields
    '''
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_reconnect)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

@order(11)
@tests("SC_DSOMEIP_LIB")
def test_closing_tcp_socket_after_killing_gateway(control_channel_launcher, multicast_sd_sock):
    '''
    Test Design
    -----------

    Send message to the launcher to trigger killing of the gateway and test tcp socket closing timing
    '''
    test_step = "Send the message to launcher to trigger killing the application"
    print(test_step)
    control_channel_launcher.send_message(TestCommand.KILL_GATEWAY)
    assert control_channel_launcher.get_message() == TestCommand.GATEWAY_KILLED, pytest.fail('ERROR! Gateway WAS NOT KILLED!')
    print('Gateway killed successfully!')