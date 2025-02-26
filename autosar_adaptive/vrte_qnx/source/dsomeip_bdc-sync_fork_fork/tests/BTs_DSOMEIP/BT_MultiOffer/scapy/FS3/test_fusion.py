########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import pytest

# Common network settings for radar/fusion
import network_settings.multiple_machines
from utils import serv_sock_utils
from enum import Enum

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_Multiclient():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '0'
    RECEIVED_OFFER = '1'
    SEND_FIND = '2'
    SEND_SUBSCRIBE = '3'
    GET_SUBSCRIPTION_STATE = '4'
    SEND_BRAKE_EVENT = '6'
    EXIT = 'E'

class settings:
    """
    Settings class.
    """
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
    session_id_sd_unicast_receive = 1
    session_id_sd_unicast_send = 1
    session_id_sd_multicast_receive = 1
    session_id_sd_multicast_send = 1
    session_id = 1
    event2Counter = 0xFF
    event1Counter = 1


@pytest.fixture(name="multicast_sd_sock", scope="module") #sd_sock_multicast
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.multiple_machines.sd_multicast_address, network_settings.multiple_machines.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="multicast_udp_fusion_sock", scope="module") #fusion_sock_multicast
def fixture_multicast_udp_fusion_sock():
    sock = sockets.sd_socket_class(network_settings.multiple_machines.udp_multicast_address, network_settings.multiple_machines.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_sd_sock", scope="module") #sd_sock_unicast
def fixture_unicast_sd_sock():
    sock = sockets.udp_socket_class(network_settings.multiple_machines.sd_fusion_address2)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_fusion_sock", scope="module") #fusion_sock_unicast
def fixture_unicast_udp_fusion_sock():
    sock = sockets.udp_socket_class(network_settings.multiple_machines.udp_fusion_address2)
    yield sock.socket
    del sock

@pytest.fixture(name="multicast2", scope="module")
def fixture_multicast2():
    sock = sockets.sd_socket_class(network_settings.multiple_machines.udp_multicast_address2, network_settings.multiple_machines.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel_client", scope="module", autouse=True)
def fixture_control_channel_client():
    s = serv_sock_utils.ServSock('192.168.111.12', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

@pytest.fixture(name="control_channel_server", scope="module", autouse=True)
def fixture_control_channel_server():
    s = serv_sock_utils.ServSock('192.168.111.12', 31337)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_receive_offerservice(control_channel_client, control_channel_server, unicast_sd_sock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    test_step = 'Wait for client app to start'
    assert control_channel_client.get_message(1, 5) == TestCommand.START

    test_step = 'Wait for server app to start'
    assert control_channel_server.get_message(1, 5) == TestCommand.START
    control_channel_client.send_message(TestCommand.SEND_FIND)
    assert control_channel_client.get_message(1, 1) == TestCommand.SEND_FIND  # find sent
    time.sleep(0.5)
    utils.send_offerservice(utils.protocol_type.UDP, settings, unicast_sd_sock, major_ver=0xae, minor_ver=1)

    control_channel_server.send_message(TestCommand.SEND_OFFER)
    assert control_channel_server.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')

     # waiting for find service to find the proxy based on the offer above
    assert control_channel_client.get_message(1, 2) == TestCommand.RECEIVED_OFFER


@order(2)
def test_subscribe_fusion(multicast_udp_fusion_sock, unicast_udp_fusion_sock, unicast_sd_sock, control_channel_client, control_channel_server, multicast_sd_sock):
    '''
    Test Design
    -----------

    Send subscribe from fusion
    '''
    utils.send_offerservice(utils.protocol_type.UDP, settings, unicast_sd_sock, major_ver=0xae, minor_ver=1, ttl=0)
    time.sleep(0.1)

    control_channel_client.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel_client.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE

@order(3)
def test_send_notification_cpp_radar(control_channel_client, control_channel_server):
    '''
    Test Design
    -----------

    Send 3 unicast and 1 multicast notification
    '''
    subscribe_counter = 0
    subscribe_no = 150 # the maximum number of attempts to get the subscribes for eventgroups

    msg = None

    while subscribe_counter < subscribe_no:
        control_channel_client.send_message(TestCommand.GET_SUBSCRIPTION_STATE) #get the current subscription state
        msg = control_channel_client.get_message(1, 1)
        if msg == TestCommand.GET_SUBSCRIPTION_STATE: #if subscribed, then exit
            print('Subscribe confirmed')
            break
        else: #otherwise, wait for the subscribe to be done
            print('Still waiting for subscribe to be done...')
            time.sleep(0.1)
            subscribe_counter += 1

    assert msg == TestCommand.GET_SUBSCRIPTION_STATE

    control_channel_server.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel_server.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT

    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])

    test_step = 'Verify Notification message 0x01 for FUSION_CLIENT'
    assert control_channel_client.get_byte_array(5, 3) == payload1[9:]  # a smaller timeout sometimes results in failure

@order(4)
def test_send_duplicate_offer_from_scapy(control_channel_server: serv_sock_utils.ServSock, control_channel_client: serv_sock_utils.ServSock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Send offer from this address and expect to receive no notification
    '''
    test_step = 'Send offer to fusion on .11'
    utils.send_offerservice(utils.protocol_type.UDP, settings, unicast_sd_sock, major_ver=0xae, minor_ver=1)
    time.sleep(0.5)

    test_step = 'Send SEND_BRAKE_EVENT command'
    control_channel_server.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel_server.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT

    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x01])

    test_step = 'Verify Notification message 0x01 for FUSION_CLIENT'
    assert control_channel_client.get_byte_array(5, 3) == payload1[9:]
