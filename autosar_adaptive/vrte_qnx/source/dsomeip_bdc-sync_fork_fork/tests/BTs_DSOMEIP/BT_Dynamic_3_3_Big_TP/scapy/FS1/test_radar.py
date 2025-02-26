# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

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
    separation_time = 4
    error_margin = 0.5
    total_segment = 3


    TP_MSG_SIZE = 20971520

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

class TestCommand(str, Enum):
    SEND_OFFER               = '0'
    SEND_UPDATE_RATE         = '1'
    SEND_REAR_OBJECT         = '2'
    SEND_BRAKE_EVENT         = '3'
    EXIT                     = 'E'

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock, unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)
    assert control_channel.get_message(1, 3) == TestCommand.SEND_OFFER


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_requestresponse_update_rate(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses.
    '''
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    test_step = 'Send Request for UpdateRate Get'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11, 0x22, 0x33])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))
    assert control_channel.get_message(1, 3) == TestCommand.SEND_UPDATE_RATE


@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00181,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_rear_object_distance(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for RearObjectDistance Field Get and waits for the correct responses.
    '''
    control_channel.send_message(TestCommand.SEND_REAR_OBJECT)
    test_step = 'Send Request for RearObjectDistance Get'
    m_id = 0x0bbe # RearObjectDistance Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 1 = 0x0b 0x01)
    # See: WI #9896
    c_id = 0xb01
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x11])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))
    assert control_channel.get_message(1, 2) == TestCommand.SEND_REAR_OBJECT


@order(4)
@tests("SC_DSOMEIP_LIB,SWS_CM_10457__SOMEIP,PRS_SOMEIP_00720,TPS_MANI_03235__SOMEIP_00001")
def test_requestresponse_segment_method_call(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Sends requests for Segment Method Call and waits for the correct responses. Confirms that using TP depends on size.
    '''

    test_step = 'Send Request for Segment Method Call'
    m_id = 0x0fb4 # Segment Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896

    # No Segmentation
    c_id = 0xb00
    payload = bytearray([0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response UDP message'
    if r is not None:
        payload = bytearray([0x00, 0x00, 0x05, 0x5C, 0x01, 0x00, 0x00, 0x05, 0x57])

        for i in range(1367):
            payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received UDP message")

    # Segmentation
    payload = bytearray([0x00, 0x00, 0x00, 0x08, 0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message'
    if r is not None:
        payload = bytearray([0x00, 0x00, 0x05, 0x64, 0x01, 0x00, 0x00, 0x05, 0x5F])

        for i in range(1375):
            payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")


@order(5)
@tests("SC_DSOMEIP_LIB,SWS_CM_10454__SOMEIP,TPS_MANI_03067")
def test_notify_segmentation_event(unicast_udp_fusion_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------
    Client calling Fire and Forget triggers server sends events.
    Confirms that receive event messages with three segments every four seconds.
    '''

    test_step = 'Send Subscribe eventgroup 0x01'
    utils.send_subscribe(0x01, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)
    test_step = 'Receive Subscribe Ack eventgroup 0x01'
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    test_step = 'Verify Subscribe Ack eventgroup 0x01'
    utils.verify_subscribeAck(data, 0x01, settings)

    test_step = 'Receive three segmentation of event messages'
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    # Combine segmented messages
    m_defrag = utils.Defragment()
    for i in range(settings.total_segment):
        data = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, timeout = 5)
        end = time.monotonic()
        m_defrag.defragment(data)
        if i > 0:
            # Confirms that receive event messages with three segments every four seconds.
            assert end - start > settings.separation_time - settings.error_margin
            assert end - start < settings.separation_time + settings.error_margin
        start = end

    combine_message = m_defrag.full_tp_message

    test_step = 'Verify event messages combined with three segments'
    m_id = 0x0001 # brake Event Id
    c_id = 0x0000

    payload = bytearray([0x00, 0x00, 0x03, 0xed, 0x01, 0x00, 0x00, 0x03, 0xE8])

    for i in range(1000):
        payload.append(i % 0x100)

    utils.verify_message(combine_message, utils.someip_msg_info(m_id, c_id, 0, 0x22, payload))

    assert control_channel.get_message(1, 2) == TestCommand.SEND_BRAKE_EVENT


@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00722,PRS_SOMEIP_00723,PRS_SOMEIP_00931,PRS_SOMEIP_00724,PRS_SOMEIP_00725,PRS_SOMEIP_00726,PRS_SOMEIP_00727,PRS_SOMEIP_00728,PRS_SOMEIP_00729,PRS_SOMEIP_00730,PRS_SOMEIP_00736,PRS_SOMEIP_00746,PRS_SOMEIP_00747,PRS_SOMEIP_00936,TPS_MANI_03235__SOMEIP_00001")
def test_requestresponse_adjust_method_call(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses. Use of long TP message.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x00,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x00,0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, sock= unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP, timeout = 30)
    test_step = 'Verify Response TP message'
    if r is not None:
        payload = bytearray([0x01, 0x01, 0x40, 0x00, 0x10,
                            0x10, 0x20, 0x30, 0x40,
                            0x11, 0x21, 0x31, 0x41,
                            0x12, 0x22, 0x32, 0x42,
                            0x01, 0x40, 0x00, 0x00])

        for i in range(settings.TP_MSG_SIZE):
            payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")

