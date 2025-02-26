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
    separation_time = 1
    error_margin = 0.1
    total_segment = 3

    TP_MSG_SIZE = 5242880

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
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s

class TestCommand(str, Enum):
    START_TEST           =              'S'
    SEND_METHODS_GETTER  =              '1'
    SEND_METHOD_ADJUST   =              '2'
    SEND_METHOD_SEGMENT  =              '3'
    SEND_METHOD_ADJUST_2 =              '4'
    FIND_SERVICE         =              '5'
    ADJUST_RESPONSE_OK   =              '6'
    RECEIVED_SERVICE     =              '7'
    EXIT                 =              'E'

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    assert control_channel.get_message(1, 5) == TestCommand.START_TEST
    print('Send Find Service command')
    control_channel.send_message(TestCommand.FIND_SERVICE)
    assert control_channel.get_message(1, 1) == TestCommand.FIND_SERVICE
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data, ttl = 700)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP, settings, sock = multicast_sd_sock, ttl = 700)
    # waiting for find service to find the proxy based on the offer above
    # timeout is too big because the constructor of the proxy contains Adjust method with 20971520 bytes length
    assert control_channel.get_message(1, 30) == TestCommand.RECEIVED_SERVICE

@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00533,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_requestresponse_update_rate(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses
    '''
    test_step = 'Receive Request message (UpdateRate Get)'
    control_channel.send_message(TestCommand.SEND_METHODS_GETTER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHODS_GETTER
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    

@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00181,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_rear_object_distance(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Receive Request message (RearObjectDistance Get)'
    m_id = 0x0bbe # RearObjectDistance Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None))
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, sock = unicast_udp_radar_sock)


@order(4)
@tests("SC_DSOMEIP_LIB,SWS_CM_10457__SOMEIP,PRS_SOMEIP_00720,TPS_MANI_03235__SOMEIP_00001")
def test_requestresponse_segment_method_call(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for Segment Method Call and sends the correct responses. Confirms that using TP depends on size.
    '''
    test_step = 'Receive Request message (Segment Method Call)'
    control_channel.send_message(TestCommand.SEND_METHOD_SEGMENT)
    assert control_channel.get_message(1, 3) == TestCommand.SEND_METHOD_SEGMENT
    m_id = 0x0fb4 # Segment Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request UDP message'
    if r is not None:
        threshold = 1367
        payload = bytearray([0x00, 0x00, 0x05, 0x5C, 0x00, 0x00, 0x00, 0x05, 0x57])
        for i in range(threshold):
            payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))

        test_step = 'Send Response UDP message back'
        payload = bytearray([0x00, 0x00, 0x05, 0x5C, 0x01, 0x00, 0x00, 0x05, 0x57])
        for i in range(threshold):
            payload.append(i % 0x100)

        data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0xa0, payload))
        utils.send_message(data, utils.protocol_type.TP_UDP, settings, unicast_udp_radar_sock)
    else:
        pytest.fail("Verify response failed due to missing or incomplete received UDP message")

    r = utils.get_message_raw(unicast_udp_radar_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Request TP message'
    if r is not None:
        threshold = 1375
        payload = bytearray([0x00, 0x00, 0x05, 0x64, 0x01, 0x00, 0x00, 0x05, 0x5F])
        for i in range(threshold):
            payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))

        test_step = 'Send Response TP message back'
        payload = bytearray([0x00, 0x00, 0x05, 0x64, 0x01, 0x00, 0x00, 0x05, 0x5F])
        for i in range(threshold):
            payload.append(i % 0x100)

        data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0xa0, payload))
        utils.send_message(data, utils.protocol_type.TP_UDP, settings, unicast_udp_radar_sock)
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")


@order(5)
@tests("SC_DSOMEIP_LIB,SWS_CM_10455__SOMEIP,TPS_MANI_03068")
def test_requestresponse_adjust2_method_call(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------
    Waits for requests for Adjust2 Method Call and sends the correct responses.
    Confirms that receive requested method messages with three segments every one seconds.
    '''
    test_step = 'Receive three segmentation of method request messages'
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST_2)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHOD_ADJUST_2
    # Combine segmented messages
    m_defrag = utils.Defragment()
    for i in range(settings.total_segment):
        data = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
        end = time.monotonic()
        m_defrag.defragment(data)
        if i > 0:
            print("Timing for separation time between segments : ", end - start) # After fix delete print 
            # Confirms that receive requested method messages with three segments every one seconds.
            # assert end - start > settings.separation_time - settings.error_margin   # This will be fixed in AZB #64841
            # assert end - start < settings.separation_time + settings.error_margin   # This will be fixed in AZB #64841
        start = end

    combine_message = m_defrag.full_tp_message

    test_step = 'Verify method request messages combined with three segments'
    m_id = 0x0fbe # Adjust2 Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00

    payload = bytearray([0x00, 0x00, 0x03, 0xf8,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x03, 0xe8])

    for i in range(1000):
        payload.append(i % 0x100)

    utils.verify_message(combine_message, utils.someip_msg_info(m_id, c_id, 0, 0x20, payload))

    first_payload_response = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", first_payload_response))
    utils.send_message(data, utils.protocol_type.UDP, settings, sock = unicast_udp_radar_sock)

@order(6)
@tests("SC_DSOMEIP_LIB, PRS_SOMEIP_00722,PRS_SOMEIP_00723,PRS_SOMEIP_00931,PRS_SOMEIP_00724,PRS_SOMEIP_00725,PRS_SOMEIP_00726,PRS_SOMEIP_00727,PRS_SOMEIP_00728,PRS_SOMEIP_00729,PRS_SOMEIP_00730,PRS_SOMEIP_00736,PRS_SOMEIP_00746,PRS_SOMEIP_00747,PRS_SOMEIP_00936,TPS_MANI_03235__SOMEIP_00001")
def test_requestresponse_adjust_method_call(unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for requests for Adjust Method Call and sends the correct responses. Use of long TP message.
    '''
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHOD_ADJUST
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    r = utils.get_message_raw(unicast_udp_radar_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Request TP message'
    if r is not None:
        payload = bytearray([0x00, 0x50, 0x00, 0x10,
                            0x10, 0x20, 0x30, 0x40,
                            0x11, 0x21, 0x31, 0x41,
                            0x12, 0x22, 0x32, 0x42,
                            0x00, 0x50, 0x00, 0x00])

        for i in range(settings.TP_MSG_SIZE):
            payload.append(i % 0x100)

        test_step = 'Verify Request TP message'
        print(test_step)
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))
        payload = bytearray([0x01]) + payload
        test_step = 'Send Response TP message back'
        print(test_step)
        data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0xa0, payload))
        utils.send_message(data, utils.protocol_type.TP_UDP, settings, sock = unicast_udp_radar_sock)
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")
    assert control_channel.get_message(1, 10) == TestCommand.ADJUST_RESPONSE_OK
    