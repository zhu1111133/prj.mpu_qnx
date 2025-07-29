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
from scapy.fields import RawVal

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
class someip_dynamic_RR_UDP_server():
    pass

class settings:
    """
    Settings class.
    """
    # def __init__(self) -> None:

    """
    Setup sd socket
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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00350,PRS_SOMEIPSD_00261,PRS_SOMEIPSD_00845,PRS_SOMEIPSD_00435,PRS_SOMEIP_00031")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data, major_ver = 3, minor_ver = 2)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, 80, major_ver = 3, minor_ver = 2)
    test_step = "Listen on socket 2 seconds to check is other find comes. It should come in repetition phase at time : 0,4 and 0,8"
    try:
        while True:
            utils.get_sd(multicast_sd_sock, 2)
    except socket.timeout:
        print("No more SD messages")

@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00533,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00920,PRS_SOMEIP_00943")
def test_requestresponse_update_rate(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses
    '''
    test_step = 'Receive Request message (UpdateRate Get)'
    m_id = 0x0bb9 # UpdateRate Field Get
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None), iface_ver = 3)
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    

@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00181")
def test_requestresponse_rear_object_distance(unicast_udp_radar_sock):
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
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None), iface_ver = 3)
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00928")
def test_requestresponse_adjust_method_call(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for request for Adjust Method Call, send response twice and then wait again for request for Adjust Method Call to confirm the last response was discarded.
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    payload2 = payload
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), iface_ver = 3)
    first_payload_response = bytearray([0x01]) + payload
    test_step = 'Send Response message back with correct payload'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", first_payload_response), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    wrong_payload_response = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x33, 0x43,
                        0x00, 0x00, 0x00, 0x00])
    wrong_payload_response = bytearray([0x01]) + wrong_payload_response
    test_step = 'Send Response without Request with different payload'
    data1 = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", wrong_payload_response), iface_ver = 3)
    utils.send_message(data1, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    settings.session_id -= 1

    test_step = 'Receive Request message again (Adjust Method Call)'
    r1 = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), iface_ver = 3)
    second_payload_response = bytearray([0x01]) + payload
    test_step = 'Send Response message back with correct payload'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", second_payload_response), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    test_step = 'Verify if payload is correct'
    r1 = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload2), iface_ver = 3)
    test_step = 'Verify if the payload of this request is the last received response'
    assert payload2 == payload
    third_payload_response = bytearray([0x01]) + payload2
    test_step = 'Send Response message back with correct payload'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", third_payload_response), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    
@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00924")
def test_request_no_return_fire_and_forget(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for requests for FireAndForget 
    '''
    test_step = 'Receive Request-no-return message (FireAndForget Method Call)'
    m_id = 0x0c12 #  FireAndForget Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x01, payload), iface_ver = 3)



@order(6)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00539")
def test_send_response_with_error_return_code_expect_no_message_error(unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Waits for request for Adjust Method Call send response with error return code and expect no message error
    '''
    test_step = 'Receive Request message (Adjust Method Call)'
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])

    settings.session_id=settings.session_id+1

    list_of_retcodes = ["E_NOT_OK","E_UNKNOWN_SERVICE","E_UNKNOWN_METHOD","E_NOT_READY","E_NOT_REACHABLE","E_TIMEOUT","E_WRONG_PROTOCOL_VERSION","E_WRONG_INTERFACE_VERSION","E_MALFORMED_MESSAGE","E_WRONG_MESSAGE_TYPE"]
    for retcode in list_of_retcodes:
        r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
        test_step = 'Verify Request message'
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id,  settings.session_id, 0x00, payload), iface_ver = 3)
        test_step = 'Send Response with error return code'
        response_payload = bytearray([0x01]) + payload
        data = utils.create_message(utils.someip_msg_info(m_id, c_id,  settings.session_id, "RESPONSE", response_payload), retcode, iface_ver = 3)
        utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
        test_step = 'Expect no Response back'
        with pytest.raises(socket.timeout):
            r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 1)


    E2E_error_codes = {'E_E2E_REPEATED': RawVal(b'\x0b'), 'E_E2E_WRONG_SEQUENCE': RawVal(b'\x0c'), 'E_E2E': RawVal(b'\x0d'), 'E_E2E_NOT_AVAILABLE': RawVal(b'\x0e'), 'E_E2E_NO_NEW_DATA': RawVal(b'\x0f')}
    for  E2E_error_code in E2E_error_codes:
        r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
        test_step = 'Verify Request message'
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id,  settings.session_id, 0x00, payload), iface_ver = 3)
        test_step = 'Send Response with error return code'
        response_payload = bytearray([0x01]) + payload
        data = utils.create_message(utils.someip_msg_info(m_id, c_id,  settings.session_id, "RESPONSE", response_payload), E2E_error_codes[E2E_error_code], iface_ver = 3)
        utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
        test_step = 'Expect no Response back'
        with pytest.raises(socket.timeout):
            r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 1)

    RESERVED_error_codes = [0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f]
    for RESERVED_error_code in RESERVED_error_codes:
        r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
        test_step = 'Verify Request message'
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id,  settings.session_id, 0x00, payload), iface_ver = 3)
        test_step = 'Send Response with error return code'
        response_payload = bytearray([0x01]) + payload
        data = utils.create_message(utils.someip_msg_info(m_id, c_id,  settings.session_id, "RESPONSE", response_payload), RESERVED_error_code, iface_ver = 3)
        utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
        test_step = 'Expect no Response back'
        with pytest.raises(socket.timeout):
            r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 1)
