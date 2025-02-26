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
import socket
import pytest

# Common network settings for radar/fusion
from utils import serv_sock_utils
from enum import Enum

import socket

from lib.marks import tests

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_Multiclient():
    pass

class TestCommand(str, Enum):
    START = '1'
    SEND_CONFIGURATION = '2'
    SEND_OFFER = '3'
    RECEIVED_OFFER = '4'
    EXIT = '5'
    SEND_SUBSCRIBE_TCP = '6'
    SEND_UNSUBSCRIBE_TCP = '7'
    SEND_SUBSCRIBE_UDP = '8'
    SEND_UNSUBSCRIBE_UDP = '9'
    SUBSCRIPTION_IS_READY = 'A'
    SEND_TCP_SHORT = 'B'
    SEND_TCP_LONG = 'C'
    SEND_TCP_LARGE = 'D'
    SEND_UDP_SHORT = 'E'
    SEND_UDP_LONG = 'F'
    SEND_UDP_LARGE = 'G'
    SEND_EVENT_OK = 'H'
    SEND_METHOD_OK = 'H'

class settings:
    """
    Stress test settings
    """
    # Interval of sending in millisecond for short period test
    shortInterval = 200
    # Interval of sending in millisecond for long period test
    longInterval = 1000
    # Interval of sending in millisecond for large data test
    largeInterval = 5000
    # Duration of sending per test in second for short period test
    shortDuration = 900
    # Duration of sending per test in second for long period test
    longDuration = 43200
    # Size of sending small data in byte
    smallSize = 500
    # Size of sending large data in byte
    largeSize = 2097152
    # Times of sending large data
    timesOfLarge = 100

@pytest.fixture(name="control_channel_client1", scope="module", autouse=True)
def fixture_control_channel_client1():
    s = serv_sock_utils.ServSock('192.168.111.12', 50001)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s

@pytest.fixture(name="control_channel_client2", scope="module", autouse=True)
def fixture_control_channel_client2():
    s = serv_sock_utils.ServSock('192.168.111.12', 50002)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s

@pytest.fixture(name="control_channel_client3", scope="module", autouse=True)
def fixture_control_channel_client3():
    s = serv_sock_utils.ServSock('192.168.111.12', 50003)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s

@pytest.fixture(name="control_channel_client4", scope="module", autouse=True)
def fixture_control_channel_client4():
    s = serv_sock_utils.ServSock('192.168.111.12', 50004)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s

@pytest.fixture(name="control_channel_server1", scope="module", autouse=True)
def fixture_control_channel_server1():
    s = serv_sock_utils.ServSock('192.168.111.12', 40001)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s

@pytest.fixture(name="control_channel_server2", scope="module", autouse=True)
def fixture_control_channel_server2():
    s = serv_sock_utils.ServSock('192.168.111.12', 40002)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s

@pytest.fixture(name="control_channel_server3", scope="module", autouse=True)
def fixture_control_channel_server3():
    s = serv_sock_utils.ServSock('192.168.111.12', 40003)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s

@pytest.fixture(name="control_channel_server4", scope="module", autouse=True)
def fixture_control_channel_server4():
    s = serv_sock_utils.ServSock('192.168.111.12', 40004)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s

def consumeClientsMessages(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4):
    for i, control_channel_client in enumerate([control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]):
        consumed = False
        while not consumed:
            try:
                control_channel_client.get_message()
            except socket.timeout:
                consumed = True
                print(f'Consumed all messages #{i}')
            except:
                print(f'Ignored something error #{i}')


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_prepare(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4, control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4):
    '''
    Test Design
    -----------

    Prepare for the test.
    '''

    test_step = 'Wait for server app to start'
    print(test_step)
    for control_channel_server in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4]:
        assert control_channel_server.get_message(1, 5) == TestCommand.START

    test_step = 'Wait for client app to start'
    print(test_step)
    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel_client.get_message(1, 5) == TestCommand.START

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel.send_message(TestCommand.SEND_CONFIGURATION)

    test_step = 'Send settings to servers and clients'
    # Send a value of shortInterval
    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        interval = str(settings.shortInterval)
        length = str(len(interval))
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(length)
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(interval)

    # Send a value of longInterval
    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        interval = str(settings.longInterval)
        length = str(len(interval))
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(length)
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(interval)

    # Send a value of largeInterval
    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        interval = str(settings.largeInterval)
        length = str(len(interval))
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(length)
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(interval)

    # Send a value of shortDuration
    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        duration = str(settings.shortDuration)
        length = str(len(duration))
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(length)
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(duration)

    # Send a value of longDuration
    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        duration = str(settings.longDuration)
        length = str(len(duration))
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(length)
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(duration)

    # Send a value of smallSize
    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        size = str(settings.smallSize)
        length = str(len(size))
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(length)
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(size)

    # Send a value of largeSize
    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        size = str(settings.largeSize)
        length = str(len(size))
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(length)
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(size)

    # Send a value of timesOfLarge
    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        size = str(settings.timesOfLarge)
        length = str(len(size))
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(length)
        assert control_channel.get_message(1, 5) == TestCommand.SEND_CONFIGURATION
        control_channel.send_message(size)

@order(2)
def test_request_send_receive_offerservice(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4, control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4):
    '''
    Test Design
    -----------

    Wait for establishing a connection between fusion and radar.
    '''

    test_step = 'Wait for establishing a connection between fusion and radar'
    for control_channel_server in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4]:
        control_channel_server.send_message(TestCommand.SEND_OFFER)
        assert control_channel_server.get_message(1, 5) == TestCommand.SEND_OFFER

    print('\nwaiting to receive offer service message')
    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel_client.get_message(1, 30) == TestCommand.RECEIVED_OFFER

@order(3)
def test_tcp_subscribe(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4):
    '''
    Test Design
    -----------

    Sends Subscribe for TCP
    '''

    test_step = 'Sends Subscribe for TCP'
    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel_client.send_message(TestCommand.SEND_SUBSCRIBE_TCP)
        assert control_channel_client.get_message(1, 5) == TestCommand.SEND_SUBSCRIBE_TCP
        assert control_channel_client.get_message(1, 60) == TestCommand.SUBSCRIPTION_IS_READY

@order(4)
def test_stress_tcp_short(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4, control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4):
    '''
    Test Design
    -----------

    Check robustness by sending many Events in short interval using TCP.
    Check robustness by sending many Method Requests in short interval using TCP.
    '''

    test_step = 'Stress test: Sending many Events and Methods in short interval using TCP'

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel.send_message(TestCommand.SEND_TCP_SHORT)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel.get_message(1, 4) == TestCommand.SEND_TCP_SHORT

    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel_client.get_message(1, settings.shortDuration * 1.5) == TestCommand.SEND_EVENT_OK
        assert control_channel_client.get_message(1, settings.shortDuration * 1.5) == TestCommand.SEND_METHOD_OK

@order(5)
def test_stress_tcp_long(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4, control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4):
    '''
    Test Design
    -----------

    Check robustness by sending many Events in long interval using TCP.
    Check robustness by sending many Method Requests in long interval using TCP.
    '''

    test_step = 'Stress test: Sending many Events and Methods in long interval using TCP'

    consumeClientsMessages(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel.send_message(TestCommand.SEND_TCP_LONG)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel.get_message(1, 4) == TestCommand.SEND_TCP_LONG

    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel_client.get_message(1, settings.longDuration * 1.5) == TestCommand.SEND_EVENT_OK
        assert control_channel_client.get_message(1, settings.longDuration * 1.5) == TestCommand.SEND_METHOD_OK

@order(6)
def test_stress_tcp_large(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4, control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4):
    '''
    Test Design
    -----------

    Check robustness by sending many Events with large data using TCP.
    Check robustness by sending many Method Requests with large data using TCP.
    '''

    test_step = 'Stress test: Sending many Events and Methods with large data using TCP'

    consumeClientsMessages(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel.send_message(TestCommand.SEND_TCP_LARGE)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel.get_message(1, 4) == TestCommand.SEND_TCP_LARGE

    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel_client.get_message(1, settings.largeInterval * settings.timesOfLarge * 1.5) == TestCommand.SEND_EVENT_OK
        assert control_channel_client.get_message(1, settings.largeInterval * settings.timesOfLarge * 1.5) == TestCommand.SEND_METHOD_OK

@order(7)
def test_tcp_unsubscribe(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4):
    '''
    Test Design
    -----------

    Sends Unsubscribe for TCP
    '''

    test_step = 'Sends Unsubscribe for TCP'

    consumeClientsMessages(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4)

    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel_client.send_message(TestCommand.SEND_UNSUBSCRIBE_TCP)
        assert control_channel_client.get_message(1) == TestCommand.SEND_UNSUBSCRIBE_TCP

@order(8)
def test_udp_subscribe(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4):
    '''
    Test Design
    -----------

    Sends Subscribe for UDP
    '''

    test_step = 'Sends Subscribe for UDP'
    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel_client.send_message(TestCommand.SEND_SUBSCRIBE_UDP)
        assert control_channel_client.get_message(1, 5) == TestCommand.SEND_SUBSCRIBE_UDP
        assert control_channel_client.get_message(1, 60) == TestCommand.SUBSCRIPTION_IS_READY

@order(9)
def test_stress_udp_short(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4, control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4):
    '''
    Test Design
    -----------

    Check robustness by sending many Events in short interval using UDP.
    Check robustness by sending many Method Requests in short interval using UDP.
    '''

    test_step = 'Stress test: Sending many Events and Methods in short interval using UDP'

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel.send_message(TestCommand.SEND_UDP_SHORT)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel.get_message(1, 4) == TestCommand.SEND_UDP_SHORT

    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel_client.get_message(1, settings.shortDuration * 1.5) == TestCommand.SEND_EVENT_OK
        assert control_channel_client.get_message(1, settings.shortDuration * 1.5) == TestCommand.SEND_METHOD_OK

@order(10)
def test_stress_udp_long(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4, control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4):
    '''
    Test Design
    -----------

    Check robustness by sending many Events in long interval using UDP.
    Check robustness by sending many Method Requests in long interval using UDP.
    '''

    test_step = 'Stress test: Sending many Events and Methods in long interval using UDP'

    consumeClientsMessages(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel.send_message(TestCommand.SEND_UDP_LONG)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel.get_message(1, 4) == TestCommand.SEND_UDP_LONG

    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel_client.get_message(1, settings.longDuration * 1.5) == TestCommand.SEND_EVENT_OK
        assert control_channel_client.get_message(1, settings.longDuration * 1.5) == TestCommand.SEND_METHOD_OK

@order(11)
def test_stress_udp_large(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4, control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4):
    '''
    Test Design
    -----------

    Check robustness by sending many Events with large data using UDP.
    Check robustness by sending many Method Requests with large data using UDP.
    '''

    test_step = 'Stress test: Sending many Events and Methods with large data using UDP'

    consumeClientsMessages(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel.send_message(TestCommand.SEND_UDP_LARGE)

    for control_channel in [control_channel_server1, control_channel_server2, control_channel_server3, control_channel_server4,
                            control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel.get_message(1, 4) == TestCommand.SEND_UDP_LARGE

    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        assert control_channel_client.get_message(1, settings.largeInterval * settings.timesOfLarge * 1.5) == TestCommand.SEND_EVENT_OK
        assert control_channel_client.get_message(1, settings.largeInterval * settings.timesOfLarge * 1.5) == TestCommand.SEND_METHOD_OK

@order(12)
def test_udp_unsubscribe(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4):
    '''
    Test Design
    -----------

    Sends Unsubscribe for UDP
    '''

    test_step = 'Sends Unsubscribe for UDP'

    consumeClientsMessages(control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4)

    for control_channel_client in [control_channel_client1, control_channel_client2, control_channel_client3, control_channel_client4]:
        control_channel_client.send_message(TestCommand.SEND_UNSUBSCRIBE_UDP)
        assert control_channel_client.get_message(1) == TestCommand.SEND_UNSUBSCRIBE_UDP
