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
from enum import Enum
import pytest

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
class someip_dynamic_StopOfferService_radar():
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
    SENDING_EVENTS      = '0'
    EVENTS_SENT         = '1'
    EVENTS_RECEIVED     = '2'
    SENT_STOP_OFFER     = '3'
    RECEIVED_STOP_OFFER = '4'
    SENT_OFFER          = '5'


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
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
    del s


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,PRS_SOMEIPSD_00827,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)



@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)
	
	
@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00703,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,TPS_MANI_03041__SOMEIP_00001")
def test_send_subscribe(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    print(unicast_sd_sock)
    event_groups = [ [0x01, utils.protocol_type.UDP], \
                     [0x02, utils.protocol_type.TCP] ]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02'
    for event_group in event_groups:
        utils.send_subscribe(event_group[0], 23, event_group[1], settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02'
    data1 = utils.get_sd(unicast_sd_sock)
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd(unicast_sd_sock)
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


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00040,PRS_SOMEIP_00042,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00925,PRS_SOMEIP_00926,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_notify(multicast_sd_sock, unicast_udp_fusion_sock, unicast_tcp_fusion_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    msg = control_channel.get_message(timeout=10)
    assert TestState(msg) == TestState.EVENTS_SENT

    test_step = 'Receive event notifications from eventgroup:0x1,0x2'
    print(test_step)

    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data1))

    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data2))

    # Events and Field Notification don't come in a particular order
    data_events = [data1.event_id, data2.event_id]
    data = [data1, data2]

    events = [0x01, 0x02]
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    payload3 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    payload = [payload1, payload3]

    # Initialize counter of 0x01 event (exact counter depend on timing of subscribe)
    assert (0x01 in data_events)
    event1Payload = data[data_events.index(0x01)].payload
    assert (len(event1Payload) == len(payload1))
    settings.event1Counter = bytes(event1Payload)[13]
    payload1[13] = settings.event1Counter

    # Initialize counter of 0x02 event (exact counter depend on timing of subscribe)
    assert (0x02 in data_events)
    event2Payload = data[data_events.index(0x02)].payload
    assert (len(event2Payload) == len(payload3))
    settings.event2Counter = bytes(event2Payload)[9]
    payload3[9] = settings.event2Counter

    # Verify Notifications received
    index = 0
    for event in events:
        assert (event in data_events)
        test_step = 'Verify Notification message '+hex (event)
        print(test_step + ' at index '+str(data_events.index(event)))
        utils.verify_message(data[data_events.index(event)], utils.someip_msg_info(event, 0x00, 0, 0x02, payload[index]))
        index +=1

    control_channel.send_message(TestState.EVENTS_RECEIVED.value)


@order(5)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00827,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_for_wait_StopOfferService_and_restart_OfferService(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the stop offer service from radar.
    '''
    msg = control_channel.get_message()
    assert TestState(msg) == TestState.SENT_STOP_OFFER

    print('\nwaiting to receive stop offer service message')
    while True:
        test_step = 'Receive Offer Service'
        data = utils.get_sd(multicast_sd_sock)
        try:
            test_step = 'Verify Stop Offer Service message'
            utils.verify_offer(data, utils.protocol_type.UDP_TCP, 0)
        except Exception as e:
            print(e)
        else:
            break
    control_channel.send_message(TestState.RECEIVED_STOP_OFFER)


@order(6)
@tests("SC_DSOMEIP_LIB")
def test_close_connection(multicast_sd_sock, unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.close()
    del unicast_tcp_fusion_sock


@order(7)
@tests("SC_DSOMEIP_SD_LIB")
def test_get_new_offer_and_reconnect(multicast_sd_sock, unicast_tcp_fusion_sock_new):
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)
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
                     [0x02, utils.protocol_type.TCP], \
                     [0x03, utils.protocol_type.TCP], \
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
        utils.verify_subscribeAck(data[data_events.index(event_group[0])], event_group[0], settings)
        index +=1


@order(9)
@tests("SC_DSOMEIP_LIB")
def test_notify_again(unicast_tcp_fusion_sock_new, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)

    udp_events = []
    for _ in range(6):
        udp_events.append(utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP))

    tcp_events = []
    for _ in range(4):
        tcp_events.append(utils.get_message(unicast_tcp_fusion_sock_new, utils.protocol_type.TCP))

    # Events and Field Notification don't come in a particular order
    data = udp_events + tcp_events
    data_events = [event.event_id for event in data]

    events = [0x01, 0xbbc, 0x02, 0xbb8]
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x04])
    payload2 = bytearray([0xff, 0xff])
    payload3 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfb])
    payload4 = bytearray([0x00, 0x00, 0x00, 0x00])
    payload = [payload1, payload2, payload3, payload4]

    # Verify counter of 0x01 event (counter should increase)
    assert (0x01 in data_events)
    event1Payload = data[data_events.index(0x01)].payload
    assert (len(event1Payload) == len(payload1))
    event1Counter = bytes(event1Payload)[13]
    assert (event1Counter > settings.event1Counter)
    payload1[13] = event1Counter

    # Verify counter of 0x02 event (counter should decrease)
    assert (0x02 in data_events)
    event2Payload = data[data_events.index(0x02)].payload
    assert (len(event2Payload) == len(payload3))
    event2Counter = bytes(event2Payload)[9]
    assert (event2Counter < settings.event2Counter)
    payload3[9] = event2Counter

    # Verify counter of 0xbb8 event (counter should increase with 1000 steps)
    assert (0xbb8 in data_events)
    event3000Payload = data[data_events.index(0xbb8)].payload
    assert (len(event3000Payload) == len(payload4))
    event3000Counter = int.from_bytes(bytes(event3000Payload),"big")
    assert (event3000Counter > settings.event3000Counter)
    assert ((event3000Counter % 1000) == 0)
    payload4[0:4] = event3000Counter.to_bytes(4, byteorder='big')

    index = 0
    for event in events:
        assert (event in data_events)
        test_step = 'Verify Notification message '+hex (event)
        print(test_step + ' at index '+str(data_events.index(event)))
        utils.verify_message(data[data_events.index(event)], utils.someip_msg_info(event, 0x00, 0, 0x02, payload[index]))
        index +=1
