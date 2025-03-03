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
import pytest
import time

# Common network settings for radar/fusion
import network_settings
import socket

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_RR_3TP_UDP_FF_client():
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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)


@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00732,PRS_SOMEIP_00733,PRS_SOMEIP_00735,TPS_MANI_03067,TPS_MANI_03068")
def test_requestresponse_adjust_method_call(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses. Use of 3 close to boudaries TP messages.
    TP segment payload maxsize is 1392 - 8 = 1384.
    '''
    test_step = 'Send Request for Adjust Method Call'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00

    #Send TP message to receive 1383 bytes response
    payload1 = bytearray([0x00, 0x00, 0x05, 0x5A,
                          0x10, 0x20, 0x30, 0x40,
                          0x11, 0x21, 0x31, 0x41,
                          0x12, 0x22, 0x32, 0x42,
                          0x00, 0x00, 0x05, 0x4A])

    for i in range(1354):
        payload1.append(0xFF)

    data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload1))
    utils.send_message(data1, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Receive Response back'
    r1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response TP message'
    if r1 is not None:
        payload_r1 = bytearray([0x01])
        payload_r1.extend(payload1)

        utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id-1, 0x80, payload_r1))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received UDP message")

    #Send TP message to receive 1384 bytes response
    payload2 = bytearray([0x00, 0x00, 0x05, 0x5B,
                          0x10, 0x20, 0x30, 0x40,
                          0x11, 0x21, 0x31, 0x41,
                          0x12, 0x22, 0x32, 0x42,
                          0x00, 0x00, 0x05, 0x4B])

    for i in range(1355):
        payload2.append(0xFF)

    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload2))
    utils.send_message(data2, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Receive Response back'
    r2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Verify Response TP message'
    if r2 is not None:
        payload_r2 = bytearray([0x01])
        payload_r2.extend(payload2)

        utils.verify_message(r2, utils.someip_msg_info(m_id, c_id, settings.session_id-1, 0x80, payload_r2))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received UDP message")

    #Send TP message to receive 1385 bytes response = TP message
    payload3 = bytearray([0x00, 0x00, 0x05, 0x5C,
                          0x10, 0x20, 0x30, 0x40,
                          0x11, 0x21, 0x31, 0x41,
                          0x12, 0x22, 0x32, 0x42,
                          0x00, 0x00, 0x05, 0x4C])

    for i in range(1356):
        payload3.append(0xFF)

    data3 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload3))
    utils.send_message(data3, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Receive Response back'
    r3 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message'
    if r3 is not None:
        payload_r3 = bytearray([0x01])
        payload_r3.extend(payload3)

        utils.verify_message(r3, utils.someip_msg_info(m_id, c_id, settings.session_id-1, 0xA0, payload_r3))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")

# NOT IMPLEMENTED! UNCOMMENT AFTER REQUIREMENT GETS IMPLEMENTED!
# @order(3)
# @tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00743")
# def test_requestresponse_adjust_method_call_v2(unicast_udp_fusion_sock):
#     '''
#     Test Design
#     -----------

#     Sends requests for Adjust Method Call and waits for the correct responses. Use TP message with size bigger
#     than max allowed. Should be truncated to max allowed buffer size.
#     '''
#     test_step = 'Send Request for Adjust Method Call'
#     m_id = 0x0fa0 # Adjust Method Call
#     # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
#     # See: WI #9896
#     c_id = 0xb00

#     #Send TP message to receive 91000 bytes response
#     payload1 = bytearray([0x00, 0x01, 0x63, 0x88,
#                           0x10, 0x20, 0x30, 0x40,
#                           0x11, 0x21, 0x31, 0x41,
#                           0x12, 0x22, 0x32, 0x42,
#                           0x00, 0x01, 0x63, 0x78])

#     for i in range(91000):
#         payload1.append(0xFF)

#     data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload1))
#     utils.send_message(data1, utils.protocol_type.TP_UDP, settings)

#     test_step = 'Receive Response back'
#     r1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
#     test_step = 'Verify Response TP message'
#     if r1 is not None:
#         payload_r1 = bytearray([0x01])
#         payload_r1.extend(payload1)

#         utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id-1, 0x80, payload_r1))
#     else:
#         pytest.fail("Verify response failed due to missing or incomplete received UDP message")

@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00754")
def test_requestresponse_adjust_method_call_v3(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses. Use TP message with fragment size 1391.
    Reassembly should be canceled and TP message request shoud be ignored.
    '''
    test_step = 'Send Request for Adjust Method Call. Use TP message with fragment size 1392.'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00

    #Send TP message with fragsize multiple of 16, should receive 15999 bytes response
    payload1 = bytearray([0x00, 0x00, 0x3E, 0x8F,
                          0x10, 0x20, 0x30, 0x40,
                          0x11, 0x21, 0x31, 0x41,
                          0x12, 0x22, 0x32, 0x42,
                          0x00, 0x00, 0x3E, 0x7F])

    for i in range(15999):
        payload1.append(0xFF)

    data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload1), fragsize = 1392)
    utils.send_message(data1, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Receive Response back'
    r1 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message'
    if r1 is not None:
        payload_r1 = bytearray([0x01])
        payload_r1.extend(payload1)

        utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id-1, 0xA0, payload_r1))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received UDP message")
    
    #Send same TP message but with fragsize not a multiple of 16.
    #Message should be discarded and should not receive a response.
    test_step = 'Send Request for Adjust Method Call. Use TP message with fragment size 1391.'

    data2 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload1), fragsize = 1391)
    utils.send_message(data2, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Receive Response back'
    r2 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message'
    if r2 is not None:
        utils.verify_message(r2, utils.someip_msg_info(m_id, c_id, settings.session_id-1, 0xA0, payload_r1))
        pytest.fail("Verify response failed, should not receive a response!")        
    
    #Send again TP message with fragsize multiple of 16, to receive 15999 bytes response
    test_step = 'Send Request for Adjust Method Call. Use TP message with fragment size 1392.'

    data3 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload1), fragsize = 1392)
    utils.send_message(data3, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)

    test_step = 'Receive Response back'
    r3 = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    test_step = 'Verify Response TP message'
    if r3 is not None:
        utils.verify_message(r3, utils.someip_msg_info(m_id, c_id, settings.session_id-1, 0xA0, payload_r1))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received UDP message")

@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00749")
def test_requestresponse_adjust_method_call_v4(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends requests for Adjust Method Call and waits for the correct responses. Use of long TP message.
    '''
    test_step = 'Send Request for Adjust Method Call. Use incomplete TP message.'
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
        payload.append(0xFF)

    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))

    #send all TP segments but one, message is incomplete, should be discarded
    nr_of_frags = 0
    for frag in data:
        if nr_of_frags != 3:
            utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    settings.session_id += 1

    test_step = 'Receive Response back'
    r = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    if r is not None:
        pytest.fail("Verify response failed, should not receive a response!")

    #check if normal usecase works, send all segments and receive response
    test_step = 'Send Request for Adjust Method Call. Use complete TP message.'

    data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, 0x20, payload))
    for frag in data1:
            utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)

    settings.session_id += 1

    test_step = 'Receive Response back'
    r = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.TP_UDP)
    if r is not None:
        payload_r = bytearray([0x01])
        payload_r.extend(payload)

        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0xa0, payload_r))
    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")