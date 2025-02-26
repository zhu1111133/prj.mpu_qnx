########################################################################################################################
#
# Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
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

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
import time

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_Dynamic_Packing_Entries_Together_client():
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
    event3000Counter = 1000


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

def verify_sd_serialization(data):
    sd_length = int.from_bytes(data[4 : 4 + 4], "big", signed=False)
    assert sd_length == len(data) - 8       # length 4 bytes (remaining bytes in SD)
    c_id = int.from_bytes(data[8 : 8 + 2], "big", signed=False)
    assert c_id == 0x0000                   # client ID 2 bytes (shall be 0x0000)
    s_id = int.from_bytes(data[8 + 2 : 8 + 4], "big", signed=False)
    assert data[12] == 0x01                 # protocol version 1 byte (0x01)
    assert data[12 + 1] == 0x01             # interface version 1 byte (0x01)
    assert data[12 + 2] == 0x02             # message type 1 byte (0x02)
    assert data[12 + 3] == 0x00             # return code 1 byte (0x00)
    assert data[12 + 4] == 0xc0
    for i in range(3):
        assert data[12 + 5 + i] == 0x00     # reserved field 3 bytes
    for i in range(3):
        assert data[12 + 8 + i] == 0x00     # length of entries array
    assert data[12 + 11] == 0x20            # last byte of entries array


def verify_subscribeAck(data, settings, ttl = 0x17, srv_id=0x0063, eventGroup = []):
    """
    Verify subscribe ACK.
    """
    someip = SOMEIP(data[0:len(SOMEIP())])
    sd = SD(data[len(SOMEIP()):len(data)])
    LENGTH_OF_ENTRIES_ARRAY_START_BYTE = 20
    LENGTH_OF_ENTRIES_ARRAY_END_BYTE = 23
    LENGTH_OF_OPTIONS_ARRAY_START_BYTE = 40
    LENGTH_OF_OPTIONS_ARRAY_END_BYTE = 43
    assert someip.srv_id == 0xffff
    assert someip.event_id == 0x0100
    assert someip.client_id == 0x0000
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type  == 0x02
    assert someip.retcode  == 0x00
    length_of_entries_array = int.from_bytes(data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    assert length_of_entries_array == 32                    #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                                 #Reboot, Unicast, and EIDC flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    for it, eventgroup in enumerate(eventGroup):
        assert sd.entry_array[it].type == 0x06                   #Subscribe
        assert sd.entry_array[it].index_1 == 0x0                 #Index1
        assert sd.entry_array[it].index_2 == 0x0                 #Index2
        assert sd.entry_array[it].n_opt_1 == 0x0
        assert sd.entry_array[it].n_opt_2 == 0x0                 #
        assert sd.entry_array[it].srv_id == 0x63                 #Service ID
        assert sd.entry_array[it].inst_id == 0x13                #Instance ID
        assert sd.entry_array[it].major_ver == 0x01              #Major Version
        assert sd.entry_array[it].ttl == ttl 
        assert sd.entry_array[it].res == 0                       #
        assert sd.entry_array[it].cnt == 1                       #
        assert sd.entry_array[it].eventgroup_id == eventgroup    #Event Group

    length_of_options_array = int.from_bytes(data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')
    # assert length_of_options_array == 0                     #Length of options array (the single instance's options info)
    
    verify_sd_serialization(data)
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB")
def test_receive_offerservice(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service.'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Offer Service message.'
    utils.verify_offer(data, utils.protocol_type.UDP, 30)


@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00266,PRS_SOMEIPSD_00800")
def test_send_subscribe(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''   
    test_step = 'Send Subscribe eventgroup 0x01,0x03 which are packed in one message.'
    event_groups = [0x01,0x03]
    for event_group in event_groups:
        utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)
    # SubscribeAck are packed in a single message, but to avoid an offer coming packed with the 2 subscribeAck,
    #  the cyclic delay and ttl of the service offer is increased and in this way only one offer will come.
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01], 30)
    sd = SD(data[len(SOMEIP()):len(data)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd.entry_array[0].eventgroup_id, sd.entry_array[1].eventgroup_id]
    print(data_events)
    test_step = 'Verify Subscribe Ack.'
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group))) 
    verify_subscribeAck(data, settings, data_events)
        

@order(3)
@tests("SC_DSOMEIP_LIB")
def test_notify(unicast_udp_fusion_sock,multicast_sd_sock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    
    test_step = 'Receive event notifications from eventgroup: 0x1,0x3.'
    print(test_step)
  
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    data2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    data3 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)

    # Events and Field Notification don't come in a particular order
    data_events = [data1.event_id, data2.event_id, data3.event_id]
    print(data_events)
    data = [data1, data2, data3]

    events = [0x01, 0xbb8]
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    payload3 = bytearray([0x00, 0x00, 0x03, 0xe8])
    payload = [payload1, payload3]

    # Initialize counter of 0x01 event (exact counter depend on timing of subscribe)
    assert (0x01 in data_events)
    event1Payload = data[data_events.index(0x01)].payload
    print(event1Payload)
    assert (len(event1Payload) == len(payload1))
    settings.event1Counter = bytes(event1Payload)[13]
    payload1[13] = settings.event1Counter

    assert (0xbb8 in data_events)
    event3000Payload = data[data_events.index(0xbb8)].payload
    assert (len(event3000Payload) == len(payload3))
    settings.event3000Counter = int.from_bytes(bytes(event3000Payload),"big")
    payload3[0:4] = settings.event3000Counter.to_bytes(4, byteorder='big')
    settings.event3000Counter

    # Verify Notifications received
    index = 0
    for event in events:
        assert (event in data_events)
        test_step = 'Verify Notification message '+hex (event)
        print(test_step + ' at index '+str(data_events.index(event)))
        utils.verify_message(data[data_events.index(event)], utils.someip_msg_info(event, 0x00, 0, 0x02, payload[index]))
        index +=1


@order(4)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452")
def test_send_unSubscribe(unicast_udp_fusion_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe and test to see if notifications stop
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x3.'
    print(test_step)
    utils.send_subscribe(0x01, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x03, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    
    test_step = 'Flush any outstanding notifications'
    print(test_step)
    try:
        unicast_udp_fusion_sock.settimeout(0.1)
        while True:
            unicast_udp_fusion_sock.recv(network_settings.MAX_UDP_SIZE)
    except socket.timeout:
        print("No more notifications")
    test_step = 'Expect NO Notifications'
    print(test_step)
   