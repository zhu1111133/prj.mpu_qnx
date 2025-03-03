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
import paramiko
from datetime import datetime, timedelta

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


class someip_dynamic_Change_System_Time_Radar():
    pass


class settings:
    """
    Settings class.
    """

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
    session_id = 0
    sd_session_id = 0
    event2Counter = 0xFF
    event1Counter = 1


class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str
    
class TestCommand(str, Enum):
    START              = 'S'
    SEND_OFFER_SERVICE = '1'
    SEND_TP            = '2'
    EXIT               = 'E'


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(
        network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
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
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    assert s.get_message(1, 1) == TestCommand.START #start the tests
    yield s
    s.send_message(TestCommand.EXIT) #stop the tests
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s


def get_os_info(session):
    """Get os info and return an instance of class OsInfo."""
    _, stdout, _ = session.exec_command("uname -sr", get_pty=False)
    info = stdout.readline()
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info


def get_os_name():
    test_step = 'Define variables needed to connect to ssh using paramiko'
    host = network_settings.RADAR_IP
    username = "root"
    password = "root"
    session = paramiko.SSHClient()

    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    test_step = 'Connect to ssh using paramiko'
    session.connect(hostname=host,
                    username=username,
                    password=password)
    os_name = get_os_info(session).name
    session.close()

    return os_name

# ------------------------------------------------------------------------------
#                                 Tests
# ------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    
    control_channel.send_message(TestCommand.SEND_OFFER_SERVICE) #send offer service
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER_SERVICE #confirm
    
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)


@order(2)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''

    test_step = 'Send Subscribe eventgroup 0x01'

    utils.send_subscribe(0x01, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01'
    test_step = 'Verify Subscribe Ack message from eventgroup 0x01'
    event_group = 0x01
    print(test_step)
    data = utils.get_sd(unicast_sd_sock)
    utils.verify_subscribeAck(data, event_group, settings)


@order(3)
@tests("SC_DSOMEIP_LIB")
def test_change_system_time():

    test_step = 'Define variables needed to connect to ssh using paramiko'
    host = network_settings.RADAR_IP
    username = "root"
    password = "root"
    session = paramiko.SSHClient()

    session.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    test_step = 'Connect to ssh using paramiko'
    session.connect(hostname=host,
                    username=username,
                    password=password)

    test_step = 'Define commands needed to be run in ssh'

    # Add an hour to the system time
    commands = ''
    if get_os_name() == "QNX":
        print("QNX")
        current_datetime = datetime.now()
        # Add one hour to the current date and time
        new_datetime = current_datetime + timedelta(hours=1)
        # Format the new date to the required format for QNX
        new_date_str = new_datetime.strftime('%m%d%H%M%Y.%S')

        commands = f"date -u {new_date_str}"
    else:
        commands = 'date -s @$(($(date +%s)+3600))'

    test_step = 'Execute commands defined above'
    stdin, stdout, stderr = session.exec_command(commands)
    print(stdout.read().decode())
    err = stderr.read().decode()
    if err:
        pytest.fail(f'Failed to execute ssh command, error : {err}')

    session.close()


@order(4)
@tests("SC_DSOMEIP_LIB")
def test_notify(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1'
    print(test_step)
    
    control_channel.send_message(TestCommand.SEND_TP) #send TP message
    assert control_channel.get_message(1, 1) == TestCommand.SEND_TP #confirm
    
    data = utils.get_message_raw(
        unicast_udp_fusion_sock, utils.protocol_type.TP_UDP, 10)

    payload = bytearray([0x00, 0x00, 0x28, 0x0a, 0x01, 0x00,
                        0x00, 0x28, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    for i in range(10240):
        payload.append(i % 0x100)

    payload[13] = data.load[13]
    test_step = 'Verify Notification TP message'
    utils.verify_message(data, utils.someip_msg_info(0x01, 0x00, 0, 0x022, payload))