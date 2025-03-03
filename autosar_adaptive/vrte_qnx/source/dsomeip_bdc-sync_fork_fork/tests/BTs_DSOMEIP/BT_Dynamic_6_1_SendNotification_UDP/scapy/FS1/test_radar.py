# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import os
import sys
import socket
import time
from enum import Enum

import pytest

# Common network settings for radar/fusion
import network_settings

import socket

from lib.marks import rqm_id, tests
from utils import utils, serv_sock_utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Notification_UDP_client():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_BRAKE_EVENT = '1'
    SEND_PARKING_BRAKE_EVENT = '2'
    SEND_S2S_EVENT = '3'
    SEND_FRONT_OBJECT_DISTANCE = '4'
    SEND_OFFER = '5'
    EXIT = 'E'


def send_findservice(protocol, settings, sock, wildcard = False, major_ver = 0x1, minor_ver = 0x00000000, ses_id = None):
    """
    Send FindService.
    """
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    if ses_id is not None:
        sip.session_id = ses_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_Service()
    ea.type = 0x00 #Find
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = 0x0063
    if wildcard:
        ea.inst_id = 0xffff
        ea.major_ver = 0xff
        ea.ttl = 0xffffff
        ea.minor_ver = 0xffffffff
    else:
        ea.inst_id = 0x0013
        ea.major_ver = major_ver
        ea.ttl = 30
        ea.minor_ver = minor_ver

    sd = SD()

    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.RADAR_IP
    if (protocol == utils.protocol_type.UDP):
        oa.l4_proto = 17    #UDP
        oa.port = network_settings.UDP_RADAR_PORT
        ea.n_opt_1=0x1
        sd.set_optionArray(oa)
    elif (protocol == utils.protocol_type.TCP):
        oa.l4_proto = 6     #TCP
        oa.port = network_settings.TCP_RADAR_PORT
        ea.n_opt_1=0x1
        sd.set_optionArray(oa)
    else:
        oa.l4_proto == 17
        oa.port = network_settings.UDP_RADAR_PORT
        oa2 = SDOption_IP4_EndPoint()
        oa2.addr = network_settings.RADAR_IP
        oa2.l4_proto = 6     #TCP
        oa2.port = network_settings.TCP_RADAR_PORT
        ea.n_opt_1=0x2
        sd.set_optionArray([oa,oa2])

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    find = sip/sd

    print('\nSending find service...')
    message = bytes(find)
    sock.sendto(message,(network_settings.MULTICAST_GROUP,network_settings.SD_PORT))

def send_invalid_subscribe(eventGroup, ttl, protocol, settings, srv_id=0x0063, inst_id = 0x0013, major_ver = 1):
    """
    Send Subscribe/ Unsubscribe (ttl = 0).
    """

    settings.session_id += 1
    u = UDP(sport=network_settings.SD_PORT, dport=network_settings.SD_PORT)
    i = IP(src=network_settings.FUSION_IP, dst=network_settings.RADAR_IP)
    i.flags.DF = True
    i.ttl = 64
    i.id = settings.next_sd_id
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = settings.session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_EventGroup()
    ea.type = 0x06 #Subscribe
    ea.index_1=0x0
    ea.index_2=0x0
    # ea.n_opt_1=0x1
    ea.n_opt_2=0x0
    ea.srv_id = srv_id
    ea.inst_id = inst_id
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 0
    ea.cnt = 1
    ea.eventgroup_id = eventGroup

    oa = SDOption_IP4_EndPoint()
    oa.type = 4 #IP4 Endpoint
    oa.addr = network_settings.FUSION_IP
    sd = SD()
    oa.l4_proto = 17    #UDP
    oa.port = network_settings.UDP_FUSION_PORT
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    subscribe = i/u/sip/sd

    print('\nSending subscribe service...')
    send(subscribe)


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

    request_response_delay_min = 3
    request_response_delay_max = 4
    margin_error = 0.5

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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


@order(1)
@tests('SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00156,PRS_SOMEIPSD_00160,PRS_SOMEIPSD_00161,PRS_SOMEIPSD_00162,PRS_SOMEIPSD_00163,PRS_SOMEIPSD_00164,,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,PRS_SOMEIPSD_00360,PRS_SOMEIPSD_00361,PRS_SOMEIPSD_00380,PRS_SOMEIPSD_00157,PRS_SOMEIPSD_00600,PRS_SOMEIPSD_00601,PRS_SOMEIPSD_00602,PRS_SOMEIPSD_00603,PRS_SOMEIPSD_00845')
def test_receive_offer_service_multicast(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    assert control_channel.get_message(1, 5) == TestCommand.START
    print('\nwaiting to receive offer service message')
    test_step = 'Receive Offer Service on multicast'
    test_step = "In the 'get_sd' sd_sock_multicast is used as input which use SD_PORT"
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfd, minor_ver=0xffffffff, ses_id=1)
    send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfd, minor_ver=0xffffffff, ses_id=2)

    data = utils.get_sd_ignore_type(multicast_sd_sock, [0x0])
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfd, minor_ver=0x01)
    s_id_multicast = int.from_bytes(data[8 + 2 : 8 + 4], "big", signed=False)
    test_step = 'Verify Offer Service multicast session ID - shall increment by 1'
    for i in range(3): # get main phase offers
        data = utils.get_sd(multicast_sd_sock)
        new_s_id_multicast = int.from_bytes(data[8 + 2 : 8 + 4], "big", signed=False)
        assert new_s_id_multicast == (s_id_multicast + i + 1)

@order(2)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00417,PRS_SOMEIPSD_00420,PRS_SOMEIPSD_00421,PRS_SOMEIPSD_00268,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_unicast_response_delay(unicast_sd_sock):
    '''
    Test Design
    -----------

    Wait for offer within the configured REQUEST RESPONSE delay timings after sending a Find
    '''
    test_step = 'Send Find Service to get Offer Service on unicast'
    test_step = "In the 'send_findservice' function, port used to send the message is SD_PORT"
    send_findservice(utils.protocol_type.UDP, settings, unicast_sd_sock, major_ver=0xfd, minor_ver=0xffffffff, ses_id=3)
    start = time.monotonic()
    test_step = 'Receive Offer Service on unicast'
    test_step = "In the 'get_sd' sd_sock_unicast is used as input which use SD_PORT"
    data = utils.get_sd(unicast_sd_sock, 5)
    end = time.monotonic()
    test_step = 'Verify timing of Unicast Offer if it corespond with model configuration'
    assert end - start + settings.margin_error > settings.request_response_delay_min and end - start - settings.margin_error < settings.request_response_delay_max
    test_step = 'Verify Offer Service unicast session ID - shall start with 1 as it\'s the 1st unicast SD'
    s_id_unicast = int.from_bytes(data[8 + 2 : 8 + 4], "big", signed=False)
    assert s_id_unicast == 1
    settings.sd_session_id += 1

@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00703,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,PRS_SOMEIPSD_00419,PRS_SOMEIPSD_00156,PRS_SOMEIPSD_00161,PRS_SOMEIPSD_00162,PRS_SOMEIPSD_00163,PRS_SOMEIPSD_00164,PRS_SOMEIPSD_00845,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_send_subscribe(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    event_groups = [0x01, 0x02, 0x04]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02, 0x04'
    start = time.monotonic()
    for event_group in event_groups:
        utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x04'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    data3 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd3 = SD(data3[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id, sd3.entry_array[0].eventgroup_id]
    data = [data1, data2, data3]

    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, major_ver=0xfd)
        index +=1
    end = time.monotonic()
    assert end - start < settings.request_response_delay_min

@order(4)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00464")
def test_receive_initial_events(unicast_udp_fusion_sock):
    '''

    Tests whether initial events arrive after first Subscribe

    '''
    test_step = 'Wait for initial events'
    payload = bytearray([0x00, 0x00])
    data = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    test_step = 'Verify initial event'
    utils.verify_message(data, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload), iface_ver=0xfd)

@order(5)
def test_expect_no_notification(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock, multicast_sd_sock):
    '''
    Test Design
    -----------

    Expect that event/field notifications from radar do not arrive after being previously subscribed.
    Sending first a find service with reboot so that event do not arrive
    '''

    test_step = "Simulate reboot by sending find service with smaller session id"
    send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfd, minor_ver=0xffffffff, ses_id=1)
    # Note, this sleep gives time for the findservice to arrive and be proccesed correctly by the server
    # If this sleep is removed then the following brake event will arrive at 0.001s after find service is sent
    time.sleep(0.1)
    test_step = 'Test that events notifications from eventgroup:0x1,0x2,0xbbc do not arrive'

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)

    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)

@order(6)
def test_subscribe_after_reboot1(multicast_sd_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Send find again, then expect an offer after that subscribe with ttl 0xFFFFFF according to PRS_SOMEIPSD_00368
    '''
    test_step = "Send new find service with session id 2"
    send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfd, minor_ver=0xffffffff, ses_id=2)

    test_step = "Expect offer service"
    data = utils.get_sd_ignore_type(multicast_sd_sock, [0x0])
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfd, minor_ver=0x01)

    test_step = "Send subscribe with TTL set to 0xFFFFFF"
    event_groups = [0x01, 0x02, 0x04]
    for event_group in event_groups:
        utils.send_subscribe(event_group, 0xFFFFFF, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x04'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    data3 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd3 = SD(data3[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id, sd3.entry_array[0].eventgroup_id]
    data = [data1, data2, data3]

    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, major_ver=0xfd, ttl=0xFFFFFF)
        index +=1

@order(7)
def test_initial_event_after_reboot1(unicast_udp_fusion_sock):
    '''

    Tests whether initial events arrive after first simulated reboot of client

    '''
    test_step = 'Wait for initial events'
    payload = bytearray([0xff, 0xff])
    data = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    test_step = 'Verify initial event'
    utils.verify_message(data, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload), iface_ver=0xfd)

@order(8)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00386,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_expect_no_notification_ttl_ffffff(unicast_udp_fusion_sock, multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Tests following PRS partially
    PRS_SOMEIPSD_00386 - If TTL is set to 0xFFFFFF, the Subscribe Eventgroup shall be considered valid until next reboot
    '''

    test_step = "Simulate reboot by sending find service with smaller session id"
    send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfd, minor_ver=0xffffffff, ses_id=1)
    # Note, this sleep gives time for the findservice to arrive and be proccesed correctly by the server
    # If this sleep is removed then the following brake event will arrive at 0.001s after find service is sent
    time.sleep(0.1)
    test_step = 'Test that events notifications from eventgroup:0x1,0x2,0xbbc do not arrive'

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)

    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)

@order(9)
def test_subscribe_after_reboot2(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Send find again, then expect an offer after that subscribe with ttl 0xFFFFFF according to PRS_SOMEIPSD_00368
    '''
    test_step = "Send new find service with session id 2"
    send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfd, minor_ver=0xffffffff, ses_id=2)

    test_step = "Expect offer service"
    data = utils.get_sd_ignore_type(multicast_sd_sock, [0x0])
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfd, minor_ver=0x01)

    test_step = "Send subscribe with TTL set to 0xFFFFFF"
    event_groups = [0x01, 0x02, 0x04]
    for event_group in event_groups:
        utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x04'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    data3 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd3 = SD(data3[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id, sd3.entry_array[0].eventgroup_id]
    data = [data1, data2, data3]

    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, major_ver=0xfd)
        index +=1

@order(10)
def test_initial_event_after_reboot2(unicast_udp_fusion_sock):
    '''

    Tests whether initial events arrive after first simulated reboot of client

    '''
    test_step = 'Wait for initial events'
    payload = bytearray([0xff, 0xff])
    data = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    test_step = 'Verify initial event'
    utils.verify_message(data, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload), iface_ver=0xfd)

@order(11)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00040,PRS_SOMEIP_00042,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00932,PRS_SOMEIP_00183,SWS_CM_10291__SOMEIP,SWS_CM_80025__SOMEIP,SWS_CM_10323__SOMEIP,SWS_CM_10289__SOMEIP,SWS_CM_80023__SOMEIP,SWS_CM_10321__SOMEIP,SWS_CM_80027__SOMEIP,PRS_SOMEIP_00139,PRS_SOMEIP_00053,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_notify(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0xbbc'
    print(test_step)
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x04])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfa])
    payload3 = bytearray([0xff, 0xff])

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    assert data1.session_id == 0
    print(repr(data1))
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1), iface_ver=0xfd)
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    print(repr(data1))
    assert data1.session_id == 0
    test_step = 'Verify Notification message 0x02'
    utils.verify_message(data1, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload2), iface_ver=0xfd)
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    print(repr(data1))
    assert data1.session_id == 0
    test_step = 'Verify Notification message 0xbbc'
    utils.verify_message(data1, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload3), iface_ver=0xfd)

@order(12)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,TPS_MANI_03041__SOMEIP_00001")
def test_send_unSubscribe(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends Unsubscribe and test to see if notifications stop
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x2,0x4'
    print(test_step)
    utils.send_subscribe(0x01, 0, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_udp_fusion_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x02, 0, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_udp_fusion_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x04, 0, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_udp_fusion_sock)  # ttl = 0 is unsubscribe
    test_step = 'Expect NO Notifications'
    print(test_step)
    with pytest.raises(socket.timeout):
        control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
        assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
        pytest.fail("Unexpected notification arrived after Stop Subscribe")



@order(13)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIPSD_00845,TPS_MANI_03042__SOMEIP_00001")
def test_send_subscribe_again(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe again to Event Groups, waits for Subscribe ACK
    '''
    event_groups = [0x01, 0x02, 0x04]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02, 0x04'
    for event_group in event_groups:
        utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x04'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    data3 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd3 = SD(data3[len(SOMEIP()):len(data1)])

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id, sd3.entry_array[0].eventgroup_id]
    data = [data1, data2, data3]

    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, major_ver=0xfd)
        index +=1

@order(14)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00703")
def test_receive_initial_events_again(unicast_udp_fusion_sock):
    '''

    Tests whether initial events arrive after a second Subscribe

    '''
    test_step = 'Wait for initial events'
    payload = bytearray([0xff, 0xff])
    front_object_distance = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    test_step = 'Verify Notification message 0xbbc'
    utils.verify_message(front_object_distance, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload), iface_ver=0xfd)


@order(15)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00943,TPS_MANI_03051__SOMEIP_00001")
def test_notify_again(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0xbbc'
    print(test_step)
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x07])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xf7])
    payload3 = bytearray([0xff, 0xff])

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    print(repr(data1))
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1), iface_ver=0xfd)
    control_channel.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    print(repr(data1))
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload2), iface_ver=0xfd)
    control_channel.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    print(repr(data1))
    test_step = 'Verify Notification message 0xbbc'
    utils.verify_message(data1, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload3), iface_ver=0xfd)

@order(16)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_unSubscribe_before_s2s(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe to stop someip based notifications before 2s2 test
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x2,0x4'
    print(test_step)
    utils.send_subscribe(0x01, 0, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_udp_fusion_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x02, 0, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_udp_fusion_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x04, 0, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_udp_fusion_sock)  # ttl = 0 is unsubscribe

@order(17)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe_s2s(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe again to Event Groups, waits for Subscribe ACK
    '''
    test_step = 'Send Subscribe eventgroup 0x07'
    utils.send_subscribe(0x07, 23, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_sd_sock)

    test_step = 'Receive Subscribe Ack eventgroup 0x07'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    assert (sd1.entry_array[0].eventgroup_id == 0x07)
    test_step = 'Verify Subscribe Ack event_group 0x07'
    print(test_step )
    utils.verify_subscribeAck(data1, 0x07, settings, major_ver=0xfd)


@order(18)
@tests("SC_DSOMEIP_LIB,SWS_CM_80026__SOMEIP,SWS_CM_80023__SOMEIP")
def test_notify_s2s(unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for s2s event notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x03'
    print(test_step)
    control_channel.send_message(TestCommand.SEND_S2S_EVENT)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_S2S_EVENT
    data1_raw = utils.get_message_raw(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    event1 = int.from_bytes(data1_raw[2:4], byteorder='big', signed=False)
    assert (event1 == 0x8003)

    payload1 = bytearray([0x00, 0x00])

    # Verify counter of 0x03 event (counter should increase)
    msgLen = len(payload1)
    event1Payload = data1_raw[8:(8+msgLen)]
    assert (len(event1Payload) == len(payload1))
    event1Counter = bytes(event1Payload)[0]
    assert (event1Counter > settings.event1Counter)
    payload1[0] = event1Counter

    test_step = 'Verify Notification message of s2s'
    print(test_step)
    utils.verify_s2s_message(data1_raw, utils.someip_msg_info(0x8003, None, None, None, payload1))


@order(19)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00842,PRS_SOMEIPSD_00472,PRS_SOMEIPSD_00126,PRS_SOMEIPSD_00127,PRS_SOMEIPSD_00128,PRS_SOMEIPSD_00129,PRS_SOMEIPSD_00845,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe_eventgroup_Nack(unicast_sd_sock):
    '''
    Test Design
    -----------
    Sends an invalid eventgroup to see if we get the SubscribeNack
    '''
    test_step = 'Send subscribe with unknown event group id: 0x23'
    print(test_step)
    utils.send_subscribe(0x23, 23, utils.protocol_type.UDP, settings, major_ver=0xfd, sock=unicast_sd_sock)
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    utils.verify_subscribeAck(data, 0x23, settings, ttl=0, major_ver=0xfd)

    test_step = 'Send offer with unknown service id: 0x0010'
    print(test_step)
    send_invalid_subscribe(0x01, 23, utils.protocol_type.UDP, settings, srv_id=0x0010)
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    utils.verify_subscribeAck(data, 0x01, settings, ttl=0, srv_id=0x0010)

    test_step = 'Send offer with unknown instance id: 0x0014'
    print(test_step)
    send_invalid_subscribe(0x01, 23, utils.protocol_type.UDP, settings, inst_id=0x0014)
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    utils.verify_subscribeAck(data, 0x01, settings, ttl=0, inst_id= 0x0014)

    test_step = 'Send offer with invalid major version: 3'
    print(test_step)
    send_invalid_subscribe(0x01, 23, utils.protocol_type.UDP, settings, major_ver = 0x0033)
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    utils.verify_subscribeAck(data, 0x01, settings, ttl=0, major_ver=0x0033)
