#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================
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
import scapy.all as scapy
import time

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
class someip_dynamic_MultipleMessage_TCP_server():
    pass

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
    Objects that are used in order
    to build the accumulated messages into
    a single message
    """

    data  = object()

    data2 = object()

    data3 = object()

    data4 = object()

    

    

class TestCommand(str, Enum):
    START = 'S'
    SUBSCRIBE_BRAKE_EVENT = '1'
    SUBSCRIBE_UPDATE_RATE = '2'
    SEND_ADJUST = '3'
    FIELD_GETTER = '4'
    ADJUST_RESPONSE_OK = '5'
    BRAKE_RESPONSE_OK = '6'
    UPDATE_RATE_RESPONSE_OK = '7'
    FIELD_GETTER_RESPONSE_OK = '8'
    GET_SUBSCRIPTION_STATE   = '9'
    IS_SUBSCRIBED            = 'a'
    NOT_SUBSCRIBED           = 'b'
    EXIT = 'E'

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    assert s.get_message(1, 1) == TestCommand.START
    yield s
    s.send_message(TestCommand.EXIT)
    del s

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

@pytest.fixture(name="radar_connection", scope="module")
def fixture_radar_connection(unicast_tcp_radar_sock, control_channel):
    unicast_tcp_radar_sock.listen(2)
    control_channel.send_message(TestCommand.SUBSCRIBE_BRAKE_EVENT) #send 2 subscribes in order to establish the connection
    assert control_channel.get_message(1, 1) == TestCommand.SUBSCRIBE_BRAKE_EVENT
    control_channel.send_message(TestCommand.SUBSCRIBE_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SUBSCRIBE_UPDATE_RATE
    old_timeout = unicast_tcp_radar_sock.gettimeout()
    unicast_tcp_radar_sock.settimeout(20)
    connection, _ = unicast_tcp_radar_sock.accept()
    unicast_tcp_radar_sock.settimeout(old_timeout)
    yield connection

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock, 10)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock)




@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00362")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'
    print(test_step)


@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00141,PRS_SOMEIP_00142,PRS_SOMEIP_00535")
def test_tcp_multiple_message(unicast_sd_sock, radar_connection, control_channel):
    '''
    Test Design
    -----------
    Verify that the client can receive multiple TCP messages.
    The TCP messages are in the order of method (response), event, field notification, field (response).
    '''
    expected_event_groups = [0x01, 0x03]
    received_event_groups = list()
    for event in expected_event_groups:
        if event == 0x01:
            control_channel.send_message(TestCommand.SUBSCRIBE_BRAKE_EVENT)
            assert control_channel.get_message(1, 1) == TestCommand.SUBSCRIBE_BRAKE_EVENT
        elif event == 0x03:
            control_channel.send_message(TestCommand.SUBSCRIBE_UPDATE_RATE)
            assert control_channel.get_message(1, 1) == TestCommand.SUBSCRIBE_UPDATE_RATE
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        received_event_groups.append(event_group)
        
        test_step = 'Verify an Eventgroup Entry Type: Subscribe message for eventgroup '+hex(event_group)
        # check other fields except event group here:
        utils.verify_subscribe(data, event_group, utils.protocol_type.TCP, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    
    assert received_event_groups == expected_event_groups # subs for all events received
    
    test_step = 'Confirm subscription for both eventgroups'
    
    print(test_step)
    
    subscribe_counter = 0
    MAX_ATTEMPTS = 4 #the maximum number of attempts to get the subscribes for both eventgroups
    
    #if 4 attempts are made, then exit the loop and the test will fail below
    while subscribe_counter < MAX_ATTEMPTS:
        control_channel.send_message(TestCommand.GET_SUBSCRIPTION_STATE) #get the current subscription state
        msg = control_channel.get_message(1)
        if msg == TestCommand.IS_SUBSCRIBED: #if subscribed, then exit
            print('Subscribe confirmed')        
            break 
        else: #otherwise, wait for the subscribe to be done
            print('Still waiting for subscribe to be done...')
            time.sleep(0.1)
            subscribe_counter += 1
    
    print(subscribe_counter)
    assert subscribe_counter in range(0, 3) # could be 0, 1 or 2


    
@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00141,PRS_SOMEIP_00142,PRS_SOMEIP_00535")
def test_receive_adjust(unicast_sd_sock, radar_connection, control_channel):
    test_step = 'Receive Request message (Adjust Method Call)'

    control_channel.send_message(TestCommand.SEND_ADJUST)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_ADJUST
    r = utils.get_message(radar_connection, utils.protocol_type.TCP)
    test_step = 'Verify Request message'

    payload = bytearray([0x00, 0x00, 0x00, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])

    session_id = 1
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00

    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, 0x00, payload))

@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00141,PRS_SOMEIP_00142,PRS_SOMEIP_00535")
def test_receive_field_getter(unicast_sd_sock, radar_connection, control_channel):
    session_id = 1
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    
    
    payload = bytearray([0x00, 0x00, 0x00, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    
    # Create method(0x0fa0) response
    first_payload_response = bytearray([0x01]) + payload
    settings.data = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", first_payload_response))

    # Create event 0x01 notification
    payload3 = bytearray([0x00, 0x00, 0x00, 0x0b, 0x01, 0x00, 0x00, 0x00, 0x06, 0x10, 0x20, 0x30, 0x40, 0x00, 0x01])
    settings.data2 = utils.create_message(utils.someip_msg_info(0x01, 0x00, 1, "NOTIFICATION", payload3))

    # Create event 0xbb8 notification
    payload4 = bytearray([0x00, 0x00, 0x03, 0xe8])
    settings.data3 = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, 2, "NOTIFICATION", payload4))

    test_step = 'Receive Request message (UpdateRate Get)'
    
    control_channel.send_message(TestCommand.FIELD_GETTER)

    assert control_channel.get_message(1, 1) == TestCommand.FIELD_GETTER

    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload5 = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(radar_connection, utils.protocol_type.TCP)
    
    test_step = 'Verify Request message'
    session_id = 2
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, 0x00, None))
    # Create Field Get(0x0bb9) responce
    settings.data4 = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", payload5))


@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00140,PRS_SOMEIP_00141,PRS_SOMEIP_00142,PRS_SOMEIP_00535")
def test_receive_adjust_once_again(unicast_sd_sock, radar_connection, control_channel):
    test_step = 'Receive Request message (Adjust Method Call)'
    
    payload = bytearray([0x00, 0x00, 0x00, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])

    control_channel.send_message(TestCommand.SEND_ADJUST)

    assert control_channel.get_message(1, 1) == TestCommand.SEND_ADJUST
    
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    r = utils.get_message(radar_connection, utils.protocol_type.TCP)
    
    
    test_step = 'Verify Request message'
    session_id = 3
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, session_id, 0x00, payload))

    test_step = 'Send the accumulated messages (0x0fa0, 0x01, 0xbb8, 0x0bb9)'
    utils.send_message(settings.data/settings.data2/settings.data3/settings.data4, utils.protocol_type.TCP, settings, radar_connection)
    
    #Now, get the status for each event/method : 0x0fa0, 0x01, 0xbb8, 0x0bb9
    #Confirm that the payloads are correctly received on the application side
    received_commands = set()
    expected_commands = {TestCommand.ADJUST_RESPONSE_OK,
                         TestCommand.BRAKE_RESPONSE_OK,
                         TestCommand.UPDATE_RATE_RESPONSE_OK,
                         TestCommand.FIELD_GETTER_RESPONSE_OK
                        }
    
    #expect exactly 4 commands, unordered
    #one confirmation for each event/method
    for i in range(4):
        msg = control_channel.get_message(1)
        received_commands.add(msg)
    
    print('Confirmations got from: ')
    for x in received_commands:
        print(x)
    
    assert received_commands == expected_commands

    second_payload_response = bytearray([0x01]) + payload
    test_step = 'Send Response message(0x0fa0) back with correct payload'
    
    # Create method(0x0fa0) responce
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, session_id, "RESPONSE", second_payload_response))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)


