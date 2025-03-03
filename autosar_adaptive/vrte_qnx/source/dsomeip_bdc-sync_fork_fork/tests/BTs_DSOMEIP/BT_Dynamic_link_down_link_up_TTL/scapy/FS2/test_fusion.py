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

from enum import Enum
import os
import sys
import socket
import struct
import pytest
import paramiko
import scapy.all as scapy
import time
from utils import serv_sock_utils
# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils 
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

class TestCommand(str, Enum):
    START_TEST = 'S' 
    SEND_FIND_SERVICE = '1'
    RECEIVED_OFFER = '2'
    SEND_METHOD_ADJUST_2 = '3'
    ADJUST_2_RESULT_SUCCESS = '4'
    ADJUST_2_RESULT_FAIL    = '5'
    SEND_METHOD_ADJUST_2_WITH_DELAY = '6'
    SEND_METHOD_ADJUST_2_WITH_DELAY_TTL = '7'
    PROXY_ALREADY_DONE = 'P'
    EXIT = 'E'

# Just a metadata class for name used in .rst
class someip_dynamic_link_down_link_up_TTL_server():
    pass

class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str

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

    m_id_adjust2 = 0x0fbe           # Adjust2 Method Call

    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00

    find_service_ttl = 700
    offer_service_ttl = 10


def get_os_info(session):
    """Get os info and return an instance of class OsInfo."""
    _, stdout, _ = session.exec_command("uname -sr", get_pty=False)
    info = stdout.readline()
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info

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

@pytest.fixture(name="unicast_udp_radar_sock", scope="module")
def fixture_unicast_udp_radar_sock():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="ssh_client", scope="module", autouse=True)
def fixture_ssh_client():
    session = paramiko.SSHClient()
    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    session.connect(hostname=network_settings.FUSION_IP,
                    username='root',
                    password='root')
    yield session
    session.close()

@pytest.fixture(name="find_service", scope="module", autouse=True)
def fixture_find_service(control_channel, multicast_sd_sock):
    # Wait for fusion app to start
    control_channel.send_message(TestCommand.SEND_FIND_SERVICE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND_SERVICE  # find sent
    data = utils.get_sd(multicast_sd_sock, timeout=1)
    # Verify Find Service message
    utils.verify_find(data, ttl = settings.find_service_ttl)
    yield

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    assert s.get_message(1, 1) == TestCommand.START_TEST
    yield s
    s.send_message(TestCommand.EXIT)
    del s

def make_adjust2_method_expected_payload():
    payload = bytearray([0x00, 0x00, 0x01, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x01, 0x00])
    for i in range(256):
        payload.append(i % 0x100)
    return payload

def send_response_message(unicast_udp_radar_sock, m_id, c_id, payload):
    first_payload_response = bytearray([0x01]) + payload
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", first_payload_response))
    utils.send_message(data, utils.protocol_type.UDP, settings, sock = unicast_udp_radar_sock)

def not_receive_message(unicast_udp_radar_sock):
    result = False
    try:
        message = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP, 1)
        print("Receive message: "+repr(message))
    except socket.timeout:
        print("Not receive message")
        result = True
    if result==False:
        pytest.fail("UNEXPECTED MESSAGE RECEIVED")
    return result

def exec_method_call(control_channel, unicast_udp_radar_sock):
    payload = make_adjust2_method_expected_payload()

    # Request a method call to fusion app
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST_2)
    assert control_channel.get_message(1, 10) == TestCommand.SEND_METHOD_ADJUST_2

    # Receive request message for method call
    message = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)

    # Verify request message for method call
    utils.verify_message(message, utils.someip_msg_info(settings.m_id_adjust2, settings.c_id, 0, 0x00, payload))

    # Send response message back for method call
    send_response_message(unicast_udp_radar_sock, settings.m_id_adjust2, settings.c_id, payload)

    # Confirm method call successful
    assert control_channel.get_message(1, 10) == TestCommand.ADJUST_2_RESULT_SUCCESS

def send_offer_service_and_not_receive_message(multicast_sd_sock, control_channel, unicast_udp_radar_sock):
    s = 'Send Offer Service'
    print(s)
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, ttl = settings.offer_service_ttl)
    assert control_channel.get_message(1, 3) == TestCommand.RECEIVED_OFFER # callback: offer

    s = 'Verify that NOT receive request message for method call'
    print(s)

    # Verify no message
    not_receive_message(unicast_udp_radar_sock)

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_LIB")
def test_method_call_after_service_start(find_service, multicast_sd_sock, control_channel, unicast_udp_radar_sock):
    '''
    Test Design
    -----------

    Executes a method call after the service is started.
    Confirms that the method call is executed correctly.
    '''
    test_step = 'Sends Offer Service'
    print(test_step)
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, ttl = settings.offer_service_ttl)
    assert control_channel.get_message(1, 3) == TestCommand.RECEIVED_OFFER # callback: offer

    test_step = 'Requests a method call to fusion app'
    test_step = 'Receives request message for method call'
    test_step = 'Verifies request message for method call'
    test_step = 'Sends response message back for method call'
    test_step = 'Confirms method call successful'
    exec_method_call(control_channel, unicast_udp_radar_sock)


@order(2)
@tests("SC_DSOMEIP_LIB")
def test_method_call_while_link_down(control_channel, ssh_client, unicast_udp_radar_sock, multicast_sd_sock):
    '''
    Test Design
    -----------

    Executes a method call while link is down.
    If link is down, request message for the method call is cleared and not sent.
    And then, confirms that request message for the method call while link is down is not sent after Offer Service after link is up.
    '''
    # Send method call after 5 seconds
    test_step = 'Requests to fusion app that a method call while link is down'
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST_2_WITH_DELAY)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_METHOD_ADJUST_2_WITH_DELAY

    # Find OS name
    os_name = get_os_info(ssh_client).name

    # Define commands needed to be run in ssh
    if os_name != 'QNX' :
        commands = 'ifconfig eth1 down ; ifconfig ; sleep 5 ; ifconfig eth1 192.168.111.11 up'
    else:
        commands = 'ifconfig vt1 down ; ifconfig ; sleep 5 ; ifconfig vt1 192.168.111.11 up'

    test_step = 'Executes link down command, and then executes link up command after sleep 10 seconds'
    print(str(time.monotonic()) + " " + test_step)
    stdin, stdout, stderr = ssh_client.exec_command(commands)

    # Wait until link up
    time.sleep(10)

    test_step = 'Verifies that not receives request message for method call after link is up (after 15 seconds)'
    print(str(time.monotonic()) + " " + test_step)

    # Verify no message
    not_receive_message(unicast_udp_radar_sock)

    test_step = 'Sends Offer Service'
    test_step = 'Verifies that not receives request message for method call'
    send_offer_service_and_not_receive_message(multicast_sd_sock, control_channel, unicast_udp_radar_sock)

    test_step = 'Requests a method call to fusion app again after Offer Service'
    test_step = 'Receives request message for method call, and then confirms method call successful'
    exec_method_call(control_channel, unicast_udp_radar_sock)


@order(3)
@tests("SC_DSOMEIP_LIB,SWS_CM_EXT_00108__SOMEIP")
def test_method_call_after_ttl_expire(control_channel, unicast_udp_radar_sock, multicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for Offer Service TTL (10 seconds) to expires.
    And then, executes a method call after the service TTL expires.
    If the service TTL expires, request message for the method call is cleared and not sent.
    And then, confirms that request message for the method call while the service TTL expires is not sent after Offer Service again after the service TTL expires.

    Test Config
    -----------

    <SERVICE-OFFER-TIME-TO-LIVE>10</SERVICE-OFFER-TIME-TO-LIVE>
    '''
    test_step = 'Waits 10 seconds for Offer Service TTL (10 seconds) to expires'
    time.sleep(10)

    test_step = 'Requests a method call to fusion app'
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST_2)
    test_step = 'Socket Flush'
    control_channel.get_message(1,1)

    test_step = 'Verifies that not receives request message for method call'
    print(str(time.monotonic()) + " " + test_step)
    # Verify no message
    not_receive_message(unicast_udp_radar_sock)

    test_step = 'Sends Offer Service'
    test_step = 'Verifies that not receives request message for method call'
    send_offer_service_and_not_receive_message(multicast_sd_sock, control_channel, unicast_udp_radar_sock)
    test_step = 'Requests a method call to fusion app again after Offer Service'
    test_step = 'Receives request message for method call, and then confirms method call successful'
    exec_method_call(control_channel, unicast_udp_radar_sock)

@order(4)
@tests("SC_DSOMEIP_LIB")
def test_method_call_while_link_down_and_ttl_expire(control_channel, ssh_client, unicast_udp_radar_sock, multicast_sd_sock):
    '''
    Test Design
    -----------

    Executes a method call while link is down and the service TTL expires.
    If link is down and the service TTL expires, request message for the method call is cleared and not sent.
    And then, confirms that request message for the method call while link is down and the service TTL expires is not sent after Offer Service again after link is up.

    Test Config
    -----------

    <SERVICE-OFFER-TIME-TO-LIVE>10</SERVICE-OFFER-TIME-TO-LIVE>
    '''
    # Send method call after 10 seconds
    test_step = 'Requests to fusion app that a method call while link is down and the service TTL expires'
    control_channel.send_message(TestCommand.SEND_METHOD_ADJUST_2_WITH_DELAY_TTL)
    assert control_channel.get_message(1, 3) == TestCommand.SEND_METHOD_ADJUST_2_WITH_DELAY_TTL

    # Find OS name
    os_name = get_os_info(ssh_client).name

    # Define commands needed to be run in ssh
    if os_name != 'QNX' :
        commands = 'ifconfig eth1 down ; ifconfig ; sleep 10 ; ifconfig eth1 192.168.111.11 up'
    else:
        commands = 'ifconfig vt1 down ; ifconfig ; sleep 10 ; ifconfig vt1 192.168.111.11 up'

    test_step = 'Executes link down command, and then executes link up command after sleep 10 seconds'
    print(str(time.monotonic()) + " " + test_step)
    stdin, stdout, stderr = ssh_client.exec_command(commands)

    # Wait until link up
    time.sleep(10)

    test_step = 'Verifies that not receives request message for method call after link is up and the service TTL expires (after 10 seconds)'
    print(str(time.monotonic()) + " " + test_step)

    # Verify no message
    not_receive_message(unicast_udp_radar_sock)

    test_step = 'Sends Offer Service'
    test_step = 'Verifies that not receives request message for method call'
    send_offer_service_and_not_receive_message(multicast_sd_sock, control_channel, unicast_udp_radar_sock)

    test_step = 'Requests a method call to fusion app again after Offer Service'
    test_step = 'Receives request message for method call, and then confirms method call successful'
    exec_method_call(control_channel, unicast_udp_radar_sock)

