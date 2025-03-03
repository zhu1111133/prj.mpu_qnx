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
import time

# Common network settings for radar/fusion
import network_settings.multiple_machines
from utils import serv_sock_utils
from enum import Enum

import socket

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
    START_CLIENT = '1'
    SEND_SUBSCRIBE = '2'
    SEND_UNSUBSCRIBE = '3'
    RECEIVED_OFFER = '4'
    EXIT_CLIENT = '5'
    START_SERVER = 'S',
    SEND_BRAKE_EVENT = '6'
    SEND_PARKING_BRAKE_EVENT = '7'
    SEND_UPDATE_RATE = '8'
    SEND_FRONT_OBJECT_DISTANCE = '9'
    SEND_OFFER = 'O'
    SEND_TP = 'T'
    GET_SUBSCRIPTION_STATE = 'S'
    IS_SUBSCRIBED = 'Y'
    NOT_SUBSCRIBED = 'N'
    EXIT_SERVER = 'E'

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

def verify_session_id():
    assert settings.session_id_sd_unicast_receive != settings.session_id_sd_unicast_send
    assert settings.session_id_sd_unicast_receive != settings.session_id_sd_multicast_receive
    assert settings.session_id_sd_unicast_receive != settings.session_id_sd_multicast_send
    assert settings.session_id_sd_unicast_send != settings.session_id_sd_multicast_receive
    assert settings.session_id_sd_unicast_send != settings.session_id_sd_multicast_receive
    assert settings.session_id_sd_multicast_send != settings.session_id_sd_multicast_receive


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
    s.send_message(TestCommand.EXIT_CLIENT)
    assert s.get_message(1, 1) == TestCommand.EXIT_CLIENT
    del s

@pytest.fixture(name="control_channel_server", scope="module", autouse=True)
def fixture_control_channel_server():
    s = serv_sock_utils.ServSock('192.168.111.12', 31337)
    yield s
    s.send_message(TestCommand.EXIT_SERVER)
    assert s.get_message(1, 1) == TestCommand.EXIT_SERVER
    del s

def send_findservice_n_opt_2_wrong(protocol, settings, sock, wildcard=False):
    """
    Send FindService.
    """

    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    #sip.session_id = 1
    if 'sd_session_id' in dir(settings):
        settings.sd_session_id += 1
        sip.session_id = settings.sd_session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_Service()
    ea.type = 0x00  # Find
    ea.index_1 = 0x0
    ea.index_2 = 0x0
    ea.n_opt_2 = 0x0
    ea.srv_id = 0x0063
    ea.major_ver = 0x01
    if wildcard:
        ea.inst_id = 0xffff
        ea.ttl = 0xffffff
        ea.minor_ver = 0xffffffff
    else:
        ea.inst_id = 0x0013
        ea.ttl = 30
        ea.minor_ver = 0x00000000

    sd = SD()
    
    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.multiple_machines.RADAR_IP
    oa.l4_proto = 17  # UDP
    oa.port = network_settings.multiple_machines.UDP_RADAR_PORT
    ea.n_opt_1 = 0x1

    oa2 = SDOption_IP4_EndPoint()
    oa2.type = 20 #IP4 Multicast Option
    oa2.addr = network_settings.multiple_machines.RADAR_IP
    oa2.l4_proto = 17  # UDP
    oa2.port = network_settings.multiple_machines.UDP_RADAR_PORT2
    ea.n_opt_2 = 0x2
    sd.set_optionArray([oa, oa2])
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    find = sip/sd

    print('\nSending find service...')
    message = bytes(find)
    sock.sendto(message,(network_settings.multiple_machines.MULTICAST_GROUP,network_settings.multiple_machines.SD_PORT))



def send_TP_fragment(frag, settings, sock):
    message = bytes(frag)
    sock.sendto(message,(network_settings.multiple_machines.RADAR_IP,network_settings.multiple_machines.UDP_RADAR_PORT))    
    settings.next_someip_id += 1


def send_subscribe(eventGroup, ttl, settings, sock, srv_id=0x0063, session_id = None, major_ver=0x01):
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

    ea = SDEntry_EventGroup()
    ea.type = 0x06 #Subscribe
    ea.index_1=0x0
    ea.index_2=0x0
    # ea.n_opt_1=0x1
    ea.n_opt_2=0x0
    ea.srv_id = srv_id
    ea.inst_id = 0x0013
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 8
    ea.cnt = 1
    ea.eventgroup_id = eventGroup

    oa = SDOption_IP4_EndPoint()
    oa.type = 4 #IP4 Endpoint
    oa.addr = network_settings.multiple_machines.APP_FUSION_IP2
    sd = SD()

    oa.l4_proto = 17    #UDP
    oa.port = network_settings.multiple_machines.UDP_FUSION_PORT
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)
    
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.flags += 32  # Explicit Initial Data Control Flag 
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
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,PRS_SOMEIPSD_00360,PRS_SOMEIPSD_00380,PRS_SOMEIPSD_00361,PRS_SOMEIPSD_00453,PRS_SOMEIPSD_00529,PRS_SOMEIPSD_00256")
def test_receive_offerservice(multicast_sd_sock, unicast_sd_sock, multicast_udp_fusion_sock, control_channel_client, control_channel_server):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    test_step = 'Wait for client app to start'
    msg = control_channel_client.get_message()
    assert TestCommand(msg) == TestCommand.START_CLIENT

    test_step = 'Wait for server app to start'
    msg = control_channel_server.get_message()
    assert msg == TestCommand.START_SERVER
   
    control_channel_server.send_message(TestCommand.SEND_OFFER)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_OFFER
    print('\nwaiting to receive offer service message')

     # waiting for find service to find the proxy based on the offer above
    assert control_channel_client.get_message(1, 2) == TestCommand.RECEIVED_OFFER

    send_findservice_n_opt_2_wrong(utils.protocol_type.UDP, settings, multicast_sd_sock)    
    data = utils.get_sd_ignore_type(multicast_sd_sock, [0x00])
    someip = SOMEIP(data[0:len(SOMEIP())])
    # PRS_SOMEIPSD_00256, here session_id_sd_multicast_receive is equal tom someip.session_id
    # someip.session_id is then verified in utils.py: verify_offer() line 713
    # This PRS is also checked in Code Review test spec
    settings.session_id_sd_multicast_receive = someip.session_id
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)


@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,SWS_CM_10288,SWS_CM_10320,PRS_SOMEIPSD_00453,PRS_SOMEIPSD_00529")
def test_subscribe_fusion(multicast_udp_fusion_sock, unicast_udp_fusion_sock, unicast_sd_sock, control_channel_client, control_channel_server, multicast_sd_sock):
    '''
    Test Design
    -----------

    Send subscribe from fusion
    '''

    count = 1
    utils.get_sd_message_raw(multicast_sd_sock)
    settings.session_id_sd_multicast_receive += 1   
    try:
        while True:
            utils.get_sd_message_raw(multicast_sd_sock, 1)
            settings.session_id_sd_multicast_receive += 1  
            print("session_id_multicast_receive: ")
            print(settings.session_id_sd_multicast_receive)
            count += 1
    except socket.timeout:
        print(f'Flushed! {count}')

    # Send subscribe
    control_channel_client.send_message(TestCommand.SEND_SUBSCRIBE)
    msg = control_channel_client.get_message()
    assert msg == TestCommand.SEND_SUBSCRIBE

@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB")
def test_receive_initial_events(control_channel_client):
    '''
    Test Design
    -----------

    Verify Initial Events
    '''
    initial_events_list=[]
 
    payload_update_rate = bytearray([0x00, 0x00, 0x00, 0x00])
    payload_front_object_distance = bytearray([0x00, 0x00])

    data1 = control_channel_client.get_byte_array(4, 1)
    initial_events_list.append(data1)

    data2 = control_channel_client.get_byte_array(4, 1)
    initial_events_list.append(data2)

    test_step = 'Verify Initial Events for Update Rate'
    assert payload_update_rate in initial_events_list

    test_step = 'Verify Initial Events for Front object_distance'
    assert payload_front_object_distance in initial_events_list

@order(4)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,SWS_CM_10288,SWS_CM_80064,SWS_CM_10290,SWS_CM_10322,SWS_CM_80064,SWS_CM_80024,SWS_CM_80022,SWS_CM_10320,PRS_SOMEIPSD_00134,PRS_SOMEIPSD_00453,PRS_SOMEIPSD_00500,PRS_SOMEIP_00942,PRS_SOMEIP_00940,PRS_SOMEIPSD_00325,PRS_SOMEIPSD_00326,PRS_SOMEIPSD_00488,PRS_SOMEIPSD_00324,PRS_SOMEIPSD_00631")
def test_send_notification_3_unicast_1_multicast(multicast_udp_fusion_sock, unicast_udp_fusion_sock, unicast_sd_sock, control_channel_client, control_channel_server, multicast_sd_sock):
    '''
    Test Design
    -----------

    Send 3 unicast and 1 multicast notification
    '''
    subscribe_counter = 0
    subscribe_no = 150 # the maximum number of attempts to get the subscribes for eventgroups
    
    while subscribe_counter < subscribe_no:
        control_channel_client.send_message(TestCommand.GET_SUBSCRIPTION_STATE) #get the current subscription state
        msg = control_channel_client.get_message(1)
        if msg == TestCommand.IS_SUBSCRIBED: #if subscribed, then exit
            print('Subscribe confirmed')        
            break 
        else: #otherwise, wait for the subscribe to be done
            print('Still waiting for subscribe to be done...')
            time.sleep(0.1)
            subscribe_counter += 1
            
    assert msg == TestCommand.IS_SUBSCRIBED

    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfe])
    payload3 = bytearray([0x00, 0x00, 0x0, 0x00])
    payload4 = bytearray([0xff, 0xff])


    # Update Rate Unicast
    control_channel_server.send_message(TestCommand.SEND_UPDATE_RATE)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_UPDATE_RATE

    test_step = 'Verify Notification message 0x03 for FUSION_CLIENT'
    assert control_channel_client.get_byte_array(4, 1) ==  payload3[::-1]

    # Front Object Distance Unicast
    control_channel_server.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_FRONT_OBJECT_DISTANCE

    test_step = 'Verify Notification message 0xBBC for FUSION_CLIENT'
    assert int.from_bytes(control_channel_client.get_byte_array(2, 1), 'little', signed=False) == 0xffff

    # Parking Brake Event Unicast
    control_channel_server.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_PARKING_BRAKE_EVENT

    test_step = 'Verify Notification message 0x02 for FUSION_CLIENT'
    assert control_channel_client.get_byte_array(1, 1) == payload2[9:]

    # Brake Event Multicast
    control_channel_server.send_message(TestCommand.SEND_BRAKE_EVENT)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_BRAKE_EVENT

    test_step = 'Verify Notification message 0x01 for FUSION_CLIENT'
    assert control_channel_client.get_byte_array(5, 1) ==  payload1[9:]


@order(5)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,SWS_CM_10288,SWS_CM_80064,SWS_CM_10290,SWS_CM_10322,SWS_CM_80064,SWS_CM_80024,SWS_CM_80022,SWS_CM_10320,PRS_SOMEIPSD_00134,PRS_SOMEIPSD_00453,PRS_SOMEIPSD_00500,PRS_SOMEIP_00942,PRS_SOMEIP_00940,PRS_SOMEIPSD_00325,PRS_SOMEIPSD_00326,PRS_SOMEIPSD_00488,PRS_SOMEIPSD_00324,PRS_SOMEIPSD_00631")
def test_send_subscribe_scapy(multicast_udp_fusion_sock, unicast_udp_fusion_sock, unicast_sd_sock, control_channel_client, control_channel_server, multicast_sd_sock):
    '''
    Test Design
    -----------

    Send subscribe from scapy
    '''
    event_groups = [0x01, 0x02, 0x04]
    test_step = 'Send Subscribe eventgroup 0x01, 0x02, 0x04'
    for event_group in event_groups:
        send_subscribe(event_group, 23, settings, unicast_sd_sock)
        settings.session_id_sd_unicast_send += 1

    data = utils.get_sd(unicast_sd_sock)
    someip = SOMEIP(data[0:len(SOMEIP())])
    test_step = 'Assert session_id for first sd unicast message received'
    assert someip.session_id == settings.session_id_sd_unicast_receive
    settings.session_id_sd_unicast_receive +=1 

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x02, 0x04'
    data1 = utils.get_sd(unicast_sd_sock)
    someip = SOMEIP(data1[0:len(SOMEIP())])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    assert someip.session_id == settings.session_id_sd_unicast_receive
    settings.session_id_sd_unicast_receive +=1 

    data2 = utils.get_sd(unicast_sd_sock)
    someip = SOMEIP(data2[0:len(SOMEIP())])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])
    assert someip.session_id == settings.session_id_sd_unicast_receive
    settings.session_id_sd_unicast_receive +=1 

    data4 = utils.get_sd(unicast_sd_sock)
    someip = SOMEIP(data4[0:len(SOMEIP())])
    sd4 = SD(data4[len(SOMEIP()):len(data1)])
    assert someip.session_id == settings.session_id_sd_unicast_receive
    settings.session_id_sd_unicast_receive +=1 

    # Subscribe Acks don't come in a particular order
    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id, sd4.entry_array[0].eventgroup_id]
    data = [data1, data2, data4]

    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck_multicast(data[data_events.index(event_group)], event_group, settings)
        index +=1

    # Send subscribe separately for eventgroup 0x03 because it is always unicast
    test_step = 'Send Subscribe eventgroup 0x03'
    send_subscribe(0x03, 23, settings, unicast_sd_sock)
    settings.session_id_sd_unicast_send += 1

    data3 = utils.get_sd(unicast_sd_sock)
    someip = SOMEIP(data3[0:len(SOMEIP())])
    assert someip.session_id == settings.session_id_sd_unicast_receive
    settings.session_id_sd_unicast_receive +=1 

    # Verify subscribe for eventgroup 0x03
    utils.verify_subscribeAck(data3, 0x03, settings)


@order(6)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB")
def test_receive_initial_events_again(unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Verify Initial Events
    '''
    count = 0 # Number of Initial Events
    payload_front_object_distance = bytearray([0xff, 0xff])
    payload_update_rate = bytearray([0x00, 0x00, 0x00, 0x00])

    try:
        while True:
            data =  utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
            count +=1
            if data.event_id == 0xbbc:
                # Verify Initial Events for Front Object Distance
                utils.verify_message(data, utils.someip_msg_info(data.event_id, 0x00, 0, 0x02, payload_front_object_distance))
            else:
                # Verify Initial Events for Update Rate
                utils.verify_message(data, utils.someip_msg_info(data.event_id, 0x00, 0, 0x02, payload_update_rate))
    except socket.timeout:
        print(f'Number of Initial Events: {count}')

    assert count == 2 # Expected 2 Initial Events
    
@order(7)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,SWS_CM_10288,SWS_CM_80064,SWS_CM_10290,SWS_CM_10322,SWS_CM_80064,SWS_CM_80024,SWS_CM_80022,SWS_CM_10320,PRS_SOMEIPSD_00134,PRS_SOMEIPSD_00453,PRS_SOMEIPSD_00500,PRS_SOMEIP_00942,PRS_SOMEIP_00940,PRS_SOMEIPSD_00325,PRS_SOMEIPSD_00326,PRS_SOMEIPSD_00488,PRS_SOMEIPSD_00324,PRS_SOMEIPSD_00631")
def test_send_notification_3_multicast_1_unicast(multicast_udp_fusion_sock, unicast_udp_fusion_sock, unicast_sd_sock, control_channel_client, control_channel_server, multicast_sd_sock):
    '''
    Test Design
    -----------

    Send 3 multicast and 1  unicast notification
    '''

    #Flush Multicast first event
    count = 0
    try:
        while True:
            utils.get_message(multicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
            count += 1
    except socket.timeout:
        print(f'Flushed! {count}')

    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x03])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfb])
    payload3 = bytearray([0x00, 0x00, 0x13, 0x88])
    payload4 = bytearray([0xff, 0xff])

    #Brake Event Multicast
    control_channel_server.send_message(TestCommand.SEND_BRAKE_EVENT)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(multicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1))

    test_step = 'Verify Notification message 0x01 for FUSION_CLIENT'
    assert control_channel_client.get_byte_array(5, 1) ==  payload1[9:]

    #Parking Brake Event Multicast
    control_channel_server.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data2 = utils.get_message(multicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify Notification message 0x02'
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload2))

    test_step = 'Verify Notification message 0x02 for FUSION_CLIENT'
    assert control_channel_client.get_byte_array(1, 1) == payload2[9:]

    # Update Rate Unicast
    control_channel_server.send_message(TestCommand.SEND_UPDATE_RATE)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_UPDATE_RATE
    data3 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = "Verify Notification 0xbb8"
    utils.verify_message(data3, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload3))

    test_step = 'Verify Notification message  for FUSION_CLIENT'
    assert control_channel_client.get_byte_array(4, 1) ==  payload3[::-1]

    # Front Object Distance Multicast
    control_channel_server.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data4 = utils.get_message(multicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify Notification message 0xBBC'
    utils.verify_message(data4, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload4))

    test_step = 'Verify Notification message 0xBBC for FUSION_CLIENT'
    assert int.from_bytes(control_channel_client.get_byte_array(2, 1), 'little', signed=False) == 0xffff



@order(8)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,SWS_CM_10288,SWS_CM_10320,PRS_SOMEIPSD_00453,PRS_SOMEIPSD_00529")
def test_send_notification_again_1_multicast_3_unicast(multicast_udp_fusion_sock, unicast_udp_fusion_sock, unicast_sd_sock, control_channel_client, control_channel_server, multicast_sd_sock, multicast2):
    '''
    Test Design
    -----------

    Sends again 3 multicast notification and 1 unicast notification after unsubscibe for FUSION_CLIENT
    '''

    control_channel_client.send_message(TestCommand.SEND_UNSUBSCRIBE)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_UNSUBSCRIBE
    time.sleep(0.2)

    unsubscribe_counter = 0
    unsubscribe_no = 150 # the maximum number of attempts to get the unsubscribes for eventgroups
    
    while unsubscribe_counter < unsubscribe_no:
        control_channel_client.send_message(TestCommand.GET_SUBSCRIPTION_STATE) #get the current subscription state
        msg = control_channel_client.get_message(1)
        if msg == TestCommand.NOT_SUBSCRIBED: #if unsubscribed, then exit
            print('Subscribe confirmed')        
            break 
        else: #otherwise, wait for the unsubscribe to be done
            print('Still waiting for subscribe to be done...')
            time.sleep(0.1)
            unsubscribe_counter += 1
            
    assert msg == TestCommand.NOT_SUBSCRIBED

    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x06])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xf8])
    payload3 = bytearray([0x00, 0x00, 0x1f, 0x40])
    payload4 = bytearray([0xff, 0xff])

    # Brake Event Multicast
    control_channel_server.send_message(TestCommand.SEND_BRAKE_EVENT)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(multicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1))

    # Parking Brake Event Unicast
    control_channel_server.send_message(TestCommand.SEND_PARKING_BRAKE_EVENT)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_PARKING_BRAKE_EVENT
    data2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify Notification message 0x02'
    utils.verify_message(data2, utils.someip_msg_info(0x02, 0x00, 0, 0x02, payload2))

    # Update Rate Unicast
    control_channel_server.send_message(TestCommand.SEND_UPDATE_RATE)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_UPDATE_RATE
    data3 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = "Verify Notification 0xbb8"
    utils.verify_message(data3, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload3))

    # Front Object Distance Unicast
    control_channel_server.send_message(TestCommand.SEND_FRONT_OBJECT_DISTANCE)
    command = control_channel_server.get_message()
    assert TestCommand(command) == TestCommand.SEND_FRONT_OBJECT_DISTANCE
    data4 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify Notification message 0xBBC'
    utils.verify_message(data4, utils.someip_msg_info(0xbbc, 0x00, 0, 0x02, payload4))

    # Verify if session_ids have different values that implies are kept separately for every peer to peer relation
    verify_session_id()

    test_step = 'Verify if messages on the wrong port from Multicast Option dont arrive'
    print(test_step)
    multicast2.settimeout(3)
    with pytest.raises(socket.timeout):
        data = multicast2.recv(4096)


@order(9)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00740")
def test_send_tp_udp_message_method(unicast_udp_fusion_sock, control_channel_client):
    '''
    Test Design
    -----------

    SOME/IP-TP segment reassembly of the same Message ID from different clients is supported.
    Send a "TP-UDP message" from Fusion(client)/Fusion(scapy client) and check the contents of the received message with Radar(server).
    '''

    test_step = 'Send Request for Adjust Method Call'
    m_id_1 = 0x0fa1 # Adjust1 Method Call
    m_id_2 = 0x0fa2 # Adjust2 Method Call
    c_id = 0xb00

    payload1 = bytearray([0x00,0x0f,0xa0,0x10,#length all
                        0x13,0x23,0x33,0x43,  #target_position.x
                        0x11,0x21,0x31,0x41,  #target_position.y
                        0x12,0x22,0x32,0x42,  #target_position.z
                        0x00,0x0f,0xa0,0x00]) #data length

    for count in range(0x0fa000):
        payload1.append(0x55)  # data=0x55

    data1 = utils.create_message(utils.someip_msg_info(m_id_1, c_id, settings.session_id, 0x20, payload1))

    session_ID = settings.session_id
    # send only first 3 TP fragments of first message
    nr_of_frags = 0
    for frag in data1:
        if nr_of_frags >= 3:
            break
        send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    # send complete second TP message
    payload2 = bytearray([0x00,0x00,0x40,0x10,
                        0x10,0x20,0x30,0x40,
                        0x11,0x21,0x31,0x41,
                        0x12,0x22,0x32,0x42,
                        0x00,0x00,0x40,0x00])

    for count in range(16384):
        payload2.append(0xAA)  # data=0xAA

    data2 = utils.create_message(utils.someip_msg_info(m_id_2, c_id, settings.session_id, 0x20, payload2))

    control_channel_client.send_message(TestCommand.SEND_TP)
    command = control_channel_client.get_message()
    assert TestCommand(command) == TestCommand.SEND_TP
    # Wait some time after send the TP message from Fusion
    time.sleep(0.2)
    
    utils.send_message(data2, utils.protocol_type.TP_UDP, settings, unicast_udp_fusion_sock)
    # Wait some time after send the TP message from Scapy
    time.sleep(0.2)
    settings.session_id = session_ID
    nr_of_frags = 0
    for frag in data1:
        if nr_of_frags >= 3:
            utils.send_TP_fragment(frag, settings, unicast_udp_fusion_sock)
        nr_of_frags += 1

    test_step = 'Receive Response back'
    r1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 100)
    r2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 100)
    test_step = 'Verify Response TP message'
    payload = bytearray([0x01])    # response data(Expected value: 0x01)

    if r1 is not None:
        if r1.method_id == m_id_1:
            utils.verify_message(r1, utils.someip_msg_info(m_id_1, c_id, settings.session_id, 0x80, payload))
        else:
            utils.verify_message(r1, utils.someip_msg_info(m_id_2, c_id, settings.session_id, 0x80, payload))

    if r2 is not None:
        if r2.method_id == m_id_1:
            utils.verify_message(r2, utils.someip_msg_info(m_id_1, c_id, settings.session_id, 0x80, payload))
        else:
            utils.verify_message(r2, utils.someip_msg_info(m_id_2, c_id, settings.session_id, 0x80, payload))

    else:
        pytest.fail("Verify response failed due to missing or incomplete received TP message")

