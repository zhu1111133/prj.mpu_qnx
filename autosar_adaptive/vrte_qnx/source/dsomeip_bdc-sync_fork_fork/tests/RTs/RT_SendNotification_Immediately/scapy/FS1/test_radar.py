#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import pytest
import struct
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
class someip_dynamic_Notification_UDP_TCP_client():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_BRAKE_EVENT = '1'
    SEND_PARKING_BRAKE_EVENT = '2'
    SEND_UPDATE_RATE = '3'
    SEND_FRONT_OBJECT_DISTANCE = '4'
    SEND_OFFER = '5'
    PROCESS_METHOD_ADJUST = '6'
    EXIT = 'E'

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
    event1Counter = 0
    event2Counter = 0xFF
    event3000Counter = 1000
    loop_count = 100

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
    assert s.get_message(1, 1) == TestCommand.EXIT
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_receive_offerservice(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arrival of the offer service from radar
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    test_step = 'Receive Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)

@order(2)
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)

@order(3)
def test_udp_send_event_notification_immediately_after_subscribe(unicast_sd_sock, unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Repeat the following process while connected on UDP :
    Sends subscribe to event group, waits for subscribe ack
    Radar sends notification immediately after being subscribed
    Waits for event notification from radar
    Sends unsubscribe to event group
    '''
    m_id = event_id = 0x01
    c_id = 0x00
    message_type = 0x02
    payload_data = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40])

    for i in range(settings.loop_count):
        print('order(3) count : ', i)
        test_step = 'Send Subscribe eventgroup 0x01'
        utils.send_subscribe(event_id, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)
        test_step = 'Receive Subscribe Ack eventgroup 0x01'
        data_subscribe_ack = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
        control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
        assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
        test_step = 'Receive Notification message'
        data_receive = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)

        test_step = 'Verify Subscribe Ack'
        utils.verify_subscribeAck(data_subscribe_ack, event_id, settings)
        payload = bytearray(payload_data)
        payload.append(settings.event1Counter)
        settings.event1Counter+=1
        if settings.event1Counter > 255:
            settings.event1Counter = 0
        test_step = 'Verify Notification message'
        utils.verify_message(data_receive, utils.someip_msg_info(m_id, c_id, settings.session_id, message_type, payload))
        test_step = 'Send Stop subscribe eventgroup 0x01'
        utils.send_subscribe(event_id, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)

@order(4)
def test_tcp_send_event_notification_immediately_after_subscribe(unicast_sd_sock, unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Repeat the following process while connected on TCP :
    Sends subscribe to event group, waits for subscribe ack
    Radar sends notification immediately after being subscribed
    Waits for event notification from radar
    Sends unsubscribe to event group
    '''
    m_id = event_id = 0x02
    c_id = 0x00
    message_type = 0x02
    payload_data = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01])

    for i in range(settings.loop_count):
        print('order(4) count : ', i)
        test_step = 'Send Subscribe eventgroup 0x02'
        utils.send_subscribe(event_id, 23, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)
        test_step = 'Receive Subscribe Ack eventgroup 0x02'
        data_subscribe_ack = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
        control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
        assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
        test_step = 'Receive Notification message'
        data_receive = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)

        test_step = 'Verify Subscribe Ack'
        utils.verify_subscribeAck(data_subscribe_ack, event_id, settings)
        payload = bytearray(payload_data)
        payload.append(settings.event2Counter)
        settings.event2Counter-=1
        if settings.event2Counter < 0:
            settings.event2Counter = 255
        test_step = 'Verify Notification message'
        utils.verify_message(data_receive, utils.someip_msg_info(m_id, c_id, settings.session_id, message_type, payload))
        test_step = 'Send Stop subscribe eventgroup 0x02'
        utils.send_subscribe(event_id, 0, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)

@order(5)
def test_tcp_field_send_notification_immediately_after_subscribe(unicast_sd_sock, unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Repeat the following process while connected on TCP :
    Sends subscribe to event group, waits for subscribe ack
    Radar sends notification immediately after being subscribed
    Waits for field notification from radar
    Sends unsubscribe to event group
    '''
    event_id = 0x03
    m_id = 0xbb8
    c_id = 0x00
    message_type = 0x02
    payload = bytearray([0x00, 0x00, 0x00, 0x00])

    for i in range(settings.loop_count):
        print('order(5) count : ', i)
        test_step = 'Send Subscribe eventgroup 0x03'
        utils.send_subscribe(event_id, 23, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)
        test_step = 'Receive Subscribe Ack eventgroup 0x03'
        data_subscribe_ack = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
        control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
        assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
        test_step = 'Receive Notification initial message'
        data_receive_init = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
        test_step = 'Receive Notification message'
        data_receive = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)

        test_step = 'Verify Subscribe Ack'
        utils.verify_subscribeAck(data_subscribe_ack, event_id, settings)
        if i != 0:
            payload = struct.pack('>I', (i - 1) * 1000)
        test_step = 'Verify Notification initial message'
        utils.verify_message(data_receive_init, utils.someip_msg_info(m_id, c_id, settings.session_id, message_type, payload))
        if i != 0:
            payload = struct.pack('>I', i * 1000)
        test_step = 'Verify Notification message'
        utils.verify_message(data_receive, utils.someip_msg_info(m_id, c_id, settings.session_id, message_type, payload))
        test_step = 'Send Stop subscribe eventgroup 0x03'
        utils.send_subscribe(event_id, 0, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)

@order(6)
def test_udp_send_field_notification_immediately_after_subscribe(unicast_sd_sock, unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Repeat the following process while connected on UDP :
    Sends subscribe to event group, waits for subscribe ack
    Radar sends notification immediately after being subscribed
    Waits for field notification from radar
    Sends unsubscribe to event group
    '''
    event_id = 0x04
    m_id = 0xbbc
    c_id = 0x00
    message_type = 0x02
    payload = bytearray([0x00, 0x00])

    for i in range(settings.loop_count):
        print('order(6) count : ', i)
        test_step = 'Send Subscribe eventgroup 0x04'
        utils.send_subscribe(event_id, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)
        test_step = 'Receive Subscribe Ack eventgroup 0x04'
        data_subscribe_ack = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
        control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
        assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
        if i == 0:
            test_step = 'Receive Notification message'
            data_receive_init = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
        test_step = 'Receive Notification message'
        data_receive = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)

        test_step = 'Verify Subscribe Ack'
        utils.verify_subscribeAck(data_subscribe_ack, event_id, settings)
        if i == 0:
            test_step = 'Verify Notification message'
            utils.verify_message(data_receive_init, utils.someip_msg_info(m_id, c_id, settings.session_id, message_type, payload))
        payload = bytearray([0xff, 0xff])
        test_step = 'Verify Notification message'
        utils.verify_message(data_receive, utils.someip_msg_info(m_id, c_id, settings.session_id, message_type, payload))
        test_step = 'Send Stop subscribe eventgroup 0x04'
        utils.send_subscribe(event_id, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)

@order(7)
def test_tcp_send_request_immediately_after_subscribe(unicast_sd_sock, unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Repeat the following process while connected on UDP :
    Sends subscribe to event group, waits for subscribe ack
    Sends request immediately after being subscribed
    Waits for response from radar
    Sends unsubscribe to event group
    '''
    event_id = 0x03
    m_id = 0xbb8
    c_id = 0x00
    message_type = 0x02
    m_id_2 = 0x0fa0
    c_id_2 = 0xb00
    message_type_2 = 0x80
    payload_data_x = bytearray([0x10, 0x20, 0x30, 0x40])
    payload_data_y = bytearray([0x11, 0x21, 0x31, 0x41])
    payload_data_z = bytearray([0x12, 0x22, 0x32, 0x43])
    payload_data = bytearray([0x00, 0x00, 0x00, 0x10]) + bytearray(payload_data_x) + bytearray(payload_data_y) + bytearray(payload_data_z) +bytearray([0x00, 0x00, 0x00, 0x00])
    data_request = utils.create_message(utils.someip_msg_info(m_id_2, c_id_2, settings.session_id, "REQUEST", payload_data))

    for i in range(settings.loop_count):
        print('order(7) count : ', i)
        test_step = 'Send Subscribe eventgroup 0x03'
        utils.send_subscribe(event_id, 23, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)
        test_step = 'Receive Subscribe Ack eventgroup 0x03'
        data_subscribe_ack = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
        test_step = 'Send Request for Adjust Method Call'
        utils.send_message(data_request, utils.protocol_type.TCP, settings, unicast_tcp_fusion_sock)
        assert control_channel.get_message() == TestCommand.PROCESS_METHOD_ADJUST
        test_step = 'Receive Notification message'
        data_receive_1 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
        test_step = 'Receive Notification message'
        data_receive_2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)

        test_step = 'Verify Subscribe Ack'
        utils.verify_subscribeAck(data_subscribe_ack, event_id, settings)
        payload = struct.pack('>I',  (settings.loop_count - 1) * 1000)
        test_step = 'Verify Notification message'
        utils.verify_message(data_receive_1, utils.someip_msg_info(m_id, c_id, settings.session_id, message_type, payload))
        if (i + 1) % 7 == 0 and i != 0:
            int_val = struct.unpack('>I', payload_data_x)[0] + i + 1
            payload = bytearray([0x00, 0x00, 0x00, 0x00, 0x10]) + bytearray(struct.pack('>I', int_val))
            int_val = struct.unpack('>I', payload_data_y)[0] + i + 1
            payload+=bytearray(struct.pack('>I', int_val))
            int_val = struct.unpack('>I', payload_data_z)[0] + i + 1
            payload+=bytearray(struct.pack('>I', int_val)) + bytearray([0x00, 0x00, 0x00, 0x00])
        else:
            payload = bytearray([0x01]) + bytearray(payload_data)
        test_step = 'Verify Notification message'
        utils.verify_message(data_receive_2, utils.someip_msg_info(m_id_2, c_id_2, settings.session_id, message_type_2, payload))
        test_step = 'Send Stop subscribe eventgroup 0x03'
        utils.send_subscribe(event_id, 0, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)