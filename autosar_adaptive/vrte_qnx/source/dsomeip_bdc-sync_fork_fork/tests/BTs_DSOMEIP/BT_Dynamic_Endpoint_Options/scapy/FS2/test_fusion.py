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
class someip_dynamic_Endpoint_Options_client():
    pass

class TestCommand(str, Enum):
    START_TEST = 'S'
    SEND_SUBSCRIBE = '1'
    FIND_SERVICE = '2'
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
    next_sd_id = 1
    next_someip_id = 0xa000

    """
    SOMEIP session id
    """
    session_id = 0

    request_response_delay_min = 3
    request_response_delay_max = 4
    margin_error = 0.5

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

@pytest.fixture(name="unicast_udp_radar_sock2", scope="module")
def fixture_unicast_udp_radar_sock2():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address2)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s


def send_message_different_from_udp_port(data, settings, sock):
    sock.sendto(bytes(data), network_settings.udp_fusion_address)
    settings.next_someip_id += 1
    settings.session_id += 1

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00600,PRS_SOMEIPSD_00601,PRS_SOMEIPSD_00603,PRS_SOMEIPSD_00267,PRS_SOMEIPSD_00268,PRS_SOMEIPSD_00156,PRS_SOMEIPSD_00161,PRS_SOMEIPSD_00162,PRS_SOMEIPSD_00163,PRS_SOMEIPSD_00164,PRS_SOMEIPSD_00528,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    msg = control_channel.get_message(1)
    assert msg == TestCommand.START_TEST , pytest.fail('fusion failed to initialize')
    test_step = 'Receive multicast message (Find Service)'
    test_step = "In the 'get_sd' unicast_sd_sock is used as input which use SD_PORT"
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify A Service Entry Type: Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    test_step = "In the 'send_offerservice' function, port used to send the message is SD_PORT" 
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 1) == TestCommand.FIND_SERVICE


@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIPSD_00462,SWS_CM_80027__SOMEIP,PRS_SOMEIPSD_00305,PRS_SOMEIPSD_00306,PRS_SOMEIPSD_00602,TPS_MANI_03007__SOMEIP_00001,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03052__SOMEIP_00001,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03008__SOMEIP_00001,TPS_MANI_03023__SOMEIP_00001,TPS_MANI_03024__SOMEIP_00001")
def test_subscribe(unicast_sd_sock,  control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = {0x01}
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    msg = control_channel.get_message(1, 1)
    assert msg == TestCommand.SEND_SUBSCRIBE
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        received_event_groups.add(event_group)
        test_step = 'Verify an Eventgroup Entry Type: Subscribe message for eventgroup '+hex(event_group)
        # check other fields except event group here:
        utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock)
    assert expected_event_groups == received_event_groups # subs for all events received
    time.sleep(1)

# @pytest.mark.skip(reason="PRS_SOMEIPSD_00480 is not implemented")
# @order(3)
# @tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00480")
# def test_send_notification(control_channel: serv_sock_utils.ServSock, unicast_udp_radar_sock2, unicast_udp_radar_sock):
#     '''
#     Test Design
#     -----------

#     Send messages and check if the messages have reached the client
#     '''
#     test_step = 'Send correct notification for event 0x01'
    
#     payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
#     data = utils.create_message(utils.someip_msg_info(0x01, 0x00, 0, "NOTIFICATION", payload))
#     utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
#     msg = control_channel.get_byte_array(5, 1)
#     assert msg == payload[9:]

#     test_step = 'Send wrong notification for event 0x01'
#     payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
#     data = utils.create_message(utils.someip_msg_info(0x01, 0x00, 0, "NOTIFICATION", payload))
#     send_message_different_from_udp_port(data, settings, unicast_udp_radar_sock2)

#     test_step = 'check if the client receive the messages'
#     with pytest.raises(socket.timeout):
#         msg = control_channel.get_byte_array(5, 3)
