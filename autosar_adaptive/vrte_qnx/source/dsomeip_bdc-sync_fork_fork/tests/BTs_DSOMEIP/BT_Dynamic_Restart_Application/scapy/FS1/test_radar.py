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
import pytest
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
class someip_dynamic_Restart_Application_client():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
    SEND_BRAKE_EVENT = '2'
    SEND_PARKING_BRAKE_EVENT = '3'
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
    sd_session_id = 0
    event2Counter = 0xFF
    event1Counter = 1
    event3000Counter = 1000

    """
    Sleeps in the code
    """
    sleep_connection_tcp = 0.1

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

@pytest.fixture(name="unicast_tcp_fusion_sock_new", scope="module")
def fixture_unicast_tcp_fusion_sock_new():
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
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    del s

@pytest.fixture(name="control_channel_launcher", scope="module")
def fixture_control_channel_launcher():
    s = serv_sock_utils.ServSock('', 31340)
    yield s
    del s

def verify_close_connection_tcp(settings):
    t=scapy.all.AsyncSniffer(iface='eth1', lfilter = lambda x: x.haslayer('TCP') and x['TCP'].flags & 'F', prn=lambda x:x.summary(), count=1, timeout=5)
    t.start()
    time.sleep(utils.ASYNC_SNIFFER_SLEEP)
    t.join() 
    assert any(['F' in str(p['TCP'].flags) for p in t.results]) 
    del t
    time.sleep(utils.AFTER_ASYNC_SNIFFER_SLEEP)

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_offerservice(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)

@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Set up connection with tcp socket.
    '''
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)

@order(3)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    
    event_groups = [ [0x01, utils.protocol_type.UDP], \
                     [0x02, utils.protocol_type.TCP], ]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02'
    for event_group in event_groups:
        utils.send_subscribe(event_group[0], 23, event_group[1], settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id , sd2.entry_array[0].eventgroup_id]
    data = [data1, data2]

    index = 0
    for event_group in event_groups:
        assert (event_group[0] in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group[0])
        print(test_step + ' at index '+str(data_events.index(event_group[0])))
        utils.verify_subscribeAck(data[data_events.index(event_group[0])], event_group[0], settings)
        index +=1

@order(4)
@tests("SC_DSOMEIP_LIB")
def test_notify(multicast_sd_sock, unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive Offer Service before Notification'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)
    test_step = 'Receive event notifications from eventgroup:0x1,0x2'
    print(test_step)
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfe])

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data1))
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1))

    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
    print(repr(data2))
    test_step = 'Verify Notification message 0x02'
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload2))

@order(5)
@tests("SC_DSOMEIP_SD_LIB, SC_DSOMEIP_LIB")
def test_stop_application_and_receive_StopOfferService(multicast_sd_sock, unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Stop the application using EXIT command and test if radar send StopOfferService
    '''
    control_channel.send_message(TestCommand.EXIT)
    assert control_channel.get_message(1, 1) == TestCommand.EXIT
    test_step = 'Receive Stop Offer Service from application from the shut down'
    data = utils.get_sd(multicast_sd_sock)
    sd = SD(data[len(SOMEIP()):len(data)])
    while(sd.entry_array[0].ttl != 0) :
        data = utils.get_sd(multicast_sd_sock)
        sd = SD(data[len(SOMEIP()):len(data)])      
    test_step = 'Verify Stop Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP, ttl = 0)
    test_step = 'The tcp connection shall be closed by the client'
    unicast_tcp_fusion_sock.close()
    del unicast_tcp_fusion_sock

@order(6)
@tests("SC_DSOMEIP_SD_LIB")
def test_restart_application(multicast_sd_sock ,unicast_tcp_fusion_sock , control_channel: serv_sock_utils.ServSock, control_channel_launcher):
    '''
    Test Design
    -----------

    Relaunch the application again and test if it is started
    '''
    test_step = 'Send message to launcher to trigger starting the application'
    control_channel_launcher.send_message('Start the application')
    test_step = 'Create the socket for control_channel again'
    control_channel.accept()
    test_step = 'Receive the start signal that confirm that application started'
    assert control_channel.get_message(1, 3) == TestCommand.START
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)

@order(7)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection_again(unicast_tcp_fusion_sock_new):
    '''
    Test Design
    -----------

    Set up connection with tcp socket.
    '''
    unicast_tcp_fusion_sock_new.connect(network_settings.tcp_radar_address)

@order(8)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe_again(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe again to Event Groups, waits for Subscribe ACK
    '''
    event_groups = [ [0x01, utils.protocol_type.UDP], \
                     [0x02, utils.protocol_type.TCP], ]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02'
    for event_group in event_groups:
        utils.send_subscribe(event_group[0], 23, event_group[1], settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id]
    data = [data1, data2]

    index = 0
    for event_group in event_groups:
        assert (event_group[0] in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group[0])
        print(test_step + ' at index '+str(data_events.index(event_group[0])))
        utils.verify_subscribeAck(data[data_events.index(event_group[0])], event_group[0], settings)
        index +=1


@order(9)
@tests("SC_DSOMEIP_LIB")
def test_notify_again(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1,0x2'
    print(test_step)
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfe])

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data1))
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1))
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data2 = utils.get_message(unicast_tcp_fusion_sock_new, utils.protocol_type.TCP, 2)
    print(repr(data2))
    test_step = 'Verify Notification message 0x02'
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload2))


@order(10)
@tests("SC_DSOMEIP_LIB")
def test_closing_tcp_socket_after_killing_gateway(control_channel_launcher):
    '''
    Test Design
    -----------

    Send message to the launcher to trigger killing of the gateway and test tcp socket closing timing
    '''
    test_step = "Send the message to launcher to trigger killing the application"
    control_channel_launcher.send_message('Kill the gateway')
    test_step = 'Test if tcp socket is closed in less than 1s after killing the gateway'
    verify_close_connection_tcp(settings)