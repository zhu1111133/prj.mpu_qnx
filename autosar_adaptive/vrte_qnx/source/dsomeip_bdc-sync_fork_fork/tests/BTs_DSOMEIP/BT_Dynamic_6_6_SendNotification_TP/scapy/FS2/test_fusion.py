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

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils, serv_sock_utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order
protocol_type = utils.protocol_type
source = utils.source

# Just a metadata class for name used in .rst
class someip_dynamic_Notification_TP_server():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_FIND = '0'
    RECEIVED_OFFER = '1'
    SEND_SUBSCRIBE = '2'
    SEND_UNSUBSCRIBE = '3'
    TP_OK = '4'
    EXIT = 'E'

class settings:
    """
    Settings class.
    """
    # def __init__(self) -> None:

    """
    Setup sd socket
    """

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

def send_duplicated_segment(data, protocol, settings, sock):
    if protocol is protocol_type.TP_UDP:
        if (settings.msg_source == source.RADAR):
            frag_num = 0
            for frag in data:
                message = bytes(frag)
                time.sleep(0.005)
                sock.sendto(message,(network_settings.FUSION_IP,network_settings.UDP_FUSION_PORT))
                if frag_num == 1: #send duplicated segment
                    sock.sendto(message,(network_settings.FUSION_IP,network_settings.UDP_FUSION_PORT))
                frag_num = frag_num + 1
        else:
            assert False
    else:
        assert False
    settings.session_id += 1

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

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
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
    assert control_channel.get_message(1, 1) == TestCommand.START
    control_channel.send_message(TestCommand.SEND_FIND)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER


@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB, PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    test_step = 'Receive Subscribe for eventgroup 0x01'
    print(test_step)
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
    test_step = f'Verify Subscribe message for eventgroup 0x01'
    # check other fields except event group here:
    utils.verify_subscribe(data, 0x01, utils.protocol_type.UDP, settings)
    test_step = 'Send Subscribe Ack for eventgroup 0x01'
    utils.send_subscribeAck(0x01, settings, unicast_sd_sock)

@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,PRS_SOMEIP_00722,PRS_SOMEIP_00723,PRS_SOMEIP_00724,PRS_SOMEIP_00725,PRS_SOMEIP_00727,PRS_SOMEIP_00729,PRS_SOMEIP_00730,PRS_SOMEIP_00746,PRS_SOMEIP_00747,PRS_SOMEIP_00931,PRS_SOMEIP_00367,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_send_notification(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x28, 0x0a, 0x01, 0x00, 0x00, 0x28, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    for i in range(10240):
        payload.append(i % 0x100)
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, 0x22, payload))
    utils.send_message(data, utils.protocol_type.TP_UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.TP_OK

@order(4)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,TPS_MANI_03041__SOMEIP_00001")
def test_unsubscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for unsubscribe message
    '''
    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UNSUBSCRIBE
    test_step = 'Receive UnSubscribe'
    print(test_step)
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
    test_step = 'Verify UnSubscribe message'
    # check other fields here:
    utils.verify_unsubscribe(data, 0x01, utils.protocol_type.UDP, settings)


@order(5)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe_again(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    test_step = 'Receive Subscribe for eventgroup 0x01'
    print(test_step)
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
    test_step = f'Verify Subscribe message for eventgroup 0x01'
    # check other fields except event group here:
    utils.verify_subscribe(data, 0x01, utils.protocol_type.UDP, settings)
    test_step = 'Send Subscribe Ack for eventgroup 0x01'
    utils.send_subscribeAck(0x01, settings, unicast_sd_sock)

@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00367")
def test_send_notification_again(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x28, 0x0a, 0x01, 0x00, 0x00, 0x28, 0x05, 0x10, 0x20, 0x30, 0x40, 0x01])
    for i in range(10240):
        payload.append(i % 0x100)
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, 0x22, payload))
    utils.send_message(data, utils.protocol_type.TP_UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.TP_OK

@order(7)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00753")
def test_send_dupicated_segment(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send duplicated segment and comfirm that fusion application does not receive the event
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x28, 0x0a, 0x01, 0x00, 0x00, 0x28, 0x05, 0x10, 0x20, 0x30, 0x40, 0x01])
    for i in range(10240):
        payload.append(i % 0x100)
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, 0x22, payload))
    send_duplicated_segment(data, utils.protocol_type.TP_UDP, settings, unicast_udp_radar_sock)
    time_out = False
    test_step = 'Confirm that fusion application does not send a response'
    try:
        control_channel.get_message(1, 1) == TestCommand.TP_OK
    except socket.timeout:
        time_out = True
    assert time_out
   
