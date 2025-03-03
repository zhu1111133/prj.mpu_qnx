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
    test_step = 'Receive Offer Service'
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00038,PRS_SOMEIP_00042,PRS_SOMEIP_00704,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_requestresponse_update_rate(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses.
    '''
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UPDATE_RATE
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


@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00181,TPS_MANI_03057__SOMEIP_00001")
def test_requestresponse_rear_object_distance(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends requests for RearObjectDistance Field Get and waits for the correct responses.
    '''
    control_channel.send_message(TestCommand.SEND_REAR_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_REAR_OBJECT_DISTANCE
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


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00722,PRS_SOMEIP_00723,PRS_SOMEIP_00931,PRS_SOMEIP_00724,PRS_SOMEIP_00725,PRS_SOMEIP_00726,PRS_SOMEIP_00727,PRS_SOMEIP_00728,PRS_SOMEIP_00729,PRS_SOMEIP_00730,PRS_SOMEIP_00736,PRS_SOMEIP_00746,PRS_SOMEIP_00747,PRS_SOMEIP_00367,PRS_SOMEIP_00731,PRS_SOMEIP_00734,PRS_SOMEIP_00738,PRS_SOMEIP_00745,PRS_SOMEIP_00721,PRS_SOMEIP_00727,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03067,TPS_MANI_03068")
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
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message'
    if r is not None:
        payload = bytearray([0x01, 0x00, 0x01, 0x00, 0x10,
                            0x10, 0x20, 0x30, 0x40,
                            0x11, 0x21, 0x31, 0x41,
                            0x12, 0x22, 0x32, 0x42,
                            0x00, 0x01, 0x00, 0x00])

        for i in range(65536):
            payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")

    
@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00751")
def test_requestresponse_adjust_method_different_messageId(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses. Use of long TP message.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id_1 = 0x0fa1 # Adjust Method Call
    m_id_2 = 0x0fa2
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload1 = bytearray([0x00,0x00,0x40,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x40,0x00])

    for i in range(16384):
        payload1.append(0x00)

    data1 = utils.create_message(utils.someip_msg_info(m_id_1, c_id, settings.session_id, 0x20, payload1))

    session_ID = settings.session_id
    #send only first 3 TP fragments of first message
    nr_of_frags = 0
    for frag in data1:
        if nr_of_frags >= 3:
            break
        utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    #send complete second TP message
    payload2 = bytearray([0x00,0x00,0x40,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x40,0x00])

    for i in range(16384):
        payload2.append(0x01)

    data2 = utils.create_message(utils.someip_msg_info(m_id_2, c_id, settings.session_id, 0x20, payload2))
    utils.send_message(data2, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    settings.session_id = session_ID
    nr_of_frags = 0
    for frag in data1:
        if nr_of_frags >= 3:
            utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    test_step = 'Receive Response back'
    r1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    r2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response TP message'
    if r1 is not None and r2 is not None:
        payload = bytearray([0x01])
        utils.verify_message(r1, utils.someip_msg_info(m_id_2, c_id, settings.session_id, 0x80, payload))
        utils.verify_message(r2, utils.someip_msg_info(m_id_1, c_id, settings.session_id, 0x80, payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")


@order(6)
@tests("SC_DSOMEIP_LIB")
def test_requestresponse_adjust_method_call_timeout(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses. Use of long TP message.
    '''
    test_step = 'Send Request for Adjust Method Call - TP message'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00,0x00,0x40,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x40,0x00])

    for i in range(16384):
        payload.append(0x00)

    data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))

    session_ID = settings.session_id
    #send complete TP message request and read the response
    nr_of_frags = 0
    for frag in data1:
        utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    settings.session_id += 1
    test_step = 'Receive Response back'
    r1 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message'
    r_payload = bytearray([0x01,0x00,0x01,0x40,0x10,
                                0x10,0x20,0x30,0x40,
                                0x11,0x21,0x31,0x41,
                                0x12,0x22,0x32,0x42,
                                0x00,0x01,0x40,0x00])
    for i in range(16384):
        r_payload.append(0x00)
    for i in range(65536):
        r_payload.append(i % 0x100)

    if r1 is not None:
        utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, r_payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")

    test_step = 'Send Request TP message with longer tha 180s timeout between consecutive fragments'
    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))

    session_ID = settings.session_id
    #set a timeout between sending 2 consecutive TP fragments
    nr_of_frags = 0
    for frag in data2:
        if nr_of_frags == 3:
            time.sleep(181)
        utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    settings.session_id += 1
    test_step = 'Receive Response back'
    r2 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message'
    if r2 is not None:
        utils.verify_message(r2, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, r_payload))
        pytest.fail("Verify response failed, should not receive a response back!")


@order(7)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00742")
def test_requestresponse_adjust_method_call_v2(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends two requests for Adjust Method Call and waits for the correct responses. Use of long TP message.
    The second request is sent before sending the first request is done, and waits for a response for the
    second request but not for the first request.
    '''
    test_step = 'Send only first 3 TP fragments of the first request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload1 = bytearray([0x00,0x00,0x40,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x40,0x00])

    for i in range(16384):
        payload1.append(0x00)

    data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload1))

    session_ID = settings.session_id
    #send only first 3 TP fragments of first message
    nr_of_frags = 0
    for frag in data1:
        if nr_of_frags >= 3:
            break
        utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    settings.session_id += 1

    test_step = 'Send all TP fragments of the second request for Adjust Method Call'
    #send complete second TP message
    payload2 = bytearray([0x00,0x00,0x40,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x40,0x00])

    for i in range(16384):
        payload2.append(0xFF)

    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload2))
    utils.send_message(data2, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Send remaining TP fragments of the first request'
    session_ID2 = settings.session_id
    settings.session_id = session_ID
    nr_of_frags = 0
    for frag in data1:
        if nr_of_frags >= 3:
            utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    settings.session_id = session_ID2
    test_step = 'Receive Response back of the second request'
    r = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message of the second request'
    if r is not None:
        payload = bytearray([0x01, 0x00, 0x01, 0x40, 0x10,
                            0x10, 0x20, 0x30, 0x40,
                            0x11, 0x21, 0x31, 0x41,
                            0x12, 0x22, 0x32, 0x42,
                            0x00, 0x01, 0x40, 0x00])

        for i in range(16384):
            payload.append(0xFF)
        for i in range(65536):
            payload.append(i % 0x100)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, payload))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")
