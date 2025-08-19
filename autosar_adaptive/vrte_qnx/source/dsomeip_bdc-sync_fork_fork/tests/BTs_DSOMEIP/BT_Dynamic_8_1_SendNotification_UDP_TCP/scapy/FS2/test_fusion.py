########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
TestServer
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.

from enum import Enum
import os
import sys
import pytest
import logging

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

logger = logging.getLogger(__name__)

# Just a metadata class for name used in .rst
class someip_dynamic_8_1_Notification_UDP_TCP_server():
    pass

class settings:
    """
    Settings class.
    """
    # def __init__(self) -> None:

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


class TestCommand(str, Enum):
    START                   = 'S'
    RECEIVED_OFFER          = '1'
    GET_SUBSCRIPTION_STATE  = '2'
    IS_SUBSCRIBED           = '3'
    NOT_SUBSCRIBED          = '4'
    SEND_SUBSCRIBE          = '5'
    SEND_UNSUBSCRIBE        = '6'
    SEND_FIND               = '7'
    EXIT                    = 'E'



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
    
@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s


@pytest.fixture(name="unicast_tcp_radar_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="radar_connection", scope="module")
def fixture_radar_connection(unicast_tcp_radar_sock: socket, control_channel):
    unicast_tcp_radar_sock.listen(2)
    # send subscribe in order to trigger the tcp connection from order(2)
    # this command also serves as the command for order(3)
    # you must send the subscribes after listen(2) but before accept
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    command = control_channel.get_message(1, 2)
    assert TestCommand(command) == TestCommand.SEND_SUBSCRIBE
    unicast_tcp_radar_sock.settimeout(10)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock: socket, unicast_sd_sock: socket, unicast_udp_radar_sock: socket, control_channel):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    assert control_channel.get_message(1, 5) == TestCommand.START
    control_channel.send_message(TestCommand.SEND_FIND)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP_TCP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER


@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00362")
def test_setup_connection(radar_connection: Any):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'


@order(3)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00828,PRS_SOMEIPSD_00390,PRS_SOMEIPSD_00391,PRS_SOMEIPSD_00829,PRS_SOMEIPSD_00123,SWS_CM_80027__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe(unicast_sd_sock: socket, control_channel):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = [0x01, 0x02]
    received_event_groups = list()
    for i in range(2): 
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_event_groups.append(event_group)
        event_group_protocol = utils.protocol_type.UDP_TCP
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        print(test_step)
        #check other fields:
        utils.verify_subscribe(data, event_group,event_group_protocol , settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
        
    assert received_event_groups == expected_event_groups # subs for all events received
    
    test_step = 'Confirm subscription for both eventgroups'
    
    subscribe_counter = 0
    MAX_ATTEMPTS = 4 #the maximum number of attempts to get the subscribes for both eventgroups
    
    #if 4 attempts are made, then exit the loop and the test will fail below
    while subscribe_counter < MAX_ATTEMPTS:
        control_channel.send_message(TestCommand.GET_SUBSCRIPTION_STATE) #get the current subscription state
        msg = control_channel.get_message(1)
        if msg == TestCommand.IS_SUBSCRIBED: #if subscribed, then exit
            logger.info('Subscribe confirmed')        
            break 
        else: #otherwise, wait for the subscribe to be done
            logger.info('Still waiting for subscribe to be done...')
            time.sleep(0.1)
            subscribe_counter += 1
    
    logger.info(subscribe_counter)
    assert subscribe_counter in range(0, 3) # could be 0, 1 or 2



@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,PRS_SOMEIP_00183,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_send_notification(radar_connection: Any, unicast_udp_radar_sock: socket, control_channel):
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
    payload = bytearray([0x0ff, 0xff])
    payload_value = 65535
    payload = payload_value.to_bytes(2, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(2,1)
    assert int.from_bytes(msg, "little", signed=False) == payload_value
    
    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

    
    test_step = 'Send event 0xbb8 notification'
    payload = bytearray([0x00, 0x00, 0x03, 0xe8])
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value


@order(5)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,SWS_CM_EXT_00106__SOMEIP,TPS_MANI_03041__SOMEIP_00001")
def test_unsubscribe(unicast_sd_sock: socket, control_channel):
    '''
    Test Design
    -----------

    Waits for unsubscribe message
    '''
    test_step = 'Receive UnSubscribe'
    print(test_step)
    
    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UNSUBSCRIBE
    

    expected_event_groups = {
        0x01: utils.protocol_type.UDP_TCP,
        0x02:  utils.protocol_type.UDP_TCP
    }
    expected_events = set(expected_event_groups.keys())
    received_events = set()
    while received_events < expected_events:
        test_step = 'Verify UnSubscribe message'
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_events.add(event_group)
        event_group_protocol = expected_event_groups[event_group]
        # check other fields:
        utils.verify_unsubscribe(data, event_group, event_group_protocol, settings)
    assert received_events == expected_events



@order(6)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe_again(unicast_sd_sock: socket, control_channel):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = {
        0x02: utils.protocol_type.UDP_TCP,
        0x01: utils.protocol_type.UDP_TCP
    }
    expected_events = set(expected_event_groups.keys())
    received_events = set()
    
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    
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


@order(7)
@tests("SC_DSOMEIP_LIB")
def test_send_notification_again(radar_connection: Any, unicast_udp_radar_sock: socket, control_channel):
    '''
    Test Design
    -----------

    Sends notification on TCP and UDP for the subscribed events and fields
    '''

    test_step = 'Send event 0xbb8 notification'
    payload = bytearray([0x00, 0x00, 0x03, 0xe8])
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

    test_step = 'Send event 0xbbc notification'
    payload = bytearray([0x0ff, 0xff])
    payload_value = 65535
    payload = payload_value.to_bytes(2, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(2,1)
    assert int.from_bytes(msg, "little", signed=False) == payload_value
    
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]
