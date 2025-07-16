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

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from enum import Enum

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Notification_TCP_client():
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
    session_id_sd_unicast_receive = 1
    session_id_sd_unicast_send = 1
    session_id_sd_multicast_receive = 1
    session_id_sd_multicast_send = 1
    event2Counter = 0xFF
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
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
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
    settings.session_id_sd_multicast_receive = utils.verify_offer(data, utils.protocol_type.TCP, session_id = settings.session_id_sd_multicast_receive)


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00707,PRS_SOMEIP_00708,TPS_MANI_03051__SOMEIP_00001")
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)

@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_EXT_0000302,PRS_SOMEIPSD_EXT_0000303")
def test_not_notify_with_subscribe_status_not_subscribed(unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Try to read from unicast_tcp_fusion_sock events before subscribe
    '''
    test_step = "Check that events are not sent before subscribe"
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 1) # Test PRS_SOMEIPSD_EXT_0000302/4603
        pytest.fail("Unexpected event before valid subscribe")

@order(4)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00703,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,,PRS_SOMEIPSD_00252,PRS_SOMEIPSD_00261,PRS_SOMEIPSD_EXT_0000304,PRS_SOMEIPSD_EXT_0000305,TPS_MANI_03041__SOMEIP_00001")
def test_send_subscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    event_groups = [0x01, 0x02, 0x03, 0x04]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02, 0x03, 0x04'
    for event_group in event_groups:
        settings.session_id_sd_unicast_send = utils.send_subscribe(event_group, 23, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)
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
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        # Test PRS_SOMEIPSD_EXT_0000304
        settings.session_id_sd_unicast_receive = utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, session_id = settings.session_id_sd_unicast_receive)
        index +=1

    test_step = 'Send again Subscribe for eventgroup 0x01 to verify PRS_SOMEIPSD_EXT_0000305'
    # Test PRS_SOMEIPSD_EXT_0000305
    settings.session_id_sd_unicast_send = utils.send_subscribe(0x01, 23, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)
    test_step = 'Receive SubscribeAck again after status of subscribe was subscribed'
    data5 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    settings.session_id_sd_unicast_receive = utils.verify_subscribeAck(data5, 0x01, settings, session_id = settings.session_id_sd_unicast_receive)

@order(5)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00464,PRS_SOMEIPSD_EXT_0000304")
def test_receive_initial_events(unicast_tcp_fusion_sock):
    '''

    Tests whether initial events arrive after first Subscribe
    '''
    test_step = 'Wait for initial events'
    data1 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
    print(repr(data1))
    print(repr(data2))

    payload1 = bytearray([0x00, 0x00, 0x00, 0x0b])
    payload2 = bytearray([0x00, 0x0c])
    test_step = 'Verify initial events'

    # Initial events might not come in a particular order
    if data1.event_id == 0xbb8:
        # Test /enableEvents() part of PRS_SOMEIPSD_EXT_0000304
        utils.verify_message(data1, utils.someip_msg_info(data1.event_id, 0x00, 0, 0x02, payload1))
        utils.verify_message(data2, utils.someip_msg_info(data2.event_id, 0x00, 0, 0x02, payload2))
    else:
        utils.verify_message(data1, utils.someip_msg_info(data1.event_id, 0x00, 0, 0x02, payload2))
        utils.verify_message(data2, utils.someip_msg_info(data2.event_id, 0x00, 0, 0x02, payload1))

@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00040,PRS_SOMEIP_00042,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00051,PRS_SOMEIPSD_EXT_0000304,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00183,SWS_CM_80027__SOMEIP,PRS_SOMEIP_00707,PRS_SOMEIP_00708,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_notify(multicast_sd_sock, unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive Offer Service before Notification'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    settings.session_id_sd_multicast_receive = utils.verify_offer(data, utils.protocol_type.TCP)

    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    
    # Payloads used to verify notifications
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfe])
    payload3 = bytearray([0x00, 0x00, 0x07, 0xd0])
    payload4 = bytearray([0xff, 0xff])

    # Brake Event
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data1))
    test_step = "Verify Notification message 0x01"
    utils.verify_message(data1, utils.someip_msg_info(data1.event_id, 0x00, 0, 0x02, payload1)) # Test /enableEvents() part of PRS_SOMEIPSD_EXT_0000304

    # Parking Brake Event
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data2))
    test_step = "Verify Notification message 0x02"
    utils.verify_message(data2, utils.someip_msg_info(data2.event_id, 0x00, 0, 0x02, payload2))

    # Update Rate
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    data3 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data3))
    test_step = "Verify Notification 0xbb8"
    utils.verify_message(data3, utils.someip_msg_info(data3.event_id, 0x00, 0, 0x02, payload3))

    # Front Object Distance
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data4 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data4))
    test_step = "Verify Notification 0xbbc"
    utils.verify_message(data4, utils.someip_msg_info(data4.event_id, 0x00, 0, 0x02, payload4))


@order(7)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,PRS_SOMEIPSD_EXT_0000306,TPS_MANI_03041__SOMEIP_00001")
def test_send_unSubscribe(unicast_tcp_fusion_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe and test to see if notifications stop
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    settings.session_id_sd_unicast_send = utils.send_subscribe(0x01, 0, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)  # ttl = 0 is unsubscribe
    settings.session_id_sd_unicast_send = utils.send_subscribe(0x02, 0, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)  # ttl = 0 is unsubscribe
    settings.session_id_sd_unicast_send = utils.send_subscribe(0x03, 0, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)  # ttl = 0 is unsubscribe
    settings.session_id_sd_unicast_send = utils.send_subscribe(0x04, 0, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)  # ttl = 0 is unsubscribe


@order(8)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_EXT_0000306,PRS_SOMEIPSD_00388")
def test_receive_no_notifications(unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''

    Tests that no notifications arrive after Stop Subscribe
    '''
    test_step = 'Make sure no events arrive after Stop Subscribe'

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE

    with pytest.raises(socket.timeout):
        utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 1)# Test PRS_SOMEIPSD_EXT_0000306
        pytest.fail('Unexpected events received after StopSubscribe')


@order(9)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe_again(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe again to Event Groups, waits for Subscribe ACK
    '''

    event_groups = [0x01, 0x02, 0x03, 0x04]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02, 0x03, 0x04'
    for event_group in event_groups:
        settings.session_id_sd_unicast_send = utils.send_subscribe(event_group, 23, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)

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
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        settings.session_id_sd_unicast_receive = utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, session_id = settings.session_id_sd_unicast_receive)
        index +=1


@order(10)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB")
def test_receive_initial_events_again(unicast_tcp_fusion_sock):
    '''

    Tests whether initial events arrive after Stop Subscribe and Subscribe again
    '''
    test_step = 'Wait for initial events'
    data1 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 5)
    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 5)
    print(repr(data1))
    print(repr(data2))

    payload1 = bytearray([0x00, 0x00, 0x0f, 0xa0])
    payload2 = bytearray([0xff, 0xff])

    # Initial events might not come in a particular order
    if data1.event_id == 0xbb8:
        utils.verify_message(data1, utils.someip_msg_info(data1.event_id, 0x00, 0, 0x02, payload1))
        utils.verify_message(data2, utils.someip_msg_info(data2.event_id, 0x00, 0, 0x02, payload2))
    else:
        utils.verify_message(data1, utils.someip_msg_info(data1.event_id, 0x00, 0, 0x02, payload2))
        utils.verify_message(data2, utils.someip_msg_info(data2.event_id, 0x00, 0, 0x02, payload1))


@order(11)
@tests("SC_DSOMEIP_LIB")
def test_notify_again(unicast_tcp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    
    # Payloads used to verify notifications
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x05])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xf9])
    payload3 = bytearray([0x00, 0x00, 0x1b, 0x58])
    payload4 = bytearray([0xff, 0xff])

    # Brake Event
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data1))
    test_step = "Verify Notification message 0x01"
    utils.verify_message(data1, utils.someip_msg_info(data1.event_id, 0x00, 0, 0x02, payload1))

    # Parking Brake Event
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data2))
    test_step = "Verify Notification message 0x02"
    utils.verify_message(data2, utils.someip_msg_info(data2.event_id, 0x00, 0, 0x02, payload2))

    # Update Rate
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    data3 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data3))
    test_step = "Verify Notification 0xbb8"
    utils.verify_message(data3, utils.someip_msg_info(data3.event_id, 0x00, 0, 0x02, payload3))

    # Front Object Distance
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data4 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data4))
    test_step = "Verify Notification 0xbbc"
    utils.verify_message(data4, utils.someip_msg_info(data4.event_id, 0x00, 0, 0x02, payload4))

@order(12)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00465")
def test_initial_event_is_not_send_for_non_field_event(unicast_tcp_fusion_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Verify if Server don't send initial event for non-field event
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    settings.session_id_sd_unicast_send = utils.send_subscribe(0x01, 0, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)  # ttl = 0 is unsubscribe
    settings.session_id_sd_unicast_send = utils.send_subscribe(0x02, 0, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)  # ttl = 0 is unsubscribe
    settings.session_id_sd_unicast_send = utils.send_subscribe(0x03, 0, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)  # ttl = 0 is unsubscribe
    settings.session_id_sd_unicast_send = utils.send_subscribe(0x04, 0, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)  # ttl = 0 is unsubscribe

    test_step = 'Make sure no events arrive after Stop Subscribe'

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE

    with pytest.raises(socket.timeout):
        utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 1)
        pytest.fail('Unexpected events received after StopSubscribe')

    event_groups = [0x01]
    test_step = 'Send Subscribe eventgroup 0x01'

    settings.session_id_sd_unicast_send = utils.send_subscribe(0x01, 23, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)

    test_step = 'Receive Subscribe Ack eventgroup 0x01'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])

    # Subscribe Ack
    data_events = sd1.entry_array[0].eventgroup_id


    assert (0x01 == data_events)
    test_step = 'Verify Subscribe Ack event_group '+hex (0x01)
    settings.session_id_sd_unicast_receive = utils.verify_subscribeAck(data1, 0x01, settings, session_id = settings.session_id_sd_unicast_receive)


    unicast_tcp_fusion_sock.settimeout(5)
    test_step = 'Expect NO initial event for eventgroup 0x01'
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 1)
        pytest.fail('Unexpected initial event received after subscribe to eventgroup 0x01')


@order(13)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00571")
def test_initial_event_is_send_for_2_eventgroups_with_same_field(unicast_tcp_fusion_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups 0x03 and 0x07.
    Verify if the Server send initial events for every subscription separately
    '''
    event_groups = [ [0x03, utils.protocol_type.TCP], \
                     [0x07, utils.protocol_type.TCP] ]
    test_step = 'Send Subscribe eventgroup 0x03, 0x07'
    for event_group in event_groups:
        settings.session_id_sd_unicast_send = utils.send_subscribe(event_group[0], 23, event_group[1], settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)

    test_step = 'Receive Subscribe Ack eventgroup 0x03, 0x07'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x00,0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x00,0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data2)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id]
    data = [data1, data2]

    index = 0
    for event_group in event_groups:
        assert (event_group[0] in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group[0])
        print(test_step + ' at index '+str(data_events.index(event_group[0])))
        settings.session_id_sd_unicast_receive = utils.verify_subscribeAck(data[data_events.index(event_group[0])], event_group[0], settings, session_id = settings.session_id_sd_unicast_receive)
        index +=1

    # Payload of initial event
    payload = bytearray([0x00, 0x00, 0x23, 0x28])

    test_step = 'Receive initial event notifications from eventgroup:0x3,0x7'
    print(test_step)

    data1 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data1))

    test_step = 'Verify Notification message '+hex(0xbb8)+' from eventgroup 0x3'
    print(test_step)
    utils.verify_message(data1, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload))

    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data2))

    test_step = 'Verify Notification message '+hex(0xbb8)+' from eventgroup 0x7'
    print(test_step)
    utils.verify_message(data2, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload))


@order(14)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00121,PRS_SOMEIPSD_00122,PRS_SOMEIPSD_00704")
def test_send_subscribe_again_field(unicast_sd_sock, unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe again to Event Groups, waits for Subscribe ACK
    '''
    payload = bytearray([0x00, 0x00, 0x23, 0x28])
    event_group = 0x03
    settings.session_id_sd_unicast_send = utils.send_subscribe(event_group, 0, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)

    test_step = 'Send Subscribe after StopSubscribe for event_group 0x03'
    print(test_step)
    settings.session_id_sd_unicast_send = utils.send_subscribe(event_group, 23, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send)
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data[len(SOMEIP()):len(data)])
    data_event = sd1.entry_array[0].eventgroup_id
    assert (event_group == data_event)
    test_step = 'Verify Subscribe Ack event_group ' + hex(event_group)
    print(test_step)
    settings.session_id_sd_unicast_receive = utils.verify_subscribeAck(data, event_group, settings, session_id = settings.session_id_sd_unicast_receive)
    
    test_step = 'Check to see if we receive initial event for 0x03'
    initial_event = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    utils.verify_message(initial_event, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload))

    test_step = 'Send Subscribe again for event_group 0x03'
    settings.session_id_sd_unicast_send = utils.send_subscribe(event_group, 23, utils.protocol_type.TCP, settings, unicast_sd_sock, session_id = settings.session_id_sd_unicast_send, reqInit = False)
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data[len(SOMEIP()):len(data)])
    data_event = sd1.entry_array[0].eventgroup_id
    assert (event_group == data_event)
    test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
    print(test_step)
    settings.session_id_sd_unicast_receive = utils.verify_subscribeAck(data, event_group, settings, session_id = settings.session_id_sd_unicast_receive)

    test_step = "Check that no initial event is sent after second subscribe"
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 1)
        pytest.fail("Unexpected initial event after second valid subscribe")