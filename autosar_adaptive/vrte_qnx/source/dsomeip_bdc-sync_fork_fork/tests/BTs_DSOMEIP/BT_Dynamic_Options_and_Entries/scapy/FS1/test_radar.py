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
class someip_dynamic_Options_and_Entries_UDP_client():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
    SEND_BRAKE_EVENT = '2'
    SEND_UPDATE_RATE = '3'
    EXIT = 'E'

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

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

def send_subscribe(eventGroup, ttl, settings, sock, options_runs={}, options = False, srv_id=0x0063, session_id = None, major_ver=0x01):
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
    ea.srv_id = srv_id
    ea.inst_id = 0x0013
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 8
    ea.cnt = 1
    ea.eventgroup_id = eventGroup

    oa = SDOption_IP4_EndPoint()
    oa.type = 4 #IP4 Endpoint
    oa.addr = network_settings.FUSION_IP
    oa.l4_proto = 17    #UDP
    oa.port = network_settings.UDP_FUSION_PORT
    ea.n_opt_1=0x1

    sd = SD()

    # Different values will be set for the options that are referenced by the entries 
    # The goal is to verify if sd messages are accepted and processed with option run length set to zero and option index not set to zero
    for key in options_runs.keys():
        if key == 'FOR':                         #First Option Run
            ea.index_1=options_runs[key][0]      #Index into array of options for first option run
            ea.n_opt_1=options_runs[key][1]      #Length of first option run
        elif key == 'SOR':                       #Second Option Run
            ea.index_2=options_runs[key][0]      #Index into array of options for second option run
            ea.n_opt_2=options_runs[key][1]      #Length of second option run

    # We have to verify both the case in which the length of optionArray is 0 and the case in which it has set at least one option
    if options == True:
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
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00310,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03015,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_offerservice(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    command = control_channel.get_message()
    assert TestCommand(command) == TestCommand.START

    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    command = control_channel.get_message()
    assert TestCommand(command) == TestCommand.SEND_OFFER
   
    data = utils.get_sd(multicast_sd_sock)   
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver=1, minor_ver=0x0)	


@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,PRS_SOMEIPSD_00834,TPS_MANI_03041__SOMEIP_00001")
def test_send_subscribe(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups 0x01, 0x03 and waits for Subscribe ACK
    '''
    event_groups = [0x01, 0x03]
    test_step = 'Send Subscribe with option run length set to 0 and option index different from 0'
    #In the positive case when sending subscribe with no_options = 0, option index value is ignored, the response to the SUBSCRIBE msg is a Subscribe ACK.
    options_runs = {'FOR': (0, 1), 'SOR': (3, 0)}
    for event_group in event_groups:
        send_subscribe(event_group, 23, settings, unicast_sd_sock, options_runs, True)

    test_step = 'Receive Subscribe Ack eventgroup 0x01, 0x03'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])

    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id]
    data = [data1, data2]

    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Ack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, major_ver=1)
        index +=1


@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00030,PRS_SOMEIP_00034,PRS_SOMEIP_00040,PRS_SOMEIP_00042,PRS_SOMEIP_00046,PRS_SOMEIP_00703,PRS_SOMEIP_00051,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00183,PRS_SOMEIP_00940,PRS_SOMEIPSD_00484,PRS_SOMEIPSD_00801,PRS_SOMEIPSD_00802,SWS_CM_80027__SOMEIP,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03050__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001,TPS_MANI_03009,TPS_MANI_03049")
def test_notify(multicast_sd_sock, unicast_udp_fusion_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
   
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x00])
    payload2 = bytearray([0x00, 0x00, 0x03, 0xe8])
    
    data = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2) #flush the initial event

    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    command = control_channel.get_message()
    assert TestCommand(command) == TestCommand.SEND_BRAKE_EVENT
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify Notification message 0x01'
    utils.verify_message(data1, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1))

    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    command = control_channel.get_message()
    assert TestCommand(command) == TestCommand.SEND_UPDATE_RATE
    data3 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 2)
    test_step = 'Verify Notification message 0xBB8'
    utils.verify_message(data3, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload2))


@order(4)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00452,TPS_MANI_03041__SOMEIP_00001")
def test_send_unSubscribe(multicast_sd_sock, unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe and test to see if notifications stop
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    utils.send_subscribe(0x01, 0, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe
    utils.send_subscribe(0x03, 0, utils.protocol_type.TCP, settings, sock=unicast_sd_sock)  # ttl = 0 is unsubscribe


@order(5)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,PRS_SOMEIPSD_00834,TPS_MANI_03041__SOMEIP_00001")
def test_send_subscribe_negative_case(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------
    
    Sends Subscribe to Event Groups 0x01, 0x03 with length of optionArray diffferent from 0 
    '''
    event_groups = [0x01, 0x03]
    test_step = 'Send Subscribe with option run length set to 0, option index and length of optionArray different from 0'
    #In the negative case when sending subscribe with no_options = 0, option_index != 0 and length of options array != 0, the response to the SUBSCRIBE msg is a SUBSCRIBE_NACK.
    options_runs = {'FOR': (0, 0), 'SOR': (3, 0)}
    for event_group in event_groups:
        send_subscribe(event_group, 23, settings, unicast_sd_sock, options_runs, True)

    test_step = 'Receive Subscribe Nack eventgroup 0x01, 0x03'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])

    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id]
    data = [data1, data2]

    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Nack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, ttl = 0, major_ver=1)
        index +=1


@order(6)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,PRS_SOMEIPSD_00834,TPS_MANI_03041__SOMEIP_00001")
def test_send_subscribe_negative_case2(unicast_sd_sock, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------
    
    Sends Subscribe to Event Groups 0x01, 0x03 with length of optionArray 0 
    '''
    event_groups = [0x01, 0x03]
    test_step = 'Send Subscribe with option run length set to 0, option index different from 0 and length of options array 0'
    #In the negative case when sending subscribe with no_options = 0, option_index != 0 and length of options array 0, the response to the SUBSCRIBE msg is a SUBSCRIBE_NACK.
    options_runs = {'FOR': (0, 0), 'SOR': (3, 0)}
    for event_group in event_groups:
        send_subscribe(event_group, 23, settings, unicast_sd_sock, options_runs)

    test_step = 'Receive Subscribe Nack eventgroup 0x01, 0x03'
    data1 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd1 = SD(data1[len(SOMEIP()):len(data1)])
    data2 = utils.get_sd_ignore_type(unicast_sd_sock, [0x01])
    sd2 = SD(data2[len(SOMEIP()):len(data1)])

    data_events = [sd1.entry_array[0].eventgroup_id, sd2.entry_array[0].eventgroup_id]
    data = [data1, data2]

    index = 0
    for event_group in event_groups:
        assert (event_group in data_events)
        test_step = 'Verify Subscribe Nack event_group '+hex (event_group)
        print(test_step + ' at index '+str(data_events.index(event_group)))
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings, ttl = 0, major_ver=1)
        index +=1