#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import socket
import struct
import pytest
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


class someip_dynamic_ErrorHandlingMessageSize_Radar():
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
    SOMEIP session id
    """
    session_id = 0
    
class TestCommand(str, Enum):
    START                      = 'S'
    SEND_OFFER                 = '1'
    EXIT                       = 'E'

def send_sip_sd_byte(settings, actual_len, message_len, entries_len, eventgroup_id):
    """
    Send bytes.
    """

    u = UDP(sport=network_settings.SD_PORT, dport=network_settings.SD_PORT)
    i = IP(src=network_settings.FUSION_IP, dst=network_settings.RADAR_IP)
    i.flags.DF = True
    i.ttl = 64
    i.id = settings.next_sd_id
    settings.session_id += 1
    settings.next_sd_id += 1

    SESSION_ID_BYTE_OFFSET = 11
    MESSAGE_LEN_BYTE_OFFSET = 7
    ENTRIES_LEN_BYTE_OFFSET = 23
    EVENTGROUP_ID_BYTE_OFFSET = 39

    sip_sd_byte = bytearray([ \
        0xff, 0xff, 0x81, 0x00, \
        0x00, 0x00, 0x00, 0x99, \
        0x00, 0x00, 0x00, 0x99, \
        0x01, 0x01, 0x02, 0x00, \
        0xc0, 0x00, 0x00, 0x00, \
        0x00, 0x00, 0x00, 0x10, \
        0x06, 0x00, 0x00, 0x10, \
        0x00, 0x63, 0x00, 0x13, \
        0x01, 0x00, 0x00, 0x17, \
        0x00, 0x81, 0x00, 0x99, \
        0x00, 0x00, 0x00, 0x0c, \
        0x00, 0x09, 0x04, 0x00, \
        0xc0, 0xa8, 0x6f, 0x0b, \
        0x00, 0x11, 0x13, 0x88
    ])

    sip_sd_byte[SESSION_ID_BYTE_OFFSET] = settings.session_id
    sip_sd_byte[MESSAGE_LEN_BYTE_OFFSET] = message_len
    sip_sd_byte[ENTRIES_LEN_BYTE_OFFSET] = entries_len
    sip_sd_byte[EVENTGROUP_ID_BYTE_OFFSET] = eventgroup_id
    sip_sd_byte = sip_sd_byte[0:actual_len]

    send_sip_sd_byte = i/u/sip_sd_byte

    print('\nSending bytes...')
    send(send_sip_sd_byte)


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
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s


# ------------------------------------------------------------------------------
#                                 Tests
# ------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arrival of the offer service from radar.
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)


@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00125,PRS_SOMEIPSD_00803")
def test_send_subscribe_byte(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe as byte array to Event Groups, waits for Subscribe ACK
    Verify that Subscribe ACK is not returned when a Subscribe (SOME/IP-SD message) whose size has an invalid is received
    '''

    SOMEIP_HDR_FULL_LEN = 16            # Byte length of SOMEIP header
    SOMEIP_HDR_LEN = 8                  # Byte length of SOMEIP header excluding Message ID and message length
    SD_HDR_LEN = 12                     # Byte length of SD header (Flags, Reserved, Length of Entries Array, Length of Options Array)
    SD_ENTRY_SIZE = 16                  # Byte length of entry length
    SD_OPTION_SIZE = 12                 # Byte length of endpoint option length
    
    
    # Not enough bytes for header
    test_step = 'Send SOME/IP-SD message not enough bytes'
    actual_len = SOMEIP_HDR_FULL_LEN + (SD_HDR_LEN - 1)
    message_len = SOMEIP_HDR_LEN + SD_HDR_LEN + SD_ENTRY_SIZE + SD_OPTION_SIZE
    entries_len = SD_ENTRY_SIZE
    send_sip_sd_byte(settings, actual_len, message_len, entries_len, eventgroup_id = 2)
    
    # Length of Entries Array is not a multiple of 16 bytes.
    test_step = 'Send SOME/IP-SD message whose length of Entries Array is not a multiple of 16 bytes'
    actual_len = SOMEIP_HDR_FULL_LEN + SD_HDR_LEN + SD_ENTRY_SIZE + SD_OPTION_SIZE
    message_len = SOMEIP_HDR_LEN + SD_HDR_LEN + SD_ENTRY_SIZE + SD_OPTION_SIZE
    entries_len = SD_ENTRY_SIZE - 1
    send_sip_sd_byte(settings, actual_len, message_len, entries_len, eventgroup_id = 3)

    # Length of Entries Array exceeds actual message size
    test_step = 'Send SOME/IP-SD message whose length of Entries Array exceeds actual message size'
    actual_len = SOMEIP_HDR_FULL_LEN + SD_HDR_LEN + SD_ENTRY_SIZE + SD_OPTION_SIZE
    message_len = SOMEIP_HDR_LEN + SD_HDR_LEN + SD_ENTRY_SIZE + SD_OPTION_SIZE
    entries_len = SD_ENTRY_SIZE*10
    send_sip_sd_byte(settings, actual_len, message_len, entries_len, eventgroup_id = 4)

    # Length of Entries Array exceeds Length field of SOME/IP-SD message.
    test_step = 'Send SOME/IP-SD message whose length of Entries Array exceeds Length field of SOME/IP-SD message'
    actual_len = SOMEIP_HDR_FULL_LEN + SD_HDR_LEN + SD_ENTRY_SIZE + SD_OPTION_SIZE
    message_len = SOMEIP_HDR_LEN + SD_HDR_LEN
    entries_len = SD_ENTRY_SIZE
    send_sip_sd_byte(settings, actual_len, message_len, entries_len, eventgroup_id = 5)

    try:
        print(f'Check to not receive any type of response from one of eventgroups with id 0x2, 0x3, 0x4, 0x5')
        utils.get_sd_ignore_type(unicast_sd_sock, [0x1], timeout=1)
        pytest.fail('Unexpected response from one of eventgroups 0x2, 0x3, 0x4, 0x5!')
    except socket.timeout:
        print('As expected, NO response was received from one of eventgroups')

    test_step = 'Send Subscribe eventgroup 0x01'
    actual_len = SOMEIP_HDR_FULL_LEN + SD_HDR_LEN + SD_ENTRY_SIZE + SD_OPTION_SIZE
    message_len = SOMEIP_HDR_LEN + SD_HDR_LEN + SD_ENTRY_SIZE + SD_OPTION_SIZE
    entries_len = SD_ENTRY_SIZE
    send_sip_sd_byte(settings, actual_len, message_len, entries_len, eventgroup_id = 1)
    
    data1 = object()
    try:
        data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x1])
    except socket.timeout:
        pytest.fail('Error! Response from eventgroup with id 0x1 was NOT received!')

    sd1 = SD(data1[len(SOMEIP()):len(data1)])

    test_step = 'Receive Subscribe Ack eventgroup 0x01'
    test_step = 'Verify Subscribe Ack message from eventgroup 0x01'
    utils.verify_subscribeAck(data1, sd1.entry_array[0].eventgroup_id, settings)