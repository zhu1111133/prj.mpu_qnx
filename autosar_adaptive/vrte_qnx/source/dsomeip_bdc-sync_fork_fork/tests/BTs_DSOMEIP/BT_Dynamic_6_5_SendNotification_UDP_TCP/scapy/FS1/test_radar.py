########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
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
class someip_dynamic_Notification_UDP_TCP_client():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_BRAKE_EVENT = '1'
    SEND_PARKING_BRAKE_EVENT = '2'
    SEND_UPDATE_RATE = '3'
    SEND_FRONT_OBJECT_DISTANCE = '4'
    SEND_OFFER = '5'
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
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00310,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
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
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)
	
	
@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,TPS_MANI_03041__SOMEIP_00001")
def test_send_subscribe(unicast_sd_sock, unicast_udp_fusion_sock, unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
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


@order(4)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00464,PRS_SOMEIPSD_00120,PRS_SOMEIPSD_00487")
def test_receive_initial_events(unicast_udp_fusion_sock, unicast_tcp_fusion_sock):
    '''

    Tests whether initial events arrive after first Subscribe
    '''
    test_step = 'Wait for initial events'
    payload1 = bytearray([0x00, 0x00])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x00])

    front_object_distance = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    update_rate = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
    test_step = 'Verify initial events'
    utils.verify_message(front_object_distance, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload1))
    utils.verify_message(update_rate, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload2))


@order(5)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00040,PRS_SOMEIP_00042,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00183,PRS_SOMEIP_00940,PRS_SOMEIPSD_00484,PRS_SOMEIPSD_00801,PRS_SOMEIPSD_00802,SWS_CM_80027__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03050__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001,TPS_MANI_03009,TPS_MANI_03049")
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
    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    payload2 = bytearray([0xff, 0xff])
    payload3 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfe])
    payload4 = bytearray([0x00, 0x00, 0x07, 0xd0])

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
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload3))
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    data3 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
    print(repr(data3))
    test_step = 'Verify Notification message 0xBB8'
    utils.verify_message(data3, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload4))
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data4 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data4))
    test_step = 'Verify Notification message 0xBBC'
    utils.verify_message(data4, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload2))


@order(6)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,TPS_MANI_03041__SOMEIP_00001")
def test_send_unSubscribe(multicast_sd_sock, unicast_sd_sock, unicast_udp_fusion_sock, unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe and test to see if notifications stop
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    utils.send_subscribe(0x01, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x02, 0, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x03, 0, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x04, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe


@order(7)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00388")
def test_receive_no_notifications(unicast_udp_fusion_sock, unicast_tcp_fusion_sock):
    '''

    Tests that no notifications arrive after Stop Subscribe
    '''
    test_step = 'Make sure no initial events arrive after Stop Subscribe'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
        utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
        pytest.fail('Unexpected initial event received after StopSubscribe')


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
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00703,PRS_SOMEIPSD_00120,PRS_SOMEIPSD_00487")
def test_receive_initial_events_again(unicast_udp_fusion_sock, unicast_tcp_fusion_sock):
    '''

    Tests whether initial events arrive after Stop Subscribe and Subscribe again
    '''
    test_step = 'Wait for initial events'
    update_rate = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 5)
    front_object_distance = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 5)
    print(repr(update_rate))

    payload1 = bytearray([0xff, 0xff])
    payload2 = bytearray([0x00, 0x00, 0x07, 0xd0])

    utils.verify_message(update_rate, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload2))
    utils.verify_message(front_object_distance, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload1))


@order(10)
@tests("SC_DSOMEIP_LIB")
def test_notify_again(unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x03])
    payload2 = bytearray([0xff, 0xff])
    payload3 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfb])
    payload4 = bytearray([0x00, 0x00, 0x13, 0x88])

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
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload3))
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    data3 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
    print(repr(data3))
    test_step = 'Verify Notification message 0xBB8'
    utils.verify_message(data3, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload4))
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data4 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    print(repr(data4))
    test_step = 'Verify Notification message 0xBBC'
    utils.verify_message(data4, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload2))
