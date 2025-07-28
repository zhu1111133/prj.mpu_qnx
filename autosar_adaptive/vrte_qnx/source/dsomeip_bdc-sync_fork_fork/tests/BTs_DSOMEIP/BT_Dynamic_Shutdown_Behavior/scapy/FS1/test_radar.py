# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
Test Radar
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import socket
import struct
import pytest
from enum import Enum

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


class someip_dynamic_shutdown_behavior_radar():
    pass


class TestCommand(str, Enum):
    START = 'S'
    SEND_PARKING_BRAKE_EVENT = '1'
    SEND_UPDATE_RATE = '2'
    SEND_OFFER = '3'
    SEND_STOP_OFFER = '4'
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
    event3000Counter = 1000


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_multicast_sd_sock():
    sock = sockets.sd_socket_class(
        network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock


@pytest.fixture(name="unicast_sd_sock", scope="module")
def fixture_unicast_multicast_sd_sock():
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
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

# ------------------------------------------------------------------------------
#                                 Tests
# ------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_offerservice_1(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service in the Initial Wait Phase from radar.
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    print('\nwaiting to receive offer service message in the Initial Wait Phase')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    test_step = 'Receive Offer Service in the Initial Wait Phase'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP, ttl=5)
    # Wait a while to be sure that the Repetition Phase has started
    time.sleep(0.1)


@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00427,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_EXT_0000105")
def test_receive_stop_offerservice_in_repetition_phase(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arrival of the stop offer service in the Repetition phase from radar.
    '''
    print('\nwaiting to receive stop offer service message')
    control_channel.send_message(TestCommand.SEND_STOP_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_STOP_OFFER
    test_step = 'Receive Stop Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Stop Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP, ttl=0) # test PRS_SOMEIPSD_EXT_0000105
    # Wait some time and reoffer service.
    time.sleep(0.1)


@order(3)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_EXT_0000103")
def test_receive_offerservice_2(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the another offer service in the Initial Wait Phase from radar.
    '''
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message in the Initial Wait Phase')
    test_step = 'Receive Offer Service in the Initial Wait Phase'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP, ttl=5) # test PRS_SOMEIPSD_EXT_0000103

    test_step = 'Receive Offer Service in the Repetition Phase'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP, ttl=5)

    test_step = 'Receive Offer Service in the Main Phase'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP, ttl=5)


@order(4)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00427")
def test_receive_stopofferservice_in_main_phase(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arrival of the stop offer service in the Main phase from radar.
    '''
    print('\nwaiting to receive stop offer service message')
    control_channel.send_message(TestCommand.SEND_STOP_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_STOP_OFFER
    test_step = 'Receive Stop Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Stop Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP, ttl=0)
    # Wait some time and reoffer service.
    time.sleep(0.1)


@order(5)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_offerservice_3(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    test_step = 'Receive Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.TCP, ttl=5)


@order(6)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)


@order(7)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    event_groups = [
        0x02, # parkingBrake event
        0x03  # UpdateRate field notifier
    ]
    test_step = 'Send Subscribe eventgroup 0x02, 0x03'
    for event_group in event_groups:
        utils.send_subscribe(event_group, 23, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)

    expected_event_groups = {0x02, 0x03}
    utils.verify_subscribe_ack_eventgroups(unicast_sd_sock, expected_event_groups, settings, 23, 99)      


@order(8)
@tests("SC_DSOMEIP_LIB")
def test_notify(unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event/field notifications from radar'
    expected_events = { 
        2,   # parkingBrake event (event_id)
        3000 # UpdateRate field notifier (event_id)
    }

    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT

    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE

    utils.get_message_expect_events(unicast_tcp_fusion_sock, utils.protocol_type.TCP, expected_events, settings)


@order(9)
@tests("SC_DSOMEIP_SD_LIB")
def test_request_stopoffer(control_channel: serv_sock_utils.ServSock):
    control_channel.send_message(TestCommand.SEND_STOP_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_STOP_OFFER


@order(10)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00428")
def test_receive_stop_offerservice(multicast_sd_sock, unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Wait for the arrival of the stop offer service in the Repetition phase from radar.
    '''
    test_step = 'Receive Stop Offer Service'
    # account for potential offers that are sent before stopoffer
    for _ in range(0, 3):
        print('waiting to receive stop offer service message')
        data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
        test_step = 'Verify Stop Offer Service message'
        someip = SOMEIP(data[0:len(SOMEIP())])
        sd = SD(data[len(SOMEIP()):len(data)])
        assert sd.entry_array[0].type == 0x01
        if sd.entry_array[0].ttl == 0:
            break
    utils.verify_offer(data, utils.protocol_type.TCP, ttl=0)

    while True:
        try:
            utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
        except socket.timeout:
            print('Flushed received events')
            break


@order(11)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00428")
def test_notify_after_stopoffer(unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after StopOffer (none should be received).
    '''
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT

    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE

    test_step = 'Try to receive events/notifiers from radar --- none expected.'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, timeout=2)
