########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
TestServer
"""
import time
# This acts in a similar way to radar, interacting with the fusion C++ application.

import os
import sys
import pytest
from enum import Enum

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
class someip_dynamic_Notification_UDP_TCP_server():
    pass

class TestCommand(str, Enum):
    START_TEST = 'S'
    SEND_SUBSCRIBE = '1'
    SEND_UNSUBSCRIBE = '2'
    RECEIVED_OFFER = '3'
    SEND_FIND     = '4'
    EXIT = 'E'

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

@pytest.fixture(name="unicast_invalid_udp_radar_sock", scope="module")
def fixture_unicast_invalid_udp_radar_sock():
    invalid_udp_radar_address = (network_settings.RADAR_IP, 33666)
    sock = sockets.udp_socket_class(invalid_udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    msg = control_channel.get_message(1)
    assert msg == TestCommand.START_TEST
    control_channel.send_message(TestCommand.SEND_FIND)
    msg = control_channel.get_message(1)
    assert msg == TestCommand.SEND_FIND
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock, ttl = 35)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 2) == TestCommand.RECEIVED_OFFER



@order(2)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00102__SOMEIP")
def test_send_notification_before_subscribe(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends notification on UDP for the events and fields before they are subscribed.
    Subscribe is sent when TCP connection is accepted, so send only notification on UDP.
    '''
    
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    # check if client does not receive the event
    result = False
    try:
        control_channel.get_byte_array(5,1)
    except socket.timeout:
        result = True
        print("Event 0x01 notification is silently discarded")
    assert result == True

    test_step = 'Send event 0xbbc notification'
    payload_value = 65535
    payload = payload_value.to_bytes(2, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    # check if client does not receive the fields
    result = False
    try:
        control_channel.get_byte_array(2,1)
    except socket.timeout:
        result = True
        print("Event 0xbbc notification is silently discarded")
    assert result == True
    
 
@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00362")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------
    The fixture waits for a subscribe to a tcp eventgroup to connect, it won't work otherwise
    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'
 

@order(4)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,SWS_CM_80027__SOMEIP,PRS_SOMEIPSD_00273,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = {
        0x01: utils.protocol_type.UDP,
        0x02: utils.protocol_type.TCP,
        0x03: utils.protocol_type.TCP,
        0x04: utils.protocol_type.UDP
    }
    # subscribe command has been sent in order(3) when the fixture was made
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
        utils.verify_subscribe(data, event_group, event_group_protocol, settings, ttl = 1)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert received_events == expected_events


@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,PRS_SOMEIP_00183,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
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

    test_step = 'Send event 0xbbc notification'
    payload_value = 65535
    payload = payload_value.to_bytes(2, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(2,1)
    assert int.from_bytes(msg, "little", signed=False) == payload_value

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

    test_step = 'Send event 0xbb8 notification'
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value

@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIPSD_00380")
def test_send_invalid_notification(unicast_invalid_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send a notification for breakeEvent from different port and expect not to process it
    '''
    
    test_step = 'Send event 0x01 notification on invalid port'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload), iface_ver=0x01)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_invalid_udp_radar_sock)
    with pytest.raises(socket.timeout):
        control_channel.get_byte_array(5, 0.5)

@order(7)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,TPS_MANI_03041__SOMEIP_00001")
def test_unsubscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for unsubscribe message
    '''
    test_step = 'Receive UnSubscribe'
    print(test_step)

    expected_event_groups = {
        0x01: utils.protocol_type.UDP,
        0x02: utils.protocol_type.TCP,
        0x03: utils.protocol_type.TCP,
        0x04: utils.protocol_type.UDP
    }
    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    msg = control_channel.get_message(1, 3)
    assert msg == TestCommand.SEND_UNSUBSCRIBE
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


@order(8)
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
        0x03: utils.protocol_type.TCP,
        0x04: utils.protocol_type.UDP
    }
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    msg = control_channel.get_message(1, 3)
    assert msg == TestCommand.SEND_SUBSCRIBE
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
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        # check other fields:
        utils.verify_subscribe(data, event_group, event_group_protocol, settings, ttl = 1)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert received_events == expected_events

@order(9)
@tests("SC_DSOMEIP_LIB")
def test_send_notification_again(radar_connection, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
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

    test_step = 'Send event 0xbbc notification'
    payload_value = 65535
    payload = payload_value.to_bytes(2, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(2,1)
    assert int.from_bytes(msg, "little", signed=False) == payload_value

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

    test_step = 'Send event 0xbb8 notification'
    payload_value = 3000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value

@order(10)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00102__SOMEIP")
def test_send_notification_after_subscribe_ttl_expire(radar_connection, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends notification on TCP and UDP for the subscribed events and fields after subscribe ttl expired
    '''
    test_step = 'Waits for Subscribe ttl expired'
    time.sleep(1)

    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    # check if client does not receive the event
    result = False
    try:
        control_channel.get_byte_array(5,1)
    except socket.timeout:
        result = True
    assert result == True

    test_step = 'Send event 0xbbc notification'
    payload_value = 65535
    payload = payload_value.to_bytes(2, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    # check if client does not receive the field
    result = False
    try:
        control_channel.get_byte_array(2,1)
    except socket.timeout:
        result = True
        print("Event 0xbbc notification is silently discarded")
    assert result == True

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    # check if client does not receive the event
    result = False
    try:
        control_channel.get_byte_array(5,1)
    except socket.timeout:
        result = True
        print("Event 0x02 notification is silently discarded")
    assert result == True

    test_step = 'Send event 0xbb8 notification'
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    # check if client does not receive the field
    result = False
    try:
        control_channel.get_byte_array(4,1)
    except socket.timeout:
        result = True
        print("Event 0xbb8 notification is silently discarded")
    assert result == True
