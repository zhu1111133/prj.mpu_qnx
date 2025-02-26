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
import socket
import struct
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_SubscribeNack_fusion():
    pass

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

    protocol_type = utils.protocol_type.UDP

    """
    Time definition according to the model
    """
    error_margin = 0.2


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
def fixture_radar_connection(unicast_tcp_radar_sock):
    unicast_tcp_radar_sock.listen(2)
    unicast_tcp_radar_sock.settimeout(20)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture
def get_setup():
    return settings()

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00519,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'


@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00160,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00519,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe(radar_connection, unicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    expected_event_groups = {
        0x01: utils.protocol_type.UDP,
        0x02: utils.protocol_type.TCP,
        0x03: utils.protocol_type.TCP,
        0x04: utils.protocol_type.UDP
    }
    expected_events = set(expected_event_groups.keys())
    received_events = set()
    while received_events < expected_events:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_events.add(event_group)
        event_group_protocol = expected_event_groups[event_group]
        # check other fields except event group here:
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        utils.verify_subscribe(data, event_group, event_group_protocol, settings)
        test_step = 'Send Subscribe NAck for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock, 0)
        r = utils.get_message(radar_connection, utils.protocol_type.TCP, 100)
        test_step = 'Verify Magic Cookie Message '
        assert (r.sub_id == 0) # Check the 15th bit of Message ID
        utils.verify_message(r, utils.someip_msg_info(0x0000, 0xdead, 0xbeef, 0x01, None), 0xffff)

    assert received_events == expected_events
    time.sleep(1)


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_send_notification(radar_connection, unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Sends notification on TCP and UDP for the subscribed events and fields
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    test_step = 'Send event 0xbbc notification'
    payload = bytearray([0x0ff, 0xff])
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)

    test_step = 'Send event 0xbb8 notification'
    payload = bytearray([0x00, 0x00, 0x03, 0xe8])
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    time.sleep(1)


@order(5)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00808,PRS_SOMEIPSD_00519")
def test_retry_subscribe(unicast_sd_sock):
    '''
    Test Design
    -----------

    Not sending SubscribeAck/SubscribeNack after receiving Subscribe, because Client retry to Subscribe
    '''
    test_step = 'Receive Subscribe for eventgroup(0x03) and send SubscribeNack for eventgroup(0x03)'
    data = utils.get_sd(unicast_sd_sock)
    utils.verify_subscribe(data, 0x03, utils.protocol_type.TCP, settings)
    utils.send_subscribeAck(0x03, settings, unicast_sd_sock, 0)

    test_step = 'Receive Subscribe for eventgroup(0x04) and send SubscribeAck for eventgroup(0x04)'
    data = utils.get_sd(unicast_sd_sock)
    utils.verify_subscribe(data, 0x04, utils.protocol_type.UDP, settings)
    utils.send_subscribeAck(0x04, settings, unicast_sd_sock)

    test_step = 'Receive Subscribe for eventgroup(0x01) 3 times and send SubscribeAck for eventgroup(0x01)'
    for i in range(3):
        data = utils.get_sd(unicast_sd_sock)
        end = time.monotonic()
        utils.verify_subscribe(data, 0x01, utils.protocol_type.UDP, settings)
        if i > 0:
            # Expected retry delay is 1 second because RETRY_DELAY is set to 1 second.
            assert end - start > 1 - settings.error_margin
            assert end - start < 1 + settings.error_margin
        start = end

    # Send SubscribeAck after receiving Subscribe 3 times.
    utils.send_subscribeAck(0x01, settings, unicast_sd_sock)

    test_step = 'Receive Subscribe for eventgroup(0x02) 4 times and not send SubscribeAck/SubscribeNack for eventgroup(0x02)'
    # Retry Subscribe is 3 count because SUBSCRIBE_RETRY_MAX is set to 3.
    # So, Expected retry count is 4 count because Subscribe(1 count) add to the retry Subscribe(3 count).
    for i in range(4):
        data = utils.get_sd(unicast_sd_sock)
        end = time.monotonic()
        utils.verify_subscribe(data, 0x02, utils.protocol_type.TCP, settings)
        if i > 0:
            # Expected retry delay is 1 second because RETRY_DELAY is set to 1 second.
            assert end - start > 1 - settings.error_margin
            assert end - start < 1 + settings.error_margin
        start = end

    result = False
    try:
        # timeout is set to 5 second.
        data = utils.get_sd(unicast_sd_sock, 5)
        utils.verify_subscribe(data, 0x02, utils.protocol_type.TCP, settings)
    except socket.timeout:
        print('Not receive Subscribe for eventgroup(0x02) at 5th time')
        result = True

    assert result == True
