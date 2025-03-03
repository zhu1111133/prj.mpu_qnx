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
from enum import Enum

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests

from utils import utils
from utils import sockets
from utils import serv_sock_utils
import time

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_RR_UDP_TCP_client_custom_gw():
    pass


class TestCommand(str, Enum):
    START = 'S'
    SEND_BRAKE_EVENT = '1'
    SEND_PARKING_BRAKE_EVENT = '2'
    SEND_50_EVENTS = '3'
    SEND_OFFER = '5'
    EXIT = 'E'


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

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

@pytest.fixture(name="unicast_tcp_fusion_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address)
    yield sock.socket
    del sock


@pytest.fixture(name="unicast_tcp_fusion_sock2", scope="module")
def fixture_unicast_tcp_fusion_sock2():
    addr = ('192.168.111.11', 6001)
    sock = sockets.tcp_socket_class(addr)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_udp_fusion_sock2", scope="module")
def fixture_unicast_udp_fusion_sock2():
    addr = ('192.168.111.11', 5001)
    sock = sockets.udp_socket_class(addr)
    yield sock.socket
    del sock

class protocol_type(Enum):
    UDP = 0
    TCP = 1
    UDP_TCP = 2
    TP_UDP = 3
    TP_TCP = 4

def send_subscribe_client_2(eventGroup, ttl, protocol, settings, sock, srv_id=0x0063, session_id = None, major_ver=0x01, reqInit = True):
    """
    Send Subscribe/ Unsubscribe (ttl = 0).
    """

    settings.session_id += 1
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    if session_id == None :
        sip.session_id = settings.session_id
    else :
        sip.session_id = session_id
        session_id += 1
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    # Subscribe
    ea = SDEntry_EventGroup()
    ea.type = 0x06 #Subscribe
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = srv_id
    ea.inst_id = 0x0013
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 0
    ea.cnt = 1
    ea.eventgroup_id = eventGroup

    oa = SDOption_IP4_EndPoint()
    oa.type = 4 #IP4 Endpoint
    oa.addr = network_settings.FUSION_IP
    sd = SD()
    oa.l4_proto = 6     #TCP
    oa.port = 6001
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)

    # stop Subscribe
    ea2 = SDEntry_EventGroup()
    ea2 = copy.copy(ea)
    ea2.ttl = 0

    if (reqInit and (ttl > 0)):
        sd.set_entryArray([ea2,ea])
    else:
        sd.set_entryArray(ea)

    subscribe = sip/sd

    print('\nSending subscribe service...')
    message = bytes(subscribe)
    sock.sendto(message,(network_settings.RADAR_IP,network_settings.SD_PORT))
    if session_id != None :
        return session_id



#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
def test_receive_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------
    Wait for the arival of the offer service from radar.
    '''
    control_channel.send_message(TestCommand.SEND_OFFER)
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP_TCP)
    control_channel.get_message(1, 1) == TestCommand.SEND_OFFER

@order(2)
def test_setup_connection(unicast_tcp_fusion_sock, unicast_tcp_fusion_sock2):
    '''
    Test Design
    -----------

    Setup connection for two clients
    '''

    test_step = "Setup connection for first client"
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)

    test_step = "Setup connection for second client"
    unicast_tcp_fusion_sock2.connect(network_settings.tcp_radar_address)

@order(3)
def test_subscribe(unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    event_groups = [ [0x01, utils.protocol_type.TCP], \
                     [0x02, utils.protocol_type.TCP], \
                     [0x03, utils.protocol_type.TCP], \
                     [0x06, utils.protocol_type.TCP]]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02, 0x03'
    for event_group in event_groups:
        utils.send_subscribe(event_group[0], 23, event_group[1], settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x03 for first client'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    data3 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd3 = SD(data3[len(SOMEIP()):len(data1)])
    data4 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd4 = SD(data4[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id, sd3.entry_array[0].eventgroup_id, sd4.entry_array[0].eventgroup_id]
    data = [data1, data2, data3, data4]

    index = 0
    for event_group in event_groups:
        assert (event_group[0] in data_events)
        test_step = 'Verify Subscribe Ack event_group first client'+hex (event_group[0])
        print(test_step + ' at index '+str(data_events.index(event_group[0])))
        utils.verify_subscribeAck(data[data_events.index(event_group[0])], event_group[0], settings)
        index +=1

    for event_group in event_groups:
        send_subscribe_client_2(event_group[0], 23, event_group[1], settings, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x03 for second client'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    data3 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd3 = SD(data3[len(SOMEIP()):len(data1)])
    data4 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd4 = SD(data4[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id, sd3.entry_array[0].eventgroup_id, sd4.entry_array[0].eventgroup_id]
    data = [data1, data2, data3, data4]

    index = 0
    for event_group in event_groups:
        assert (event_group[0] in data_events)
        test_step = 'Verify Subscribe Ack event_group second client'+hex (event_group[0])
        print(test_step + ' at index '+str(data_events.index(event_group[0])))
        utils.verify_subscribeAck(data[data_events.index(event_group[0])], event_group[0], settings)
        index +=1

@order(4)
def test_send_notification(control_channel, unicast_tcp_fusion_sock, unicast_tcp_fusion_sock2):
    '''
    Test Design
    ------------

    Wait for the server to send brake event and parking brake event
    '''

    test_step = "Send brake event"
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1,1) == TestCommand.SEND_BRAKE_EVENT
    payload = bytearray([0x01, 0x02, 0x03, 0x04])
    data = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
    utils.verify_message(data, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload))

    test_step = "Verify brake event for second client"
    data = utils.get_message(unicast_tcp_fusion_sock2, utils.protocol_type.TCP, 2)
    utils.verify_message(data, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload))

    test_step = "Send parking brake event"
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1,1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    payload2 = bytearray([0x04,0x05,0x06,0x07])
    data2 = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload2))

    test_step = "Verify parking brake event for second client"
    data2 = utils.get_message(unicast_tcp_fusion_sock2, utils.protocol_type.TCP, 2)
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload2))
    
@order(5)
def test_verify_request_is_seen(unicast_tcp_fusion_sock, unicast_tcp_fusion_sock2, control_channel):
    '''
    Test Design
    -----------

    Sends request for update rate to be set, only waits for a confirmation message to be delivered
    '''
    test_step = 'Send Request for UpdateRate Set'
    m_id = 0x0bba # UpdateRate Field Set
    c_id = 0xb00
    payload = bytearray([0x00, 0x00, 0x00, 0x00])
    sip = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload)) 
    utils.send_message(sip, utils.protocol_type.TCP, settings,unicast_tcp_fusion_sock)

    test_step = 'Verify that the received message is identical with method id'
    msg = control_channel.get_byte_array(2,1)
    assert int.from_bytes(msg, "little", signed=False) == m_id


    test_step = "Send Request for UpdateRate set second client"
    m_id = 0x0bba # UpdateRate Field Set
    c_id = 0xb01
    payload = bytearray([0x00, 0x00, 0x00, 0x00])
    sip = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload)) 
    utils.send_message(sip, utils.protocol_type.TCP, settings,unicast_tcp_fusion_sock2)

    test_step = 'Verify that the received message is identical with method id'
    msg = control_channel.get_byte_array(2,1)
    assert int.from_bytes(msg, "little", signed=False) == m_id

@order(6)
def test_verify_request_is_seen_2(unicast_tcp_fusion_sock, unicast_tcp_fusion_sock2, control_channel):
    '''
    Test Design
    -----------

    Sends requests for ObjectDetectionLimit Field Set, only waits for a confirmation message to be delivered
    '''
    test_step = 'Send Request for ObjectDetectionLimit Field Set'
    m_id = 0x0bc3 # ObjectDetectionLimit Field Set
    c_id = 0xb02
    payload = bytearray([0x12, 0x34])
    sip = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload)) 
    utils.send_message(sip, utils.protocol_type.TCP, settings,unicast_tcp_fusion_sock)

    test_step = 'Verify that the received message is identical with method id'
    msg = control_channel.get_byte_array(2,1)
    assert int.from_bytes(msg, "little", signed=False) == m_id

    test_step = "Send Request for ObjectDetectionLimit Field Set second client"
    m_id = 0x0bc3 # ObjectDetectionLimit Field Set
    c_id = 0xb03
    payload = bytearray([0x12, 0x34])
    sip = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload)) 
    utils.send_message(sip, utils.protocol_type.TCP, settings,unicast_tcp_fusion_sock2)

    test_step = 'Verify that the received message is identical with method id'
    msg = control_channel.get_byte_array(2,1)
    assert int.from_bytes(msg, "little", signed=False) == m_id

@order(7)
def test_requestresponse_update_rate_get(unicast_udp_fusion_sock, unicast_udp_fusion_sock2):
    '''
    Test Design
    -----------

    Sends requests for UpdateRate Field Get and waits for the correct responses.
    '''
    test_step = 'Send Request for UpdateRate Get'
    m_id = 0x0bb9 # UpdateRate Field Get
    c_id = 0xb00
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x01])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

    test_step = 'Send Request for UpdateRate Get second client'
    m_id = 0x0bb9 # UpdateRate Field Get
    c_id = 0xb01
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock2)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock2, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x01])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@order(8)
def test_requestresponse_rear_object_distance(unicast_udp_fusion_sock, unicast_udp_fusion_sock2):
    '''
    Test Design
    -----------

    Sends requests for RearObjectDistance Field Get and waits for the correct responses.
    '''
    test_step = 'Send Request for RearObjectDistance Get'
    m_id = 0x0bbe
    c_id = 0xb02
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x01])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

    test_step = 'Send Request for RearObjectDistance Get second client'
    m_id = 0x0bbe
    c_id = 0xb03
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", None))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_fusion_sock2)
    test_step = 'Receive Response back'
    r = utils.get_message(unicast_udp_fusion_sock2, utils.protocol_type.UDP)
    payload = bytearray([0x00, 0x01])
    test_step = 'Verify Response message'
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))

@order(9)
def test_receive_50_events(control_channel,unicast_tcp_fusion_sock, unicast_tcp_fusion_sock2):
    '''
    Test Design
    -----------

    Wait for the server to send 50 events from 50 different threads at the same time
    '''

    control_channel.send_message(TestCommand.SEND_50_EVENTS)
    assert control_channel.get_message(1,1) == TestCommand.SEND_50_EVENTS
    payload = bytearray([0x01, 0x02, 0x03, 0x04, 0x05, 0x06])
    test_step = "Verify that all 50 events arrive"
    for i in range(50):
        data = utils.get_message(unicast_tcp_fusion_sock, utils.protocol_type.TCP, 2)
        data2 = utils.get_message(unicast_tcp_fusion_sock2, utils.protocol_type.TCP, 2)
        utils.verify_message(data, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload))
        utils.verify_message(data2, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload))

@order(10)
def test_receive_50_methods(unicast_udp_fusion_sock, unicast_udp_fusion_sock2):
    '''
    Test Design
    -----------

    Send 50 requests as fast as possible and expect 50 responses back
    '''
    m_id = 0x0bb9 # UpdateRate Field Get
    c_id = 0xb00
    c_id2 = 0xb01
    n = 50
    session = 20
    data_array = []
    data_array2 = []
    test_step = "Construct 50 different messages"
    for i in range(n):
        msg = utils.create_message(utils.someip_msg_info(m_id, c_id, session, "REQUEST", None))
        msg2 = utils.create_message(utils.someip_msg_info(m_id, c_id2, session, "REQUEST", None))
        session += 1
        data_array.append(msg)
        data_array2.append(msg2)

    test_step = "Send 50 requests as fast as possible"
    for i in range(n):
        utils.send_message(data_array[i], utils.protocol_type.UDP, settings, unicast_udp_fusion_sock)
        utils.send_message(data_array2[i], utils.protocol_type.UDP, settings, unicast_udp_fusion_sock2)
    test_step = 'Receive 50 responses back and verify them'
    payload = bytearray([0x00, 0x01])
    for i in range(n):
        r = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, timeout = 20)
        r2 = utils.get_message(unicast_udp_fusion_sock2, utils.protocol_type.UDP, timeout = 20)
        utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id - 1, 0x80, payload))
        utils.verify_message(r2, utils.someip_msg_info(m_id, c_id2, settings.session_id - 1, 0x80, payload))


