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
import time
from utils import serv_sock_utils
from enum import Enum


# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils, sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_Dynamic_1_to_2_radar():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
    SEND_STOP_OFFER = '2'
    SEND_BRAKE_EVENT = '3'
    SEND_PARKING_BRAKE_EVENT = '4'
    SEND_UPDATE_RATE = '5'
    SEND_FRONT_OBJECT_DISTANCE = '6'
    EXIT = 'E'

# This variable is meant to choose which client is used based on last byte from IP address
# Set it with ".5" for client with IP address : "10.2.0.5"
# Set it with ".10" for client with IP address : "192.168.111.10"
# For every other value the test will be fully skipped
client_id_used = ".5"

# That class is used for the client_id = 0xb00
class settings:
    """
    Settings class.
    """

    # Set direction of messages send
    msg_source = utils.source.FUSION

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
    session_id = 1
    sd_session_id_mutlicast_receive = 1
    sd_session_id_receive = 1
    sd_session_id_send = 1

# That class is used for the client_id = 0x0600
class settings2:
    """
    Settings class.
    """

    # Set direction of messages send
    msg_source = utils.source.FUSION

    """
    IP Identification field for SD messages
    """
    next_sd_id_2 = 1
    """
    IP Identification field for request/response messages
    """
    next_someip_id_2 = 0xa000

    """
    SOMEIP session id
    """
    session_id_2 = 1
    sd_session_id_mutlicast_receive_2 = 1
    sd_session_id_receive_2 = 1
    sd_session_id_send_2 = 1

def send_subscribe_2nd_client_udp_endpoint(eventGroup, ttl, sock, srv_id=0x0063, major_ver=0x01, reqInit = True):
    """
    Send Subscribe/ Unsubscribe (ttl = 0).
    """

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = settings2.sd_session_id_send_2
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    # Subscribe
    ea = SDEntry_EventGroup()
    ea.type = 0x06 #Subscribe
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = srv_id
    ea.inst_id = 0x0013
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 0
    ea.cnt = 1
    ea.eventgroup_id = eventGroup

    oa = SDOption_IP4_EndPoint()
    oa.type = 4 #IP4 Endpoint
    oa.addr = network_settings.FUSION_IP2
    sd = SD()
    oa.l4_proto = 17    #UDP
    oa.port = network_settings.UDP_FUSION_PORT
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)

    # stop Subscribe
    ea2 = SDEntry_EventGroup()
    ea2 = copy.copy(ea)
    ea2.ttl = 0

    if (reqInit and (ttl > 0)):
        sd.set_entryArray([ea2,ea])
    else:
        sd.set_entryArray(ea)

    subscribe = sip/sd
    settings2.sd_session_id_send_2 += 1

    print('\nSending subscribe service...')
    message = bytes(subscribe)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.SD_PORT))

def send_message_message_on_2nd_vlan(data, sock, settings = settings2):
    message = bytes(data)
    sock.sendto(message,(network_settings.RADAR_IP2,network_settings.UDP_RADAR_PORT))   
    settings.session_id_2 += 1

@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address, None)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock2", scope="module")
def fixture_unicast_sd_sock2():
    sock = sockets.sd_socket_class(network_settings.sd_fusion_address2, None)
    yield sock.socket
    del sock

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="multicast_sd_sock2", scope="module")
def fixture_multicast_sd_sock2():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address2, network_settings.MULTICAST_GROUP2)
    yield sock.socket
    del sock

@pytest.fixture(name="udp_fusion_sock", scope="module")
def fixture_unicast_udp_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="udp_fusion_sock2", scope="module")
def fixture_unicast_udp_sock2():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address2)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@pytest.mark.skipif(client_id_used != ".10", reason = "1:n feature is not fully implemented")
@order(1)
def test_receive_offerservice_for_0xb00_client(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar for the first client.
    '''

    assert control_channel.get_message(1, 5) == TestCommand.START
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')
    data1 = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify offer for each service and instance '
    utils.verify_offer(data1, utils.protocol_type.UDP, 0x0a)

@pytest.mark.skipif(client_id_used != ".5", reason = "1:n feature is not fully implemented")
@order(2)
def test_receive_offerservice_for_0x0600_client(multicast_sd_sock2, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar for the second client.
    '''

    assert control_channel.get_message(1, 5) == TestCommand.START   # When the 1:n will be fully implemented, please delete that line
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')
    data2 = utils.get_sd(multicast_sd_sock2)
    test_step = 'Verify offer for each service and instance '
    utils.verify_offer(data2, utils.protocol_type.UDP, 0x0a, radar_ip = network_settings.RADAR_IP2)

@pytest.mark.skipif(client_id_used != ".10", reason = "1:n feature is not fully implemented")
@order(3)
def test_requestresponse_update_rate_for_0xb00_client(udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses for the first client.
    '''
    test_step = 'Send Request for UpdateRate Get'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    test_step = 'Create the method request for the first client'
    data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data1, utils.protocol_type.UDP, settings, udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@pytest.mark.skipif(client_id_used != ".5", reason = "1:n feature is not fully implemented")
@order(4)
def test_requestresponse_update_rate_for_0x0600_client(udp_fusion_sock2):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses from service_id = 0x0063.
    '''
    test_step = 'Send Request for UpdateRate Get for the second client'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (10.2.0.[6], client 0 = 0x06 0x00)
    # See: WI #9896
    c_id = 0x0600
    test_step = 'Create the method request for the second client'
    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings2.session_id_2, "REQUEST", None))
    settings2.session_id_2 +=1
    send_message_message_on_2nd_vlan(data2, udp_fusion_sock2)
    test_step = 'Receive Response back'
    r = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings2.session_id_2 - 1, 0x80, payload))

@pytest.mark.skipif(client_id_used != ".10", reason = "1:n feature is not fully implemented")
@order(5)
def test_receive_stop_offerservice_for_0xb00_client(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arrival of the stop offer service from radar for the first client.
    '''
    print('\nwaiting to receive stop offer service message')
    control_channel.send_message(TestCommand.SEND_STOP_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_STOP_OFFER
    test_step = 'Receive Stop Offer Service'
    data1 = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Stop Offer Service message'
    utils.verify_offer(data1, utils.protocol_type.UDP, ttl=0)

@pytest.mark.skipif(client_id_used != ".5", reason = "1:n feature is not fully implemented")
@order(6)
def test_receive_stop_offerservice_for_0x0600_client(multicast_sd_sock2, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arrival of the stop offer service from radar for the second client.
    '''
    print('\nwaiting to receive stop offer service message')
    control_channel.send_message(TestCommand.SEND_STOP_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_STOP_OFFER
    test_step = 'Receive Stop Offer Service'
    data2 = utils.get_sd(multicast_sd_sock2)
    test_step = 'Verify Stop Offer Service message'
    utils.verify_offer(data2, utils.protocol_type.UDP, ttl=0, radar_ip = network_settings.RADAR_IP2)

@pytest.mark.skipif(client_id_used != ".10", reason = "1:n feature is not fully implemented")
@order(7)
def test_receive_offerservice_again_for_the_0xb00_client(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar for the first client.
    '''

    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')
    data1 = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify offer for each service and instance '
    utils.verify_offer(data1, utils.protocol_type.UDP, 0x0a)

@pytest.mark.skipif(client_id_used != ".5", reason = "1:n feature is not fully implemented")
@order(8)
def test_receive_offerservice_again_for_the_0x0600_client(multicast_sd_sock2, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar for the second client.
    '''

    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')
    data2 = utils.get_sd(multicast_sd_sock2)
    test_step = 'Verify offer for each service and instance '
    utils.verify_offer(data2, utils.protocol_type.UDP, 0x0a, radar_ip = network_settings.RADAR_IP2)

@pytest.mark.skipif(client_id_used != ".10", reason = "1:n feature is not fully implemented")
@order(9)
def test_send_subscribe_for_0xb00_client(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK for the first client.
    '''
    event_groups = [ [0x01, utils.protocol_type.UDP], \
                     [0x02, utils.protocol_type.UDP], \
                     [0x03, utils.protocol_type.UDP], \
                     [0x04, utils.protocol_type.UDP] ]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02, 0x03, 0x04'
    for event_group in event_groups:
        utils.send_subscribe(event_group[0], 23, event_group[1], settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x03, 0x04'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    data3 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd3 = SD(data3[len(SOMEIP()):len(data1)])
    data4 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd4 = SD(data4[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id, sd3.entry_array[0].eventgroup_id, sd4.entry_array[0].eventgroup_id]
    data = [data1, data2, data3, data4]

    index = 0
    for event_group in event_groups:
        assert (event_group[0] in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group[0])
        print(test_step + ' at index '+str(data_events.index(event_group[0])))
        settings.sd_session_id_receive = utils.verify_subscribeAck(data[data_events.index(event_group[0])], event_group[0], settings, session_id = settings.sd_session_id_receive)
        index +=1

@pytest.mark.skipif(client_id_used != ".5", reason = "1:n feature is not fully implemented")
@order(10)
def test_send_subscribe_for_0x0600_client(unicast_sd_sock2):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK for the second client.
    '''
    event_groups = [ [0x01, utils.protocol_type.UDP], \
                     [0x02, utils.protocol_type.UDP], \
                     [0x03, utils.protocol_type.UDP], \
                     [0x04, utils.protocol_type.UDP] ]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02, 0x03, 0x04'
    for event_group in event_groups:
        send_subscribe_2nd_client_udp_endpoint(event_group[0], 23, sock=unicast_sd_sock2)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x03, 0x04'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock2, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock2, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    data3 = utils.get_sd_ignore_type(unicast_sd_sock2, [0x01])
    sd3 = SD(data3[len(SOMEIP()):len(data1)])
    data4 = utils.get_sd_ignore_type(unicast_sd_sock2, [0x01])
    sd4 = SD(data4[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id, sd3.entry_array[0].eventgroup_id, sd4.entry_array[0].eventgroup_id]
    data = [data1, data2, data3, data4]

    index = 0
    for event_group in event_groups:
        assert (event_group[0] in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group[0])
        print(test_step + ' at index '+str(data_events.index(event_group[0])))
        settings2.sd_session_id_receive_2 = utils.verify_subscribeAck(data[data_events.index(event_group[0])], event_group[0], settings2, session_id = settings2.sd_session_id_receive_2)
        index +=1

@pytest.mark.skipif(client_id_used != ".10", reason = "1:n feature is not fully implemented")
@order(11)
def test_receive_initial_events_for_0xb00_client(udp_fusion_sock):
    '''

    Tests whether initial events arrive after first Subscribe for the first client.
    '''
    test_step = 'Wait for initial events'
    payload1 = bytearray([0x00, 0x00])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x00])

    update_rate = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP, 2)
    front_object_distance = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify initial events'
    utils.verify_message(front_object_distance, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload1))
    utils.verify_message(update_rate, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload2))

@pytest.mark.skipif(client_id_used != ".5", reason = "1:n feature is not fully implemented")
@order(12)
def test_receive_initial_events_for_0x0600_client(udp_fusion_sock2):
    '''

    Tests whether initial events arrive after first Subscribe for the second client.
    '''
    test_step = 'Wait for initial events'
    payload1 = bytearray([0x00, 0x00, 0x00, 0x00])
    payload2 = bytearray([0x00, 0x00])

    update_rate = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP)
    front_object_distance = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP)
    test_step = 'Verify initial events'
    utils.verify_message(update_rate, utils.someip_msg_info(0xbb8, 0x00, settings2.session_id_2 - 1, 0x02, payload1))
    utils.verify_message(front_object_distance, utils.someip_msg_info(0xbbc, 0x00, settings2.session_id_2 - 1, 0x02, payload2))

@pytest.mark.skipif(client_id_used != ".10", reason = "1:n feature is not fully implemented")
@order(13)
def test_notify_for_0xb00_client(multicast_sd_sock, udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed for the first client.
    '''
    test_step = 'Receive Offer Service before Notification'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)
    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    payload2 = bytearray([0xff, 0xff])
    payload3 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfe])
    payload4 = bytearray([0x00, 0x00, 0x07, 0xd0])

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data1))
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1))
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data2 = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data2))
    test_step = 'Verify Notification message 0x02'
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload3))
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    data3 = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data3))
    test_step = 'Verify Notification message 0xBB8'
    utils.verify_message(data3, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload4))
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data4 = utils.get_message(udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data4))
    test_step = 'Verify Notification message 0xBBC'
    utils.verify_message(data4, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload2))

@pytest.mark.skipif(client_id_used != ".5", reason = "1:n feature is not fully implemented")
@order(14)
def test_notify_for_0x0600_client(multicast_sd_sock2, udp_fusion_sock2, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed for the second client.
    '''
    print('\nwaiting to receive offer service message')
    data2 = utils.get_sd(multicast_sd_sock2)  # uncomment for second vlan [10.2.0.5]
    test_step = 'Verify offer for each service and instance '
    utils.verify_offer(data2, utils.protocol_type.UDP, 0x0a, radar_ip = network_settings.RADAR_IP2) # uncomment for second vlan 
    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    payload2 = bytearray([0xff, 0xff])
    payload3 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfe])
    payload4 = bytearray([0x00, 0x00, 0x07, 0xd0])

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP, 2)
    print(repr(data1))
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1))

    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data2 = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP, 2)
    print(repr(data2))
    test_step = 'Verify Notification message 0x02'
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload3))
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    data3 = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP, 2)
    print(repr(data3))
    test_step = 'Verify Notification message 0xBB8'
    utils.verify_message(data3, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload4))
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data4 = utils.get_message(udp_fusion_sock2, utils.protocol_type.UDP, 2)
    print(repr(data4))
    test_step = 'Verify Notification message 0xBBC'
    utils.verify_message(data4, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload2))

@pytest.mark.skipif(client_id_used != ".10", reason = "1:n feature is not fully implemented")
@order(15)
def test_send_unSubscribe_for_0xb00_client(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe from the first client.
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    utils.send_subscribe(0x01, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x02, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x03, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x04, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe

@pytest.mark.skipif(client_id_used != ".5", reason = "1:n feature is not fully implemented")
@order(16)
def test_send_unSubscribe_for_0x0600_client(unicast_sd_sock2):
    '''
    Test Design
    -----------

    Sends Unsubscribe from the second client.
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    send_subscribe_2nd_client_udp_endpoint(0x01, ttl = 0, sock=unicast_sd_sock2)  # ttl = 0 is unsubscribe
    send_subscribe_2nd_client_udp_endpoint(0x02, ttl = 0, sock=unicast_sd_sock2)  # ttl = 0 is unsubscribe
    send_subscribe_2nd_client_udp_endpoint(0x03, ttl = 0 ,sock=unicast_sd_sock2)  # ttl = 0 is unsubscribe
    send_subscribe_2nd_client_udp_endpoint(0x04, ttl = 0, sock=unicast_sd_sock2)  # ttl = 0 is unsubscribe
