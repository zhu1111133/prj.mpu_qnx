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

from enum import Enum
import os
import sys
import pytest
import copy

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
class someip_dynamic_Notification_TCP_server():
    pass

class TestCommand(str, Enum):
    START_TEST = 'S'
    SEND_SUBSCRIBE = '1'
    SEND_UNSUBSCRIBE = '2'
    SEND_NOTIFICATION_SETUP = '3'
    RECEIVED_OFFER = '4'
    SEND_FIND = '5'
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
    next_someip_id = 0xa000
    next_sd_id = 1

    """
    SOMEIP session id
    """
    session_id = 0
    session_id_sd_unicast_receive = 1
    session_id_sd_unicast_send = 1
    session_id_sd_multicast_receive = 1
    session_id_sd_multicast_send = 1

subscribe_data = None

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
    # send subscribe in order to trigger the tcp connection from order(2)
    # this command also serves as the command for order(3)
    # you must send the subscribes after listen(2) but before accept
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    command = control_channel.get_message(1, 2)
    assert TestCommand(command) == TestCommand.SEND_SUBSCRIBE
    unicast_tcp_radar_sock.settimeout(2)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection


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
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00841,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock,  control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    assert control_channel.get_message(1, 1) == TestCommand.START_TEST
    control_channel.send_message(TestCommand.SEND_FIND)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    settings.session_id_sd_multicast_receive = utils.verify_find(data, session_id = settings.session_id_sd_multicast_receive)
    test_step = 'Send Offer Service with an invalid type'
    settings.session_id_sd_multicast_send = utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock, ttl=30, type = 0x19, session_id = settings.session_id_sd_multicast_send)
    utils.get_sd(multicast_sd_sock)# ignore wrong offerservice itself
    test_step = 'Listen on SD socket. If it comes find, OfferService of invalid type was ignored'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify find'
    settings.session_id_sd_multicast_receive = utils.verify_find(data, session_id = settings.session_id_sd_multicast_receive)
    test_step = 'Send the correct OfferService'
    settings.session_id_sd_multicast_send = utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock, session_id = settings.session_id_sd_multicast_send)  
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 2) == TestCommand.RECEIVED_OFFER



@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00362,PRS_SOMEIPSD_00131")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------
    The fixture waits for a subscribe to a tcp eventgroup to connect, it won't work otherwise
    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'


@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,SWS_CM_80027__SOMEIP,PRS_SOMEIPSD_00131,PRS_SOMEIPSD_00252,PRS_SOMEIPSD_00261,PRS_SOMEIPSD_00463,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe(multicast_sd_sock, unicast_sd_sock,  control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    global subscribe_data
    test_step = 'Receive StopSubscribe + Subscribe for eventgroups...'
    print(test_step)
    expected_event_groups = {0x02, 0x03, 0x04}
    received_event_groups = set()
    for i in range(5):
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        expected_ttl = 2 if (event_group == 0x07) else 23
        settings.session_id_sd_unicast_receive = utils.verify_subscribe(data, event_group, utils.protocol_type.TCP, settings, session_id = settings.session_id_sd_unicast_receive, ttl = expected_ttl)     
        if event_group == 0x07:
            settings.session_id_sd_unicast_send = utils.send_subscribeAck(0x07, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send, ttl = 0)
        elif (event_group == 0x01):
            pass # don't ack this eventgroup so that we test next subscribe comes with initial request
        else:
            received_event_groups.add(event_group)
            test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
            settings.session_id_sd_unicast_send = utils.send_subscribeAck(event_group, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)
    assert received_event_groups == expected_event_groups

    test_step = 'Receive Subscribe for eventgroups already subscribed...'
    print(test_step)
    for i in range(1,3):
        print(i)
        time.sleep(2)
        settings.session_id_sd_multicast_send = utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock, session_id = settings.session_id_sd_multicast_send)  
        for  j in range(0,4):
            data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
            event_group = utils.get_event_group(data)
            requestInit = False
            if (event_group == 0x01 and i == 1):
                requestInit = True 
            expected_ttl = 2 if (event_group == 0x07) else 23
            settings.session_id_sd_unicast_receive = utils.verify_subscribe(data, event_group, utils.protocol_type.TCP, settings, session_id = settings.session_id_sd_unicast_receive, reqInit = requestInit, ttl = expected_ttl)     
            if (event_group == 0x07):
                settings.session_id_sd_unicast_send = utils.send_subscribeAck(0x07, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send, ttl = 0)
            else:
                settings.session_id_sd_unicast_send = utils.send_subscribeAck(event_group, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)


@order(4)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,PRS_SOMEIP_00183,PRS_SOMEIPSD_00131,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_send_notification(radar_connection, unicast_tcp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Send event 0xbb8 notification'
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(4, 1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    test_step = 'Send message on the TCP socket. If the message would not be sent connection is closed, otherwise is up'
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(5, 1)
    assert msg == payload[9:]



@order(5)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,TPS_MANI_03041__SOMEIP_00001")
def test_unsubscribe(unicast_sd_sock,  control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for unsubscribe message
    '''
    test_step = 'Receive UnSubscribe'
    print(test_step)

    expected_event_groups = {0x01, 0x02, 0x03, 0x04}
    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    msg = control_channel.get_message(1, 3)
    assert msg == TestCommand.SEND_UNSUBSCRIBE
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        test_step = 'Verify UnSubscribe message'
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_event_groups.add(event_group)
        # check other fields:
        settings.session_id_sd_unicast_receive = utils.verify_unsubscribe(data, event_group, utils.protocol_type.TCP, settings, session_id = settings.session_id_sd_unicast_receive)
    assert received_event_groups == expected_event_groups


@order(6)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe_again(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = {0x02, 0x03, 0x07}
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    msg = control_channel.get_message(1, 3)
    assert msg == TestCommand.SEND_SUBSCRIBE
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        expected_ttl = 2 if (event_group == 0x07) else 23
        if event_group == -1:
            continue
        elif event_group == 1:
            settings.session_id_sd_unicast_receive = utils.verify_subscribe(data, 0x01, utils.protocol_type.TCP, settings, session_id = settings.session_id_sd_unicast_receive, ttl = expected_ttl)
            settings.session_id_sd_unicast_send = utils.send_subscribeAck(event_group, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_receive, ttl = 0)
        else:
            received_event_groups.add(event_group)
            test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
            # check other fields except event group here:
            settings.session_id_sd_unicast_receive = utils.verify_subscribe(data, event_group, utils.protocol_type.TCP, settings, session_id = settings.session_id_sd_unicast_receive, ttl = expected_ttl)
            test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
            settings.session_id_sd_unicast_send = utils.send_subscribeAck(event_group, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_receive)
    assert received_event_groups == expected_event_groups
   

@order(7)
@tests("SC_DSOMEIP_LIB")
def test_send_notification_again(radar_connection, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send ParkingBrake (2) and UpdateRate (3000) and expect to receive both after succesfully subscribed
    '''
    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(1,1)
    assert msg == payload[9:]
    
    test_step = 'Send event 0xbb8 notification'
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value
    

@order(8)
@tests("SC_DSOMEIP_LIB")
def test_send_notification_again_after_ttl_expire(radar_connection, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for ttl to expire on Evgrp 7 that contains UpdateRate, that is still active from Evgrp3
    Send ParkingBrake (2) and UpdateRate (3000) and expect to receive both
    '''
    # ttl is 2s, so sleep with a margin to make sure it has expired
    time.sleep(2.5)
    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(1,1)
    assert msg == payload[9:]
    
    test_step = 'Send event 0xbb8 notification'
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value

@order(9)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00709,PRS_SOMEIP_00710")
def test_connection_closed_by_client(unicast_sd_sock, multicast_sd_sock,  control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for unsubscribe message
    '''
    test_step = 'Receive UnSubscribe'
    print(test_step)

    expected_event_groups = {0x02, 0x03, 0x04}
    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    msg = control_channel.get_message(1, 1)
    assert msg == TestCommand.SEND_UNSUBSCRIBE
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        test_step = 'Verify UnSubscribe message'
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        if int.from_bytes(data[20:24], 'big') == 32:
            settings.session_id_sd_unicast_receive += 1
            continue
        received_event_groups.add(event_group)
        print(f'event groupd{received_event_groups}')
        # check other fields:
        settings.session_id_sd_unicast_receive = utils.verify_unsubscribe(data, event_group, utils.protocol_type.TCP, settings, session_id = settings.session_id_sd_unicast_receive)
    assert received_event_groups == expected_event_groups
    test_step ='Capture packets after the connection is closed'
    utils.verify_close_tcp_connection(settings, multicast_sd_sock)
