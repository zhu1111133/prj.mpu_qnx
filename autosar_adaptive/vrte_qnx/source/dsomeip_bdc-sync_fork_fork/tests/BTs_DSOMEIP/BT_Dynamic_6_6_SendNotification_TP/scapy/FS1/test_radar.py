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
import socket
import struct
from enum import Enum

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

# Just a metadata class for name used in .rst
class someip_dynamic_Notification_TP_client():
    pass


class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '0'
    SEND_TP = '1'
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
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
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
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)


@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00703,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,TPS_MANI_03041__SOMEIP_00001")
def test_send_subscribe(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''

    test_step = 'Send Subscribe eventgroup 0x01'

    utils.send_subscribe(0x01, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01'
    test_step = 'Verify Subscribe Ack message from eventgroup 0x01'
    event_group = 0x01
    print(test_step)
    data = utils.get_sd(unicast_sd_sock)
    utils.verify_subscribeAck(data, event_group, settings)


@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00040,PRS_SOMEIP_00042,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00722,PRS_SOMEIP_00723,PRS_SOMEIP_00724,PRS_SOMEIP_00725,PRS_SOMEIP_00727,PRS_SOMEIP_00729,PRS_SOMEIP_00730,PRS_SOMEIP_00746,PRS_SOMEIP_00747,PRS_SOMEIP_00931,PRS_SOMEIP_00367,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_notify(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1'
    print(test_step)
    control_channel.send_message(TestCommand.SEND_TP)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_TP
    data = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP, 10)

    payload = bytearray([0x00, 0x00, 0x28, 0x0a, 0x01, 0x00, 0x00, 0x28, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    for i in range(10240):
        payload.append(i % 0x100)

    payload[13] = data.load[13]
    test_step = 'Verify Notification TP message'
    utils.verify_message(data, utils.someip_msg_info(0x01, 0x00, 0, 0x022, payload))


@order(4)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,TPS_MANI_03041__SOMEIP_00001")
def test_send_unSubscribe(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe and test to see if notifications stop
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1'
    print(test_step)
    utils.send_subscribe(0x01, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe    
    test_step = 'Receive Offer Service without Notification'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)


@order(5)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe_again(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe again to Event Groups, waits for Subscribe ACK
    '''
    test_step = 'Send Subscribe eventgroup 0x01'
    event_group = 0x01
    utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01'
    test_step = 'Verify Subscribe Ack message from eventgroup 0x01'

    print(test_step)
    data = utils.get_sd(unicast_sd_sock)
    utils.verify_subscribeAck(data, event_group, settings)


@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00367")
def test_notify_again(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1'
    print(test_step)
    control_channel.send_message(TestCommand.SEND_TP)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_TP
    data = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP, 10)

    payload = bytearray([0x00, 0x00, 0x28, 0x0a, 0x01, 0x00, 0x00, 0x28, 0x05, 0x10, 0x20, 0x30, 0x40, 0x01])
    for i in range(10240):
        payload.append(i % 0x100)

    payload[13] = data.load[13]
    test_step = 'Verify Notification TP message'
    utils.verify_message(data, utils.someip_msg_info(0x01, 0x00, 0, 0x22, payload))
