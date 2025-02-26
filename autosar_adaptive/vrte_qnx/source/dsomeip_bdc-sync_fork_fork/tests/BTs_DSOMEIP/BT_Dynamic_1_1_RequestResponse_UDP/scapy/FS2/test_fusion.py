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
from enum import Enum

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_RR_UDP_server():
    pass

class TestCommand(str, Enum):
    START = 'S'
    FIND_SERVICE = '1'
    RECEIVED_SERVICE = '2'
    CALL_GETTER = '3'
    CALL_ADJUST = '4'
    CALL_FIRE_AND_FORGET = '5'
    ADJUST_RECEIVED_CORRECTLY = '6'
    UPDATE_RATE_RECEIVED_CORRECTLY = '7'
    REAR_OBJECT_RECEIVED_CORRECTLY = '8'
    SEND_TWO_METHODS = '9'
    EXIT = 'E'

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

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_invalid_udp_radar_sock", scope="module")
def fixture_unicast_invalid_udp_radar_sock():
    invalid_udp_radar_address = (network_settings.RADAR_IP, 33666)
    sock = sockets.udp_socket_class(invalid_udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_radar_sock1", scope="module")
def fixture_unicast_udp_radar_sock1():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address1)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

def send_offerservice(protocol, settings, sock, ttl = 30, type = 0x01, session_id = None, major_ver = 1, minor_ver = 0, srv_id = 0xffff, inst_id=0x0013):
    """
    Send OfferService.
    """

    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = srv_id
    sip.method_id = 0x8100
    sip.client_id = 0x0
    if session_id != None :
        sip.session_id = session_id
        session_id +=1
    if 'sd_session_id' in dir(settings):
        settings.sd_session_id += 1
        sip.session_id = settings.sd_session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_Service()
    ea.type = type
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = 0x0063
    ea.inst_id = inst_id
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.minor_ver = minor_ver

    sd = SD()

    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.RADAR_IP
    oa.l4_proto = 17    #UDP
    oa.port = network_settings.UDP_RADAR_PORT1
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    offer = sip/sd

    print('\nSending offer service...')
    message = bytes(offer)
    sock.sendto(message,(network_settings.MULTICAST_GROUP,network_settings.SD_PORT))
    if session_id != None :
        return session_id

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00350,PRS_SOMEIPSD_00261,PRS_SOMEIPSD_00845,PRS_SOMEIP_00031,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    assert control_channel.get_message(1, 5) == TestCommand.START
    print('Send Find Service command')
    control_channel.send_message(TestCommand.FIND_SERVICE)
    assert control_channel.get_message(1, 1) == TestCommand.FIND_SERVICE
    test_step = 'Receive multicast message (Find Service)'
    print(test_step)
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data, major_ver = 3, minor_ver = 2)
    test_step = 'Send Offer Service'
    print(test_step)
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, 80, major_ver = 3, minor_ver = 2)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_SERVICE
    test_step = "Peek the socket socket 2 seconds to check is other find comes. It should come in repetition phase at time : 0,4 and 0,8"
    try:
        while True:
            utils.get_sd(multicast_sd_sock, 1)
    except socket.timeout:
        print("No more SD messages")

@order(2)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00533,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00920,PRS_SOMEIP_00943,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001")
def test_requestresponse_update_rate(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for UpdateRate Field Get and sends the correct responses
    '''
    control_channel.send_message(TestCommand.CALL_GETTER)
    assert control_channel.get_message(1, 1) == TestCommand.CALL_GETTER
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
    assert control_channel.get_message(1, 1) == TestCommand.UPDATE_RATE_RECEIVED_CORRECTLY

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
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, None), iface_ver = 3)
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.REAR_OBJECT_RECEIVED_CORRECTLY


@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00928,PRS_SOMEIPSD_00361")
def test_requestresponse_adjust_method_call(unicast_udp_radar_sock, unicast_invalid_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for request for Adjust Method Call, send response twice and then wait again for request for Adjust Method Call to confirm the last response was discarded.
    Send response from invalid port and expect not to process it.
    '''
    control_channel.send_message(TestCommand.CALL_ADJUST)
    assert control_channel.get_message(1, 1) == TestCommand.CALL_ADJUST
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
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), iface_ver = 3)
    first_payload_response = bytearray([0x01]) + payload
    test_step = 'Send Response message back with correct payload'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", first_payload_response), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.ADJUST_RECEIVED_CORRECTLY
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
    with pytest.raises(socket.timeout):
        control_channel.get_message(1, 0.1)

    control_channel.send_message(TestCommand.CALL_ADJUST)
    assert control_channel.get_message(1, 1) == TestCommand.CALL_ADJUST
    test_step = 'Receive Request message again (Adjust Method Call)'
    r1 = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), iface_ver = 3)

    second_payload_response = bytearray([0x01]) + payload
    test_step = 'Send Response message back with correct payload'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", second_payload_response), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.ADJUST_RECEIVED_CORRECTLY

    control_channel.send_message(TestCommand.CALL_ADJUST)
    assert control_channel.get_message(1, 1) == TestCommand.CALL_ADJUST
    test_step = 'Receive Request message again (Adjust Method Call)'
    r1 = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    utils.verify_message(r1, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), iface_ver = 3)

    second_payload_response = bytearray([0x01]) + payload
    test_step = 'Send Response message back from invalid address'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", second_payload_response), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_invalid_udp_radar_sock)
    # revert session ID as it was incremented in the send_message function
    settings.session_id -= 1
    with pytest.raises(socket.timeout):
        control_channel.get_message(1, 0.1)

    test_step = 'Send Response message back from correct address'
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.ADJUST_RECEIVED_CORRECTLY


@order(5)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00924,TPS_MANI_03042__SOMEIP_00001")
def test_request_no_return_fire_and_forget(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for FireAndForget 
    '''
    control_channel.send_message(TestCommand.CALL_FIRE_AND_FORGET)
    assert control_channel.get_message(1, 1) == TestCommand.CALL_FIRE_AND_FORGET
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
def test_send_response_with_error_return_code_expect_no_message_error(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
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
        control_channel.send_message(TestCommand.CALL_ADJUST)
        assert control_channel.get_message(1, 1) == TestCommand.CALL_ADJUST
        r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
        test_step = 'Verify Request message'
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id,  settings.session_id, 0x00, payload), iface_ver = 3)
        test_step = 'Send Response with error return code'
        response_payload = bytearray([0x01]) + payload
        data = utils.create_message(utils.someip_msg_info(m_id, c_id,  settings.session_id, "RESPONSE", response_payload), retcode, iface_ver = 3)
        utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
        test_step = 'Expect no Response back'
        with pytest.raises(socket.timeout):
            r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 0.1)

    E2E_error_codes = {'E_E2E_REPEATED': RawVal(b'\x0b'), 'E_E2E_WRONG_SEQUENCE': RawVal(b'\x0c'), 'E_E2E': RawVal(b'\x0d'), 'E_E2E_NOT_AVAILABLE': RawVal(b'\x0e'), 'E_E2E_NO_NEW_DATA': RawVal(b'\x0f')}
    for E2E_error_code in E2E_error_codes:
        control_channel.send_message(TestCommand.CALL_ADJUST)
        assert control_channel.get_message(1, 1) == TestCommand.CALL_ADJUST
        r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
        test_step = 'Verify Request message'
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id,  settings.session_id, 0x00, payload), iface_ver = 3)
        test_step = 'Send Response with error return code'
        response_payload = bytearray([0x01]) + payload
        data = utils.create_message(utils.someip_msg_info(m_id, c_id,  settings.session_id, "RESPONSE", response_payload), E2E_error_codes[E2E_error_code], iface_ver = 3)
        utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
        test_step = 'Expect no Response back'
        with pytest.raises(socket.timeout):
            r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 0.1)

    RESERVED_error_codes = [0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f]
    for RESERVED_error_code in RESERVED_error_codes:
        control_channel.send_message(TestCommand.CALL_ADJUST)
        assert control_channel.get_message(1, 1) == TestCommand.CALL_ADJUST
        r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
        test_step = 'Verify Request message'
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id,  settings.session_id, 0x00, payload), iface_ver = 3)
        test_step = 'Send Response with error return code'
        response_payload = bytearray([0x01]) + payload
        data = utils.create_message(utils.someip_msg_info(m_id, c_id,  settings.session_id, "RESPONSE", response_payload), RESERVED_error_code, iface_ver = 3)
        utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
        test_step = 'Expect no Response back'
        with pytest.raises(socket.timeout):
            r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 0.1)


@order(7)
@tests("SC_DSOMEIP_LIB,CUSTOM_PARAM_SOMEIP_00001")
def test_send_two_method_calls_concurrently(multicast_sd_sock, unicast_udp_radar_sock, unicast_udp_radar_sock1, control_channel: serv_sock_utils.ServSock):
    test_step = "Send offer for service_id 0x63 instance_id 0x14"
    send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, 80, session_id = 2, major_ver = 3, minor_ver = 2, inst_id=20)
    test_step = "Ask fusion to start SEND_TWO_METHODS case"
    control_channel.send_message(TestCommand.SEND_TWO_METHODS)

    # method_response_timeout configured as 3s using
    # <MACHINE-DESIGN>
    #   <SHORT-NAME>MachineDesign_MA2</SHORT-NAME>
    #   <ADMIN-DATA>
    #     <SDGS>
    #       <SDG GID="DSOMEIP-CONFIG">
    #         <SD GID="method_response_timeout">3</SD>
    #       </SDG>
    #     </SDGS>
    #   </ADMIN-DATA>
    METHOD_RESPONSE_TIMEOUT = 3

    test_step = "Get method request from fusion c_id = 0xb01 for service_id 0x63 instance_id 0x14"
    # To this request we won't respond, it should expire.
    utils.get_message(unicast_udp_radar_sock1, utils.protocol_type.UDP, 1)
    DELAY_BETWEEN_METHODS = 1
    time.sleep(DELAY_BETWEEN_METHODS) # delay ensured by sleep on C++ side

    test_step = "Get method request from fusion c_id = 0xb00 for service_id 0x63 instance_id 0x13"
    # To this request we will respond within timeout, it should not expire.
    utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 1)
    # Wait for first request to expire.
    SAFETY_MARGIN = 0.2 # to ensure that the someip timer to detected expiration

    test_step = "Wait for first method request to expire"
    time.sleep(METHOD_RESPONSE_TIMEOUT - DELAY_BETWEEN_METHODS + SAFETY_MARGIN)

    test_step = "Send response for second method request"
    m_id = 0x0bb9 # UpdateRate Field Get
    c_id = 0xb00
    payload = bytearray([0x33, 0x22, 0x11, 0x00])
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id + 1, "RESPONSE", payload), iface_ver = 3)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)

    test_step = "Check that future for first method is not ready and future for second method is ready"
    assert control_channel.get_message(1, 2) == TestCommand.SEND_TWO_METHODS
