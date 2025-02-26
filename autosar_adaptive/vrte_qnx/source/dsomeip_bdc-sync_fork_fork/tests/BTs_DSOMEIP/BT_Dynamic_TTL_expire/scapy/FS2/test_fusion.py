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
import time

# Common network settings for radar/fusion
sys.path.append(os.path.dirname(os.path.dirname(__file__)))
import network_settings

sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__)))))
from lib.marks import rqm_id, tests
from utils import utils, serv_sock_utils, sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_TTL_expire_server():
    pass

class TestCommand(str, Enum):
    START_TEST = 'S'
    SEND_SUBSCRIBE = '1'
    SEND_UNSUBSCRIBE = '2'
    RECEIVED_OFFER = '3'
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

    protocol_type = utils.protocol_type.UDP

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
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


@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_and_send_offer(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''

    test_step = 'Wait for fusion app to start'
    msg = control_channel.get_message(1)
    assert msg == TestCommand.START_TEST
    for i in range(4):
        test_step = 'Receive multicast message (Find Service)'
        data = utils.get_sd_ignore_type(multicast_sd_sock, [0x01])
        test_step = 'Verify Find Service message'
        utils.verify_find(data, False, 0x13, 0x63, 0x4)
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock, 6)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 2) == TestCommand.RECEIVED_OFFER

@order(2)
@tests("SC_DSOMEIP_SD_LIB")
def test_reset_ttl_timer(multicast_sd_sock):
    '''
    Test Design
    -----------

    Test that the new OfferService received by gateway reset the OfferService TTL
    '''
    test_step = 'Wait to expire TTL/2 of OfferService'
    time.sleep(3)
    test_step = 'Send another OfferService to reset timer of TTL'
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock, 6)
    test_step = 'Wait again TTL/2 to expire ttl of the first OfferService'
    time.sleep(3)
    with pytest.raises(socket.timeout):
        utils.get_sd_ignore_type(multicast_sd_sock, [0x01], timeout = 1)

@order(3)
@tests("SC_DSOMEIP_SD_LIB")
def test_setup_connection_and_ttl_expire(radar_connection, unicast_sd_sock):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    Waits for TTL to expire
    '''
    test_step = 'Verify that TCP connection can be accepted before receiving subscribe request'
    print(test_step)
    test_step = "wait for Find Service TTL expire"
    test_step = "wait for Offer Service TTL expire"
    time.sleep(8)


@order(4)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_wait_subscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for subscribe messages 
    '''
    expected_event_groups = {
        0x01: utils.protocol_type.UDP,
        0x02: utils.protocol_type.TCP,
        0x03: utils.protocol_type.TCP,
        0x04: utils.protocol_type.UDP       
    }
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
        utils.verify_subscribe(data, event_group, event_group_protocol, settings)
   

@order(5)
@tests("SC_DSOMEIP_LIB")
def test_close_connection(multicast_sd_sock, unicast_tcp_radar_sock, radar_connection):
    radar_connection.shutdown(socket.SHUT_RDWR)
    radar_connection.close()
    
   
@order(6)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_and_send_offer_again(multicast_sd_sock, unicast_sd_sock, unicast_tcp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    for i in range(4):
        test_step = 'Receive multicast message (Find Service)'
        data = utils.get_sd_ignore_type(multicast_sd_sock, [0x01])
        test_step = 'Verify Find Service message'
        utils.verify_find(data,False,0x13,0x63,0x4)
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 2) == TestCommand.RECEIVED_OFFER


@order(7)
@tests("SC_DSOMEIP_LIB")
def test_setup_reconnect(radar_reconnect, unicast_sd_sock):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted before receiving subscribe request'
    print(test_step)
    

@order(8)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe(unicast_sd_sock):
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
        utils.verify_subscribe(data, event_group, event_group_protocol, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert received_events == expected_events


@order(9)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_send_notification(unicast_udp_radar_sock, radar_reconnect, control_channel: serv_sock_utils.ServSock):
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
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_reconnect)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]
    
    test_step = 'Send event 0xbb8 notification'
    payload_value = 3000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_reconnect)
    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value
    


@order(10)
@tests("SC_DSOMEIP_SD_LIB")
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
        0x04: utils.protocol_type.UDP,       
        0x03: utils.protocol_type.TCP
    }
    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    msg = control_channel.get_message(1, 3)
    assert msg == TestCommand.SEND_UNSUBSCRIBE
    expected_events = set(expected_event_groups.keys())
    received_events = set()
    while received_events < expected_events:
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        test_step = 'Verify UnSubscribe message'
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_events.add(event_group)
        event_group_protocol = expected_event_groups[event_group]
        # check other fields:
        utils.verify_unsubscribe(data, event_group, event_group_protocol, settings)
    assert received_events == expected_events


@order(11)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_EXT_0000207,PRS_SOMEIPSD_EXT_0000217,PRS_SOMEIPSD_EXT_0000218,PRS_SOMEIPSD_EXT_0000219,PRS_SOMEIPSD_EXT_0000228,PRS_SOMEIPSD_EXT_0000220")
def test_stop_offer(unicast_sd_sock, control_channel: serv_sock_utils.ServSock, multicast_sd_sock):
    '''
    Test Design
    -----------
    Send a Stop Offer Service, send an OfferService again and wait for the ttl in the offer to 
    expire and verify if the application enters in Service Search state
    '''
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock, 0) # Test PRS_SOMEIPSD_EXT_0000218

    try:
       control_channel.get_message(1, 1)
       pytest.fail('Error! Received confirmation when sending stop offer service!')
    except socket.timeout:
       print('As expected, no confirmation received when sent stop offer service')
    
    for i in range(2):
        utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock, 1) # Test PRS_SOMEIPSD_EXT_0000217/0219
    assert control_channel.get_message(1, 2) == TestCommand.RECEIVED_OFFER

    time.sleep(2) # Test PRS_SOMEIPSD_EXT_0000220
    for i in range(4):
        test_step = 'Receive multicast message (Find Service)'
        data = utils.get_sd_ignore_type(multicast_sd_sock, [0x01]) 
        test_step = 'Verify Find Service message'
        utils.verify_find(data,False,0x13,0x63,0x4) # Test PRS_SOMEIPSD_EXT_0000207/0228

    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock) 
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 2) == TestCommand.RECEIVED_OFFER
