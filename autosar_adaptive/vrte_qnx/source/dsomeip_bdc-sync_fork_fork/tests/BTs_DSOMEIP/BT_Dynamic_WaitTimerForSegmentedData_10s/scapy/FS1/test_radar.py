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
import time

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
class someip_dynamic_RR_TP_UDP_FF_client():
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


class TestCommand(str, Enum):
    START                      = 'S'
    SEND_UPDATE_RATE           = '1'
    SEND_REAR_OBJECT_DISTANCE  = '2'
    SEND_OFFER                 = '3'
    EXIT                       = 'E'

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_fusion_sock", scope="module")
def fixture_unicast_udp_fusion_sock():
    sock = sockets.udp_socket_class(network_settings.udp_fusion_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31337)
    assert s.get_message(1, 1) == TestCommand.START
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
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    yield

#------------------------------------------------------------------------------
#                                 Common function
#------------------------------------------------------------------------------

def make_payload():
    """
    Make payload data.
    """

    payload = bytearray([0x00, 0x00, 0x40, 0x10,
                         0x10, 0x20, 0x30, 0x40,
                         0x11, 0x21, 0x31, 0x41,
                         0x12, 0x22, 0x32, 0x42,
                         0x00, 0x00, 0x40, 0x00])

    for i in range(16384):
        payload.append(0x00)

    return payload

def make_response_payload(need_extra_data = True):
    """
    Make response payload data.
    When need_extra_data is False, no additional data is required due to response data is not checked.
    """

    r_payload = bytearray([0x01,0x00, 0x01, 0x40, 0x10,
                                0x10, 0x20, 0x30, 0x40,
                                0x11, 0x21, 0x31, 0x41,
                                0x12, 0x22, 0x32, 0x42,
                                0x00, 0x01, 0x40, 0x00])

    if (need_extra_data):
        for i in range(16384):
            r_payload.append(0x00)
        for i in range(65536):
            r_payload.append(i % 0x100)

    return r_payload

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_adjust_method_call(unicast_udp_fusion_sock, offer_service):
    '''
    Test Design
    -----------

    Send Request TP message for the Adjust method call with less than 10 seconds of delay between consecutive fragments and wait for the correct Response TP message (81941 bytes).
    Confirm received response back messages with 59 segments due to the maximum segment length is default value (1392 bytes).

    Test Config
    -----------

    <ADMIN-DATA>
      <SDGS>
        <SDG GID="DSOMEIP-CONFIG">
          <SD GID="wait_timer_for_segmented_data">10000</SD>
        </SDG>
      </SDGS>
    </ADMIN-DATA>

    <MAXIMUM-SEGMENT-LENGTH-RESPONSE> is not config
    '''
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = make_payload()

    test_step = 'Verify all segments are received after sending Request TP message with less than 10 seconds of delay between consecutive fragments'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))

    session_ID = settings.session_id
    #send complete TP message request and read the response
    nr_of_frags = 0
    for frag in data:
        if nr_of_frags == 3:
            print('\nwaiting for timeout by sleeping 8 seconds')
            time.sleep(8)
        utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    settings.session_id += 1
    r = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)

    test_step = 'Verify the received payload matches expected value'
    r_payload = make_response_payload()

    if r is not None:
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, r_payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_adjust_method_call_timeout_with_11s_delay(unicast_udp_fusion_sock, offer_service):
    '''
    Test Design
    -----------

    Send Request TP message for the Adjust method call with longer than 10 seconds of delay between consecutive fragments and confirm the no Response TP message.
    After timeout, send Request TP message for the Adjust method call without delay between consecutive fragments and wait for the correct Response TP message (81941 bytes).
    Confirm received response back messages with 59 segments due to the maximum segment length is default value (1392 bytes).

    Test Config
    -----------

    <ADMIN-DATA>
      <SDGS>
        <SDG GID="DSOMEIP-CONFIG">
          <SD GID="wait_timer_for_segmented_data">10000</SD>
        </SDG>
      </SDGS>
    </ADMIN-DATA>

    <MAXIMUM-SEGMENT-LENGTH-RESPONSE> is not config
    '''
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = make_payload()

    test_step = 'Verify full segments are not received after sending Request TP message with longer than 10 seconds of delay between consecutive fragments'
    data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))

    session_ID = settings.session_id
    #set a timeout between sending 2 consecutive TP fragments
    nr_of_frags = 0
    for frag in data1:
        if nr_of_frags == 3:
            print('\nwaiting for timeout by sleeping 11 seconds')
            time.sleep(11)
        utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    settings.session_id += 1
    r1 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)

    r_payload1 = make_response_payload(False)

    if r1 is not None:
       utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, r_payload1))
       pytest.fail("Verify response failed, should not receive a response back!")

    test_step = 'Verify all segments are received after sending Request TP message without delay between consecutive fragments'
    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))

    session_ID = settings.session_id
    #send complete TP message request and read the response
    nr_of_frags = 0
    for frag in data2:
        utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    settings.session_id += 1
    r2 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)

    test_step = 'Verify the received payload matches expected value'
    r_payload2 = make_response_payload()

    if r2 is not None:
        utils.verify_message(r2, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, r_payload2))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")


@order(3)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_adjust_method_call_timeout_with_use_same_timeout(unicast_udp_fusion_sock, offer_service):
    '''
    Test Design
    -----------

    Send 2 Request TP messages for the Adjust method call using different message id with longer than 10 seconds of delay between consecutive fragments
    to check all SOME/IP-TP messages for the same ECU use the same SOME/IP-TP segment receive timeout period.
    And confirm the no Response TP message.

    Test Config
    -----------

    <ADMIN-DATA>
      <SDGS>
        <SDG GID="DSOMEIP-CONFIG">
          <SD GID="wait_timer_for_segmented_data">10000</SD>
        </SDG>
      </SDGS>
    </ADMIN-DATA>

    <MAXIMUM-SEGMENT-LENGTH-RESPONSE> is not config
    '''
    m_id_1 = 0x0fa0 # Adjust Method Call #1
    m_id_2 = 0x0fa2 # Adjust Method Call #2

    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = make_payload()

    test_step = 'Verify full segments are not received after sending Request TP message using message id #1 with longer than 10 seconds of delay between consecutive fragments'
    data1 = utils.create_message(utils.someip_msg_info(m_id_1, c_id, settings.session_id, 0x20, payload))

    session_ID = settings.session_id
    #set a timeout between sending 2 consecutive TP fragments
    nr_of_frags = 0
    for frag in data1:
        if nr_of_frags == 3:
            print('\nwaiting for timeout by sleeping 11 seconds')
            time.sleep(11)
        utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    test_step = 'Verify full segments are not received after sending Request TP message using message id #2 with longer than 10 seconds of delay between consecutive fragments'
    data2 = utils.create_message(utils.someip_msg_info(m_id_2, c_id, settings.session_id, 0x20, payload))

    session_ID = settings.session_id
    #set a timeout between sending 2 consecutive TP fragments
    nr_of_frags = 0
    for frag in data2:
        if nr_of_frags == 3:
            print('\nwaiting for timeout by sleeping 11 seconds')
            time.sleep(11)
        utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    r1 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    r2 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)

    r_payload = make_response_payload(False)

    if r1 is None and r2 is None:
        print("Verify response success due to no response.")
    else:
        utils.verify_message(r1, utils.someip_msg_info(m_id_1, c_id, settings.session_id, 0xa0, r_payload))
        utils.verify_message(r2, utils.someip_msg_info(m_id_2, c_id, settings.session_id, 0xa0, r_payload))
        pytest.fail("Verify response failed, should not receive a response back!")
