########################################################################################################################
#
# Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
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
class someip_dynamic_Dynamic_Identify_The_Right_Event_server():
    pass

class TestCommand(str, Enum):
    START_TEST         = 'S'
    SEND_SUBSCRIBE     = '1'
    SEND_UNSUBSCRIBE   = '2'
    RECEIVED_OFFER     = '3'
    SEND_SUBSCRIBE_S2S = '4'
    EXIT               = 'E'

class settings:
    """
    Settings class.
    """
    # def __init__(self) -> None:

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

    """
    Setup delay
    """
    loop_interval=1
    delay_until_next_act=1.5*loop_interval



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
    # send subscribe in order to trigger the tcp connection from order(3)
    # this command also serves as the command for order(4)
    # you must send the subscribes after listen(2) but before accept
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 2) == TestCommand.SEND_SUBSCRIBE
    unicast_tcp_radar_sock.settimeout(2)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection

@pytest.fixture(name="radar_helper_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.helper_radar_address)
    yield sock.socket
    del sock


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
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    msg = control_channel.get_message(1)
    assert msg == TestCommand.START_TEST
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock, ttl=35)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 2) == TestCommand.RECEIVED_OFFER


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------
    The fixture waits for a subscribe to a tcp eventgroup to connect, it won't work otherwise
    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'


@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = {0x01, 0x03}
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00])
        event_group = utils.get_event_group(data)
        received_event_groups.add(event_group)
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        # check other fields except event group here:
        utils.verify_subscribe(data, event_group, utils.protocol_type.TCP, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert expected_event_groups == received_event_groups # subs for all events received



@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_send_notification(radar_connection, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send notifications for brakeEvent and UpdateRate
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

    test_step = 'Send event 0xbb8 notification'
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    
    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value


@order(5)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,SWS_CM_EXT_00102__SOMEIP,SWS_CM_80030__SOMEIP,SWS_CM_80072__SOMEIP,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03579__SOMEIP_00001")
def test_silently_discarding_event(radar_connection, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Test if Silently discarding SOME/IP event messages for unsubscribed events
    '''
    test_step = 'Receive UnSubscribe'
    print(test_step)

    expected_event_groups = {
        0x01: utils.protocol_type.TCP,
        0x03: utils.protocol_type.TCP
    }
    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    msg = control_channel.get_message(1, 1)
    assert msg == TestCommand.SEND_UNSUBSCRIBE
    expected_events = set(expected_event_groups.keys())
    received_events = set()
    while received_events < expected_events:
        data = utils.get_sd_ignore_type(unicast_sd_sock,[0x00, 0x01])
        test_step = 'Verify UnSubscribe message'
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_events.add(event_group)
        event_group_protocol = expected_event_groups[event_group]
        # check the other fields:
        utils.verify_unsubscribe(data, event_group, event_group_protocol, settings)
    assert received_events == expected_events


    test_step = 'Send event 0x01 notification after UnSubscribe'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x04])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        msg = control_channel.get_byte_array(5,1)

    test_step = 'Send event 0xbb8 notification after UnSubscribe'
    payload_value = 1200
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        msg = control_channel.get_byte_array(5,1)


@order(6)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe_again(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = {0x01, 0x03}
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    msg = control_channel.get_message(1, 1)
    assert msg == TestCommand.SEND_SUBSCRIBE
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00])
        event_group = utils.get_event_group(data)
        received_event_groups.add(event_group)
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        # check other fields except event group here:
        utils.verify_subscribe(data, event_group, utils.protocol_type.TCP, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert expected_event_groups == received_event_groups # subs for all events received


@order(7)
@tests("SC_DSOMEIP_LIB,SWS_CM_10293__SOMEIP,SWS_CM_10325__SOMEIP")
def test_send_notification_with_wrong_event_id_and_srv_id(radar_connection, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send events and fields notifield with wrong event_id and srv_id
    '''
    
    test_step = 'Send event 0x01 notification with wrong srv_id'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message_wrong_srv_id(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        msg = control_channel.get_byte_array(5,1)
    
    test_step = 'Send event 0xbb8 notification with wrong srv_id'
    payload = bytearray([0x00, 0x00, 0x22, 0xb8])
    data = utils.create_message_wrong_srv_id(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        msg = control_channel.get_byte_array(5,1)


    test_step = 'Send event 0x01 notification with wrong event_id'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x13, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        msg = control_channel.get_byte_array(5,1)

    test_step = 'Send event 0xbb8 notification with wrong event_id'
    payload = bytearray([0x00, 0x00, 0x22, 0xe8])
    data = utils.create_message(utils.someip_msg_info(0x14, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        msg = control_channel.get_byte_array(5,1)

@order(8)
@tests("SC_DSOMEIP_LIB")
def test_send_correct_notification(radar_connection, control_channel: serv_sock_utils.ServSock):

    test_step = 'Send correct 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x04])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    msg = control_channel.get_byte_array(5,1)
    assert msg == payload[9:]

    test_step = 'Send correct 0xbb8 notification'
    payload_value = 1200
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value



@order(9)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00188")
def test_send_invalid_notification_expect_no_respons_error(radar_connection, unicast_tcp_radar_sock):

    test_step = 'Send event 0x01 notification with wrong payload'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        r = utils.get_message(unicast_tcp_radar_sock, utils.protocol_type.TCP, 1)
    

    test_step = 'Send event 0xbb8 notification with wrong payload'
    payload = bytearray([0x00, 0x00])
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        r = utils.get_message(unicast_tcp_radar_sock, utils.protocol_type.TCP, 1)

@order(10)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00537")
def test_send_invalid_message_id_notification_expect_no_respons_error(radar_connection, unicast_tcp_radar_sock):

    test_step = 'Send event 0x01 notification with wrong message id'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        r = utils.get_message(unicast_tcp_radar_sock, utils.protocol_type.TCP, 1)

   
    test_step = 'Send event 0xbb8 notification with wrong message id'
    payload = bytearray([0x00, 0x00, 0x22, 0xb8])
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        r = utils.get_message(unicast_tcp_radar_sock, utils.protocol_type.TCP, 1)

@order(11)
@tests("SC_DSOMEIP_LIB,SWS_CM_80028__SOMEIP,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03579__SOMEIP_00001")
def test_s2s_event_subscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    test_step = 'Receive Subscribe for eventgroup...'
    print(test_step)

    control_channel.send_message(TestCommand.SEND_SUBSCRIBE_S2S)
    msg = control_channel.get_message(1, 1)
    
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00])
    event_group = utils.get_event_group(data)
    test_step = 'Verify Subscribe message for eventgroup'
    utils.verify_subscribe(data, event_group, utils.protocol_type.TCP, settings)
    test_step = 'Send Subscribe Ack for eventgroup'
    utils.send_subscribeAck(event_group, settings, unicast_sd_sock)

@order(12)
@tests("SC_DSOMEIP_LIB,SWS_CM_80028__SOMEIP,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03579__SOMEIP_00001")
def test_send_s2s_event_with_wrong_srv_id_and_event_id(radar_connection, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send events with wrong service id and event id
    '''

    test_step = 'Send event 0x03 notification'
    payload = bytearray([0x00, 0x02])
    data = utils.create_s2s_message(utils.someip_msg_info(0x8003, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    msg = control_channel.get_byte_array(2,1)
    assert msg == payload
    
    test_step = 'Send event 0x03 notification with wrong event id'
    payload = bytearray([0x00, 0x03])
    data = utils.create_s2s_message(utils.someip_msg_info(0x8017, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        msg = control_channel.get_byte_array(2,1)

    
    test_step = 'Send event 0x03 notification with wrong srv id'
    payload = bytearray([0x00, 0x04])
    data = utils.create_s2s_message(utils.someip_msg_info(0x8003, 0x00, settings.session_id, "NOTIFICATION", payload), 0x0012)
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Expect no Response back'
    with pytest.raises(socket.timeout):
        msg = control_channel.get_byte_array(2,1)
