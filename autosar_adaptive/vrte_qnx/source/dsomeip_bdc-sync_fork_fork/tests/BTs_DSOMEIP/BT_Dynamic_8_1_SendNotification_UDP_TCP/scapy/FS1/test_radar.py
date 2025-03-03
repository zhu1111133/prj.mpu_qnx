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
class someip_dynamic_8_1_Notification_UDP_TCP_client():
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

class TestCommand(str, Enum):
    START                      = 'S'
    SEND_BRAKE_EVENT           = '1'
    SEND_PARKING_BRAKE_EVENT   = '2'
    SEND_UPDATE_RATE           = '3'
    SEND_FRONT_OBJECT_DISTANCE = '4'
    SEND_OFFER                 = '5'
    EXIT                       = 'E'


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
    s = serv_sock_utils.ServSock('192.168.111.11', 31337)
    assert s.get_message(1, 1) == TestCommand.START
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock, control_channel):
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
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)


@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00461")
def test_setup_connection(unicast_tcp_fusion_sock):
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)
	
	
@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00387,PRS_SOMEIPSD_00846,PRS_SOMEIPSD_00386,PRS_SOMEIPSD_00385,PRS_SOMEIPSD_00486,PRS_SOMEIPSD_00807,PRS_SOMEIPSD_00270,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00703,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03050__SOMEIP_00001")
def test_send_subscribe(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    event_groups = [ [0x01, utils.protocol_type.UDP_TCP], \
                     [0x02, utils.protocol_type.UDP_TCP]
                   ]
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
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00040,PRS_SOMEIP_00042,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00183,SWS_CM_80027__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_notify(multicast_sd_sock, unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    
    test_step = 'Receive Offer Service before Notification'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)

    test_step = 'Receive event notifications from eventgroup:0x1,0x2'
    print(test_step)

    
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    
    
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data1))
    

    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    
    data2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data2))
    
    
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    

    data3 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data3))
    
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    
    
    data4 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data4))
    


    # Events and Field Notification don't come in a particular order
    data_events = [data1.event_id, data2.event_id, data3.event_id, data4.event_id]
    data = [data1, data2, data3, data4]

    events = [0x01, 0xbbc, 0x02, 0xbb8]
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x3])
    payload2 = bytearray([0xff, 0xff])
    payload3 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfa])
    payload4 = bytearray([0x00, 0x00, 0x17, 0x70])
    payload = [payload1, payload2, payload3, payload4]


    # Verify Notifications received
    index = 0
    for event in events:
        assert (event in data_events)
        test_step = 'Verify Notification message '+hex (event)
        print(test_step + ' at index '+str(data_events.index(event)))
        utils.verify_message(data[data_events.index(event)], utils.someip_msg_info(event, 0x00, 0, 0x02, payload[index]))
        index +=1


@order(6)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,PRS_SOMEIPSD_00388,PRS_SOMEIPSD_00389,PRS_SOMEIPSD_00574,TPS_MANI_03041__SOMEIP_00001")
def test_send_unSubscribe(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe and test to see if notifications stop
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x2'
    print(test_step)
    utils.send_subscribe(0x01, 0, utils.protocol_type.UDP_TCP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x02, 0, utils.protocol_type.UDP_TCP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    test_step = 'Receive Offer Service without Notification'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)


@order(7)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe_again(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe again to Event Groups, waits for Subscribe ACK
    '''
    event_groups = [ [0x01, utils.protocol_type.UDP_TCP], \
                     [0x02, utils.protocol_type.UDP_TCP]
                   ]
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


@order(8)
@tests("SC_DSOMEIP_LIB")
def test_notify_again(unicast_udp_fusion_sock, unicast_tcp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1,0x2'
    print(test_step)

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    
    
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data1))
    

    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    
    data2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    print(repr(data2))
   
    
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    

    data3 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data3))
    
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
    
    
    data4 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP)
    print(repr(data4))
    

    # Events and Field Notification don't come in a particular order
    data_events = [data1.event_id, data2.event_id,  data3.event_id, data4.event_id]
    data = [data1, data2, data3, data4]

    events = [0x01, 0xbbc, 0x02, 0xbb8]
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x07])
    payload2 = bytearray([0xff, 0xff])
    payload3 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xf6])
    payload4 = bytearray([0x00, 0x00, 0x17, 0x70])
    payload = [payload1, payload2, payload3, payload4]


    index = 0
    for event in events:
        assert (event in data_events)
        test_step = 'Verify Notification message '+hex (event)
        print(test_step + ' at index '+str(data_events.index(event)))
        utils.verify_message(data[data_events.index(event)], utils.someip_msg_info(event, 0x00, 0, 0x02, payload[index]))
        index +=1