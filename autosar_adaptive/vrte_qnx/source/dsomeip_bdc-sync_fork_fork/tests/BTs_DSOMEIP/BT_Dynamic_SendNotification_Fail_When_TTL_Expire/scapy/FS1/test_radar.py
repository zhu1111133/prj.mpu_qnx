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
import time
from enum import Enum
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import serv_sock_utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_TTL_expire_send_notification():
    pass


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

class TestState(str, Enum):
    CALL_OFFER_SERVICE             = '0'
    SEND_EVENT                     = '1'
    SEND_NOTIFICATION              = '2'
    CALL_STOP_OFFER_SERVICE        = '3'
    SEND_NOTIFICATION_IS_FAIL      = '4'
    WAIT_SUBSCRIBE_TTL_EXPIRE      = '5'
    WAIT_OFFER_SERVICE_TTL_EXPIRE  = '6'
    END                            = '7'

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

@pytest.fixture(name="unicast_tcp_fusion_sock_new", scope="module")
def fixture_unicast_tcp_fusion_sock_new():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    yield s
    s.send_message(TestState.END)
    del s

def not_receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel):
    control_channel.send_message(TestState.SEND_NOTIFICATION_IS_FAIL)
    message = control_channel.get_message(timeout=20)
    assert message == TestState.SEND_NOTIFICATION_IS_FAIL
    
    #try to flush initial events that might arrive on socket
    try:
        data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 5)
        print('Flushed! UDP socket')
    except:
        print('Attempt to flush UDP failed!')

    test_step = 'Not receive event notifications from eventgroup:0x1'
    result = False
    try:
        data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 5)
        print("\nReceive event message")
    except socket.timeout:
        print("\nNot receive event message")
        result = True
    assert result

    test_step = 'Not receive Field notifications from eventgroup:0x3'
    try:
        data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 5)
        print('Flushed! TCP socket')
    except:
        print('Attempt to flush TCP failed!')
    
    result = False
    try:
        data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 5)
        print("\nReceive notification message")
    except socket.timeout:
        print("\nNot receive notification message")
        result = True
    assert result

def receive_offerservice_and_reconnect(multicast_sd_sock, unicast_tcp_fusion_sock_new):
    test_step = 'Receive Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)

    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP, 60)

    test_step = 'Reconnection unicast_tcp_fusion_sock_new'
    unicast_tcp_fusion_sock_new.connect(network_settings.tcp_radar_address)

def send_subscribe_and_verify_subscribe_ack(unicast_sd_sock, ttl):
    event_groups = [ [0x01, utils.protocol_type.UDP], \
                     [0x03, utils.protocol_type.TCP] ]

    test_step = 'Send Subscribe eventgroup 0x01, 0x03'
    for event_group in event_groups:
        utils.send_subscribe(event_group[0], ttl, event_group[1], settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x03'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])

    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id]
    data = [data1, data2]
    index = 0
    for event_group in event_groups:
        assert (event_group[0] in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group[0])
        print(test_step + ' at index '+str(data_events.index(event_group[0])))
        utils.verify_subscribeAck(data[data_events.index(event_group[0])], event_group[0], settings, ttl)
        index +=1

def receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel):
    control_channel.send_message(TestState.SEND_EVENT)
    assert control_channel.get_message(1, 5) == TestState.SEND_EVENT
    
    test_step = 'Receive event notifications from eventgroup:0x1'
    print(test_step)
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data1))
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x01])
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1))

    
    
    control_channel.send_message(TestState.SEND_NOTIFICATION)
    assert control_channel.get_message(1, 5) == TestState.SEND_NOTIFICATION
    
    test_step = 'Receive Field notifications from eventgroup:0x3'
    print(test_step)
    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data2))
    payload2 = bytearray([0x00, 0x00, 0x03, 0xe8])
    utils.verify_message(data2, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload2))

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from server.
    '''
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    control_channel.send_message(TestState.CALL_OFFER_SERVICE)
    assert control_channel.get_message(1, 10) == TestState.CALL_OFFER_SERVICE
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP, 60)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)
	
	
@order(3)
@tests("SC_DSOMEIP_SD_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_send_subscribe_and_verify_subscribe_ack(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    send_subscribe_and_verify_subscribe_ack(unicast_sd_sock, 23)

@order(4)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from server.
    '''
    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP) #flush the socket for initial event
    receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel)

@order(5)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_EXT_0000308,SWS_CM_EXT_00104__SOMEIP")
def test_wait_stop_offer_service(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for Stop Offer Service from server.
    '''
    control_channel.send_message(TestState.CALL_STOP_OFFER_SERVICE)
    
    assert control_channel.get_message(1, 5) == TestState.CALL_STOP_OFFER_SERVICE

    test_step = 'Receive Stop Offer Service'
    data = utils.get_sd(multicast_sd_sock)

    test_step = 'Verify Stop Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP, ttl=0)


@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIPSD_EXT_0000308,SWS_CM_EXT_00104__SOMEIP")
def test_not_receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Since Notification is not sent after StopOffer, Client cannot receive and timeouts.
    '''
    not_receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel) # Test PRS_SOMEIPSD_EXT_0000308


@order(7)
@tests("SC_DSOMEIP_LIB")
def test_close_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.close()
    del unicast_tcp_fusion_sock


@order(8)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_EXT_0000309")
def test_receive_offerservice_and_reconnect(multicast_sd_sock, unicast_tcp_fusion_sock_new, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from server and reconnection.
    '''
    control_channel.send_message(TestState.CALL_OFFER_SERVICE)
    assert control_channel.get_message(1, 1) == TestState.CALL_OFFER_SERVICE
    receive_offerservice_and_reconnect(multicast_sd_sock, unicast_tcp_fusion_sock_new) # Test PRS_SOMEIPSD_EXT_0000309


@order(9)
@tests("SC_DSOMEIP_SD_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_resend_subscribe_and_verify_subscribe_ack(unicast_sd_sock):
    '''
    Test Design
    -----------

    Resends Subscribe to Event Groups, waits for Subscribe ACK.
    '''
    send_subscribe_and_verify_subscribe_ack(unicast_sd_sock, 10)


@order(10)
@tests("SC_DSOMEIP_LIB")
def test_receive_initial_event(unicast_tcp_fusion_sock_new):
    '''
    Test Design
    -----------

    The initial event arrives after StopOfferService and Subscribe again.
    '''
    test_step = 'Receive Field notifications from eventgroup:0x3'
    print(test_step)
    data = utils.get_message(unicast_tcp_fusion_sock_new, utils.protocol_type.TCP)
    print(repr(data))
    payload = bytearray([0x00, 0x00, 0x03, 0xe8])
    utils.verify_message(data, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload))

@order(11)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_rereceive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from server.
    '''
    receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel)


@order(12)
@tests("SC_DSOMEIP_SD_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_wait_subscribe_ttl_expire(control_channel):
    '''
    Test Design
    -----------

    Waits for subscribe ttl expire.
    '''
    control_channel.send_message(TestState.WAIT_SUBSCRIBE_TTL_EXPIRE)
    assert control_channel.get_message(1, 15) == TestState.WAIT_SUBSCRIBE_TTL_EXPIRE
    # The subscribe ttl is set to 10s. So wait 15s (operation time and confirmation time)


@order(13)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIPSD_EXT_0000307,SWS_CM_EXT_00104__SOMEIP")
def test_not_receive_notify2(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel):
    '''
    Test Design
    -----------

    Since Notification is not sent after Subscribe ttl expire, Client cannot receive and timeouts.
    '''
    not_receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel) # Test PRS_SOMEIPSD_EXT_0000307


@order(14)
@tests("SC_DSOMEIP_SD_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_resend_subscribe_and_verify_subscribe_ack2(unicast_sd_sock):
    '''
    Test Design
    -----------

    Resends Subscribe to Event Groups, waits for Subscribe ACK.
    '''
    send_subscribe_and_verify_subscribe_ack(unicast_sd_sock, 23)


@order(15)
@tests("SC_DSOMEIP_LIB")
def test_receive_initial_event2(unicast_tcp_fusion_sock_new):
    '''
    Test Design
    -----------

    The initial event arrives after Subscribe ttl expire and Subscribe again.
    '''
    test_step = 'Receive Field notifications from eventgroup:0x3'
    print(test_step)
    data = utils.get_message(unicast_tcp_fusion_sock_new, utils.protocol_type.TCP)
    print(repr(data))
    payload = bytearray([0x00, 0x00, 0x03, 0xe8])
    utils.verify_message(data, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload))


@order(16)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_rereceive_notify2(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from server.
    '''
    receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel)


@order(17)
@tests("SC_DSOMEIP_SD_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_send_unsubscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe to Event Groups.
    '''
    event_groups = [ [0x01, utils.protocol_type.UDP], \
                     [0x03, utils.protocol_type.TCP] ]

    test_step = 'Send Unsubscribe eventgroup 0x01, 0x03'
    for event_group in event_groups:
        utils.send_subscribe(event_group[0], 0, event_group[1], settings, sock=unicast_sd_sock)


@order(18)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_not_receive_notify3(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel):
    '''
    Test Design
    -----------

    Since Notification is not sent after Unsubscribe, Client cannot receive and timeouts.
    '''
    not_receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel)


# Server sends notifications even after Offer Service ttl expires, so comment out the tests that follow.
@order(19)
@tests("SC_DSOMEIP_SD_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_resend_subscribe_and_verify_subscribe_ack3(unicast_sd_sock):
    '''
    Test Design
    -----------

    Resends Subscribe to Event Groups, waits for Subscribe ACK.

    # skip
    '''
    send_subscribe_and_verify_subscribe_ack(unicast_sd_sock, 60)
    

@order(20)
@tests("SC_DSOMEIP_LIB")
def test_receive_initial_event3(unicast_tcp_fusion_sock_new):
    '''
    Test Design
    -----------

    The initial event arrives after Unsubscribe and Subscribe again.

    # skip
    '''
    test_step = 'Receive Field notifications from eventgroup:0x3'
    print(test_step)
    data = utils.get_message(unicast_tcp_fusion_sock_new, utils.protocol_type.TCP)
    print(repr(data))
    payload = bytearray([0x00, 0x00, 0x03, 0xe8])
    utils.verify_message(data, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload))
    

@order(21)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_rereceive_notify3(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from server.

    # skip
    '''
    receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel)
    

@order(22)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_wait_offerservice_ttl_expire(control_channel):
    '''
    Test Design
    -----------

    Waits for OfferService ttl expire.

    # skip
    # The OfferService ttl is set to 60s and it about 30s have already passed. So wait 30s.
    '''
    control_channel.send_message(TestState.WAIT_OFFER_SERVICE_TTL_EXPIRE)
    assert control_channel.get_message(1, 40) == TestState.WAIT_OFFER_SERVICE_TTL_EXPIRE    

@order(23)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00104__SOMEIP")
def test_not_receive_notify4(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel):
    '''
    Test Design
    -----------

    Since Notification is not sent after OfferService ttl expire, Client cannot receive and timeouts.

    # skip
    '''
    not_receive_notify(unicast_udp_fusion_sock, unicast_tcp_fusion_sock_new, control_channel)