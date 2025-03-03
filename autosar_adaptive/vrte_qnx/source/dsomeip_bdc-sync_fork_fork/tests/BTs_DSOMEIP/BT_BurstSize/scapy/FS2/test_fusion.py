# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
#
#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
TestServer
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.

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
class someip_dynamic_RR_UDP_TP_server():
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
    session_id = 1

    """
    Setting values for test
    """
    # Setting value of SomeipMethodDeployment.separationTimeRequest
    SEPARATION_TIME_REQUEST = 1

    ERROR_MARGIN = 0.2
    total_segment_method_adjust_2 = 3

    m_id_adjust2 = 0x0fbe           # Adjust2 Method Call
    m_id_adjust2_burstSize1 = 0xfbf # Adjust2BurstSize1 Method Call
    m_id_adjust2_burstSize2 = 0xfc0 # Adjust2BurstSize2 Method Call

    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

@pytest.fixture(name="find_service", scope="module", autouse=True)
def fixture_find_service(multicast_sd_sock, control_channel):
    # Waits for Find Service and then sends Offer Service
    msg = control_channel.get_message(1)
    if msg != TestCommand.START_TEST:
        pytest.fail('fusion failed to initialize')
    data = utils.get_sd(multicast_sd_sock)
    utils.verify_find(data, ttl = 700)
    utils.send_offerservice(utils.protocol_type.UDP, settings, sock = multicast_sd_sock, ttl = 700)
    # waiting for find service to find the proxy based on the offer above
    assert control_channel.get_message(1, 30) == TestCommand.FIND_SERVICE  # timeout is to big because the constructor of the proxy contain Adjust method with 40894600 bytes length
    yield

def make_expected_payload():
    payload = bytearray([0x00, 0x00, 0x03, 0xf8,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x03, 0xe8])
    for i in range(1000):
        payload.append(i % 0x100)
    return payload

def get_segmented_messages(unicast_udp_radar_sock, burst_size_request = None):
    # Combine segmented messages
    defrag = utils.Defragment()
    start = time.monotonic()
    # Confirms that receive requested method messages with three segments.
    for i in range(settings.total_segment_method_adjust_2):
        data = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
        end = time.monotonic()
        defrag.defragment(data)
        if (i > 0):
            if (burst_size_request is None):
               # After the first message is received, subsequent messages are received every four seconds (by separationTimeRequest).
                assert end - start > settings.SEPARATION_TIME_REQUEST - settings.ERROR_MARGIN
                assert end - start < settings.SEPARATION_TIME_REQUEST + settings.ERROR_MARGIN
            elif ((i % burst_size_request) == 0):
                # messages are received with a separation time interval per the burstSizeRequest.
                assert end - start > settings.SEPARATION_TIME_REQUEST - settings.ERROR_MARGIN
                assert end - start < settings.SEPARATION_TIME_REQUEST + settings.ERROR_MARGIN
            else:
                assert end - start > 0 - settings.ERROR_MARGIN
                assert end - start < 0 + settings.ERROR_MARGIN
        else:
            assert end - start > 0 - settings.ERROR_MARGIN
            assert end - start < 0 + settings.ERROR_MARGIN
        start = end
    combine_message = defrag.full_tp_message
    return combine_message

def send_response_message(unicast_udp_radar_sock, m_id, c_id, payload):
    first_payload_response = bytearray([0x01]) + payload
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", first_payload_response))
    utils.send_message(data, utils.protocol_type.UDP, settings, sock = unicast_udp_radar_sock)

class TestCommand(str, Enum):
    START_TEST                        =     'S'
    FIND_SERVICE                      =     '0'
    SEND_METHOD_ADJUST_2              =     '1'
    SEND_METHOD_ADJUST_2_BURST_SIZE_1 =     '2'
    SEND_METHOD_ADJUST_2_BURST_SIZE_2 =     '3'
    EXIT                              =     'E'

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB,SWS_CM_10455__SOMEIP")
def test_method_request_messages_with_no_burstSizeRequest(unicast_udp_radar_sock, control_channel, find_service):
    '''
    Test Design
    -----------

    Waits for requests for the Adjust2 method call and sends the correct responses (1020 bytes).
    Confirms that receive requested method messages with three segments.
    In case of the burstSizeRequest is not set, after the first message is received, subsequent messages are received every four seconds (by the separationTimeRequest).

    Test Config
    -----------

    <BURST-SIZE-REQUEST> is no config

    <MAXIMUM-SEGMENT-LENGTH-REQUEST>400</MAXIMUM-SEGMENT-LENGTH-REQUEST>

    <SEPARATION-TIME-REQUEST>1.0</SEPARATION-TIME-REQUEST>
    '''
    payload = make_expected_payload()

    # Call Adjust2 Method
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST_2)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHOD_ADJUST_2

    test_step = 'Verify that three segments of method request messages are received at the expected intervals(1s) when the Adjust2 method call occurs'
    combine_message = get_segmented_messages(unicast_udp_radar_sock)

    test_step = 'Verify that request message that combines three segments is correct'
    utils.verify_message(combine_message, utils.someip_msg_info(settings.m_id_adjust2, settings.c_id, 0, 0x20, payload))

    # Send Response message back
    send_response_message(unicast_udp_radar_sock, settings.m_id_adjust2, settings.c_id, payload)

@order(2)
@tests("SC_DSOMEIP_LIB,SWS_CM_10455__SOMEIP")
def test_method_request_messages_with_burstSizeRequest_is_one(unicast_udp_radar_sock, control_channel, find_service):
    '''
    Test Design
    -----------

    Waits for requests for the Adjust2BurstSize1 method call that is the Adjust2 method with the burstSizeRequest is 1 and sends the correct responses (1020 bytes).
    Confirms that receive requested method messages with three segments.
    In case of the burstSizeRequest is set to one, after the first message is received, subsequent messages are received every four seconds (by the separationTimeRequest).

    Test Config
    -----------

    <BURST-SIZE-REQUEST>1</BURST-SIZE-REQUEST>

    <MAXIMUM-SEGMENT-LENGTH-REQUEST>400</MAXIMUM-SEGMENT-LENGTH-REQUEST>

    <SEPARATION-TIME-REQUEST>1.0</SEPARATION-TIME-REQUEST>
    '''
    payload = make_expected_payload()

    # Call Adjust2BurstSize1 Method
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST_2_BURST_SIZE_1)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHOD_ADJUST_2_BURST_SIZE_1

    test_step = 'Verify that three segments of method request messages are received at the expected intervals(1s) when the Adjust2BurstSize1 method call occurs'
    combine_message = get_segmented_messages(unicast_udp_radar_sock, burst_size_request = 1)

    test_step = 'Verify that request message that combines three segments is correct'
    utils.verify_message(combine_message, utils.someip_msg_info(settings.m_id_adjust2_burstSize1, settings.c_id, 0, 0x20, payload))

    # Send Response message back
    send_response_message(unicast_udp_radar_sock, settings.m_id_adjust2_burstSize1, settings.c_id, payload)

@order(3)
@tests("SC_DSOMEIP_LIB,SWS_CM_10445__SOMEIP,SWS_CM_10455__SOMEIP")
def test_method_request_messages_with_burstSizeRequest_is_two(unicast_udp_radar_sock, control_channel, find_service):
    '''
    Test Design
    -----------

    Waits for requests for the Adjust2BurstSize2 method call that is the Adjust2 method with the burstSizeRequest is 2 and sends the correct responses (1020 bytes).
    Confirms that receive requested method messages with three segments.
    In case of the burstSizeRequest is set to two (or more), messages are received with a separation time interval per the burstSizeRequest.

    Test Config
    -----------

    <BURST-SIZE-REQUEST>2</BURST-SIZE-REQUEST>

    <MAXIMUM-SEGMENT-LENGTH-REQUEST>400</MAXIMUM-SEGMENT-LENGTH-REQUEST>

    <SEPARATION-TIME-REQUEST>1.0</SEPARATION-TIME-REQUEST>
    '''
    payload = make_expected_payload()

    # Call Adjust2BurstSize2 Method
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST_2_BURST_SIZE_2)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHOD_ADJUST_2_BURST_SIZE_2

    # below three test_step are executed inside get_segmented_messages()
    test_step = 'Verify that 1st packet of three segments of method request message is received immediately when the Adjust2BurstSize2 method call occurs'
    test_step = 'Verify that 2nd packet of three segments of method request message is received immediately when the Adjust2BurstSize2 method call occurs'
    test_step = 'Verify that 3rd packet of three segments of method request message is received at the expected intervals(1s) when the Adjust2BurstSize2 method call occurs'
    combine_message = get_segmented_messages(unicast_udp_radar_sock, burst_size_request = 2)

    test_step = 'Verify that request message that combines three segments is correct'
    utils.verify_message(combine_message, utils.someip_msg_info(settings.m_id_adjust2_burstSize2, settings.c_id, 0, 0x20, payload))

    # Send Response message back
    send_response_message(unicast_udp_radar_sock, settings.m_id_adjust2_burstSize2, settings.c_id, payload)
