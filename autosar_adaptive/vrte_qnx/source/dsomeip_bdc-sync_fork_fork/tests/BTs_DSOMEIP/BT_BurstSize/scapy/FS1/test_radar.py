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
from utils import serv_sock_utils
from utils import sockets
from enum import Enum

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_RR_UDP_TP_client():
    pass

class settings:
    """
    Settings class.
    """

    # Set direction of messages send
    msg_source = utils.source.FUSION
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
    session_id = 1
    sd_session_id = 0

    """
    Setting values for test
    """
    # Setting value of SomeipEventDeployment.separationTime
    SEPARATION_TIME = 2
    # Setting value of SomeipEventDeployment.separationTimeResponse
    SEPARATION_TIME_RESPONSE = 1

    ERROR_MARGIN = 0.2
    TOTAL_SEGMENT_BRAKE_EVENT = 3
    TOTAL_SEGMENT_METHOD_ADJUST = 6

    m_id_brakeEvent = 0x0001            # brake Event Id
    m_id_brakeEvent_burstSize1 = 0x000b # brakeEventBurstSize1 Event Id
    m_id_brakeEvent_burstSize2 = 0x0015 # brakeEventBurstSize2 Event Id
    m_id_adjust = 0x0fa0                # Adjust Method Call
    m_id_adjust_burstSize1 = 0x0fa1     # AdjustBurstSize1 Method Call
    m_id_adjust_burstSize2 = 0x0fa2     # AdjustBurstSize2 Method Call

    c_id_brakeEvent = 0x0000
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id_adjust = 0xb00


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

@pytest.fixture(name="offer_service", scope="module", autouse=True)
def fixture_offer_service(multicast_sd_sock, control_channel):
    # Wait for the arrival of the offer service from radar.
    control_channel.send_message(TestCommand.SEND_OFFER)
    data = utils.get_sd(multicast_sd_sock)
    utils.verify_offer(data, utils.protocol_type.UDP)
    assert control_channel.get_message(1, 3) == TestCommand.SEND_OFFER
    yield

def send_subscribe_eventgroup_0x01(unicast_sd_sock):
    # Send Subscribe eventgroup 0x01
    utils.send_subscribe(0x01, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)
    # Receive Subscribe Ack eventgroup 0x01
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    # Verify Subscribe Ack eventgroup 0x01
    utils.verify_subscribeAck(data, 0x01, settings)

def send_method_call_message(unicast_udp_fusion_sock, m_id, c_id):
    payload = bytearray([0x00,0x00,0x00,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, sock= unicast_udp_fusion_sock)

def get_segmented_messages(unicast_udp_fusion_sock, total_segment, SEPARATION_TIME, burst_size = None):
    # Combine segmented messages
    defrag = utils.Defragment()
    start = time.monotonic()
    for i in range(total_segment):
        data = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
        end = time.monotonic()
        defrag.defragment(data)
        if i > 0:
            if (burst_size is None):
               # After the first message is received, subsequent messages are received with a separation time interval.
                assert end - start > SEPARATION_TIME - settings.ERROR_MARGIN
                assert end - start < SEPARATION_TIME + settings.ERROR_MARGIN
            elif ((i % burst_size) == 0):
                # messages are received with a separation time interval per the burst_size.
                assert end - start > SEPARATION_TIME - settings.ERROR_MARGIN
                assert end - start < SEPARATION_TIME + settings.ERROR_MARGIN
            else:
                assert end - start > 0 - settings.ERROR_MARGIN
                assert end - start < 0 + settings.ERROR_MARGIN
        else:
            assert end - start > 0 - settings.ERROR_MARGIN
            assert end - start < 0 + settings.ERROR_MARGIN
        start = end
    combine_message = defrag.full_tp_message
    return combine_message

def verify_event_message(combine_message, m_id, c_id):
    payload = bytearray([0x00, 0x00, 0x03, 0xed, 0x01, 0x00, 0x00, 0x03, 0xE8])
    for i in range(1000):
        payload.append(i % 0x100)
    utils.verify_message(combine_message, utils.someip_msg_info(m_id, c_id, 0, 0x22, payload))

def verify_response_message(combine_message, m_id, c_id):
    payload = bytearray([0x01, 0x00, 0x00, 0x20, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x20, 0x00])
    for i in range(8192):
        payload.append(i % 0x100)
    utils.verify_message(combine_message, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, payload))

class TestCommand(str, Enum):
    SEND_OFFER                    = '0'
    SEND_BRAKE_EVENT              = '1'
    SEND_BRAKE_EVENT_BURST_SIZE_1 = '2'
    SEND_BRAKE_EVENT_BURST_SIZE_2 = '3'
    EXIT                          = 'E'

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB,SWS_CM_10454__SOMEIP")
def test_event_messages_with_no_burstSize(unicast_udp_fusion_sock, unicast_sd_sock, control_channel, offer_service):
    '''
    Test Design
    -----------

    Sends the brakeEvent event (1009 bytes).
    Confirms that receive event messages with three segments.
    In case of the burstSize is not set, after the first message is received, subsequent messages are received every five seconds (by the separationTime).

    Test Config
    -----------

    <BURST-SIZE> is not config

    <MAXIMUM-SEGMENT-LENGTH>400</MAXIMUM-SEGMENT-LENGTH>

    <SEPARATION-TIME>2.0</SEPARATION-TIME>
    '''
    # Send Subscribe eventgroup 0x01
    send_subscribe_eventgroup_0x01(unicast_sd_sock)

    # Send brakeEvent Event
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)

    test_step = 'Verify that three segments of event messages are received at the expected intervals(2s) when the brakeEvent event occurs'
    # Confirms that receive event messages with three segments.
    combine_message = get_segmented_messages(unicast_udp_fusion_sock, settings.TOTAL_SEGMENT_BRAKE_EVENT, settings.SEPARATION_TIME)

    test_step = 'Verify that event message that combines three segments is correct'
    verify_event_message(combine_message, settings.m_id_brakeEvent, settings.c_id_brakeEvent)

    assert control_channel.get_message(1, 2) == TestCommand.SEND_BRAKE_EVENT

@order(2)
@tests("SC_DSOMEIP_LIB,SWS_CM_10454__SOMEIP")
def test_event_messages_with_burstSize_is_one(unicast_udp_fusion_sock, unicast_sd_sock, control_channel, offer_service):
    '''
    Test Design
    -----------

    Sends the brakeEventBurstSize1 event (1009 bytes) that is the brakeEvent event with the burstSize is 1.
    Confirms that receive event messages with three segments.
    In case of the burstSize is set to one, after the first message is received, subsequent messages are received every five seconds (by the separationTime).

    Test Config
    -----------

    <BURST-SIZE>1</BURST-SIZE>

    <MAXIMUM-SEGMENT-LENGTH>400</MAXIMUM-SEGMENT-LENGTH>

    <SEPARATION-TIME>2.0</SEPARATION-TIME>
    '''
    # Send Subscribe eventgroup 0x01
    send_subscribe_eventgroup_0x01(unicast_sd_sock)

    # Send brakeEventBurstSize1 Event
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT_BURST_SIZE_1)

    test_step = 'Verify that three segments of event messages are received at the expected intervals(2s) when the brakeEventBurstSize1 event occurs'
    # Confirms that receive event messages with three segments.
    combine_message = get_segmented_messages(unicast_udp_fusion_sock, settings.TOTAL_SEGMENT_BRAKE_EVENT, settings.SEPARATION_TIME, burst_size = 1)

    test_step = 'Verify that event message that combines three segments is correct'
    verify_event_message(combine_message, settings.m_id_brakeEvent_burstSize1, settings.c_id_brakeEvent)

    assert control_channel.get_message(1, 2) == TestCommand.SEND_BRAKE_EVENT_BURST_SIZE_1

@order(3)
@tests("SC_DSOMEIP_LIB,SWS_CM_10445__SOMEIP,SWS_CM_10454__SOMEIP")
def test_event_messages_with_burstSize_is_two(unicast_udp_fusion_sock, unicast_sd_sock, control_channel, offer_service):
    '''
    Test Design
    -----------

    Sends the brakeEventBurstSize2 event (1009 bytes) that is the brakeEvent event with the burstSize is 2.
    Confirms that receive event messages with three segments.
    In case of the burstSize is set to two (or more), messages are received with a separation time interval per the burstSize.

    Test Config
    -----------

    <BURST-SIZE>2</BURST-SIZE>

    <MAXIMUM-SEGMENT-LENGTH>400</MAXIMUM-SEGMENT-LENGTH>

    <SEPARATION-TIME>2.0</SEPARATION-TIME>
    '''
    # Send Subscribe eventgroup 0x01
    send_subscribe_eventgroup_0x01(unicast_sd_sock)

    # Send brakeEventBurstSize2 Event
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT_BURST_SIZE_2)

    # below three test_step are executed inside get_segmented_messages()
    test_step = 'Verify that 1st packet of three segments of event message is received immediately when the brakeEventBurstSize2 event occurs'
    test_step = 'Verify that 2nd packet of three segments of event message is received immediately when the brakeEventBurstSize2 event occurs'
    test_step = 'Verify that 3rd packet of three segments of event message is received at the expected intervals(2s) when the brakeEventBurstSize2 event occurs'
    # Confirms that receive event messages with three segments.
    combine_message = get_segmented_messages(unicast_udp_fusion_sock, settings.TOTAL_SEGMENT_BRAKE_EVENT, settings.SEPARATION_TIME, burst_size = 2)

    test_step = 'Verify that event message that combines three segments is correct'
    verify_event_message(combine_message, settings.m_id_brakeEvent_burstSize2, settings.c_id_brakeEvent)

    assert control_channel.get_message(1, 2) == TestCommand.SEND_BRAKE_EVENT_BURST_SIZE_2

@order(4)
@tests("SC_DSOMEIP_LIB")
def test_method_response_messages_with_no_burstSizeResponse(unicast_udp_fusion_sock, offer_service):
    '''
    Test Design
    -----------

    Sends requests for the Adjust method call and waits for the correct responses (8213 bytes).
    Confirms that receive response back messages with six segments.
    In case of the burstSizeResponse is not set, after the first message is received, subsequent messages are received every three seconds (by the separationTimeResponse).

    Test Config
    -----------

    <BURST-SIZE-RESPONSE> no config

    <MAXIMUM-SEGMENT-LENGTH-RESPONSE>1392</MAXIMUM-SEGMENT-LENGTH-RESPONSE>

    <SEPARATION-TIME-RESPONSE>1.0</SEPARATION-TIME-RESPONSE>
    '''
    # Send Request for Adjust Method Call
    send_method_call_message(unicast_udp_fusion_sock, settings.m_id_adjust, settings.c_id_adjust)

    test_step = 'Verify that six segments of method response back messages are received at the expected intervals(1s) when the Adjust method call occurs'
    # Confirms that receive response back messages with six segments.
    combine_message = get_segmented_messages(unicast_udp_fusion_sock, settings.TOTAL_SEGMENT_METHOD_ADJUST, settings.SEPARATION_TIME_RESPONSE)

    test_step = 'Verify that response back message that combines six segments is correct'
    verify_response_message(combine_message, settings.m_id_adjust, settings.c_id_adjust)

@order(5)
@tests("SC_DSOMEIP_LIB")
def test_method_response_messages_with_burstSizeResponse_is_one(unicast_udp_fusion_sock, offer_service):
    '''
    Test Design
    -----------

    Sends requests for the AdjustBurstSize1 method call that is the Adjust method with the burstSizeResponse is 1 and waits for the correct responses (8213 bytes).
    Confirms that receive response back messages with six segments.
    In case of the burstSizeResponse is set to one, after the first message is received, subsequent messages are received every three seconds (by the separationTimeResponse).

    Test Config
    -----------

    <BURST-SIZE-RESPONSE>1</BURST-SIZE-RESPONSE>

    <MAXIMUM-SEGMENT-LENGTH-RESPONSE>1392</MAXIMUM-SEGMENT-LENGTH-RESPONSE>

    <SEPARATION-TIME-RESPONSE>1.0</SEPARATION-TIME-RESPONSE>
    '''
    # Send Request for AdjustBurstSize1 Method Call
    send_method_call_message(unicast_udp_fusion_sock, settings.m_id_adjust_burstSize1, settings.c_id_adjust)

    test_step = 'Verify that six segments of method response back messages are received at the expected intervals(1s) when the AdjustBurstSize1 method call occurs'
    # Confirms that receive response back messages with six segments.
    combine_message = get_segmented_messages(unicast_udp_fusion_sock, settings.TOTAL_SEGMENT_METHOD_ADJUST, settings.SEPARATION_TIME_RESPONSE, burst_size = 1)

    test_step = 'Verify that response back message that combines six segments is correct'
    verify_response_message(combine_message, settings.m_id_adjust_burstSize1, settings.c_id_adjust)

@order(6)
@tests("SC_DSOMEIP_LIB,SWS_CM_10445__SOMEIP")
def test_method_response_messages_with_burstSizeResponse_is_two(unicast_udp_fusion_sock, offer_service):
    '''
    Test Design
    -----------

    Sends requests for the AdjustBurstSize2 method call that is the Adjust method with the burstSizeResponse is 2 and waits for the correct responses (8213 bytes).
    Confirms that receive response back messages with six segments.
    In case of the burstSizeResponse is set to two (or more), messages are received with a separation time interval per the burstSizeResponse.

    Test Config
    -----------

    <BURST-SIZE-RESPONSE>2</BURST-SIZE-RESPONSE>

    <MAXIMUM-SEGMENT-LENGTH-RESPONSE>1392</MAXIMUM-SEGMENT-LENGTH-RESPONSE>

    <SEPARATION-TIME-RESPONSE>1.0</SEPARATION-TIME-RESPONSE>
    '''
    # Send Request for AdjustBurstSize2 Method Call
    send_method_call_message(unicast_udp_fusion_sock, settings.m_id_adjust_burstSize2, settings.c_id_adjust)

    # below six test_step are executed inside get_segmented_messages()
    test_step = 'Verify that 1st packet of six segments of method response back message is received immediately when the AdjustBurstSize2 method call occurs'
    test_step = 'Verify that 2nd packet of six segments of method response back message is received immediately when the AdjustBurstSize2 method call occurs'
    test_step = 'Verify that 3rd packet of six segments of method response back message is received at the expected intervals(1s) when the AdjustBurstSize2 method call occurs'
    test_step = 'Verify that 4th packet of six segments of method response back message is received immediately when the AdjustBurstSize2 method call occurs'
    test_step = 'Verify that 5th packet of six segments of method response back message is received at the expected intervals(1s) when the AdjustBurstSize2 method call occurs'
    test_step = 'Verify that 6th packet of six segments of method response back message is received immediately when the AdjustBurstSize2 method call occurs'
    # Confirms that receive response back messages with six segments.
    combine_message = get_segmented_messages(unicast_udp_fusion_sock, settings.TOTAL_SEGMENT_METHOD_ADJUST, settings.SEPARATION_TIME_RESPONSE, burst_size = 2)

    test_step = 'Verify that response back message that combines six segments is correct'
    verify_response_message(combine_message, settings.m_id_adjust_burstSize2, settings.c_id_adjust)
