# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

"""
TestServer
"""
import time
# This acts in a similar way to radar, interacting with the fusion C++ application.

import os
import sys
import pytest
from enum import Enum

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *

from utils import serv_sock_utils
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Options_and_Entries_UDP_server():
    pass

class TestCommand(str, Enum):
    START_TEST = 'S'
    SEND_SUBSCRIBE = '1'
    SEND_UNSUBSCRIBE = '2'
    FIND_SERVICE = '3'
    EXIT = 'E'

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
    session_id = 0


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

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

def send_offerservice(protocol, settings, sock, ttl = 30, type = 0x01, session_id = None, major_ver = 1, minor_ver = 0):
    """
    Send OfferService.
    """

    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    if session_id != None :
        sip.session_id = session_id
        session_id +=1
    if 'sd_session_id' in dir(settings):
        settings.sd_session_id += 1
        sip.session_id = settings.sd_session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_Service()
    ea.type = type
    ea.index_1=0x0   #Index into array of options for first option run
    ea.n_opt_1=0x1   #Length of first option run
    ea.index_2=0x3   #Index into array of options for second option run
    ea.n_opt_2=0x0   #Length of second option run
    ea.srv_id = 0x0063
    ea.inst_id = 0x0013
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.minor_ver = minor_ver

    sd = SD()

    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.RADAR_IP
    oa.l4_proto = 17    #UDP
    oa.port = network_settings.UDP_RADAR_PORT
    
    sd.set_optionArray(oa)
    
        

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.flags += 32  # Explicit Initial Data Control Flag 
    sd.set_entryArray(ea)

    offer = sip/sd

    print('\nSending offer service...')
    message = bytes(offer)
    sock.sendto(message,(network_settings.MULTICAST_GROUP,network_settings.SD_PORT))
    if session_id != None :
        return session_id
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00834,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    test_step = 'Wait for fusion app to start'
    msg = control_channel.get_message(1)
    assert msg == TestCommand.START_TEST

    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data)

    test_step = 'Send Offer Service with second option run length set to 0 and option index set to 3'
    # If number of options is 0, option index value is ignored
    send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    # waiting for find service to find the proxy based on the offer above
    command = control_channel.get_message()
    assert TestCommand(command) == TestCommand.FIND_SERVICE
 

@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,SWS_CM_80027__SOMEIP,PRS_SOMEIPSD_00305,PRS_SOMEIPSD_00306,PRS_SOMEIPSD_00602,PRS_SOMEIPSD_00845,TPS_MANI_03007__SOMEIP_00001,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03052__SOMEIP_00001,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03008__SOMEIP_00001,TPS_MANI_03023__SOMEIP_00001,TPS_MANI_03024__SOMEIP_00001")
def test_subscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    msg = control_channel.get_message()
    assert msg == TestCommand.SEND_SUBSCRIBE

    expected_event_groups = {0x01, 0x03}
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        received_event_groups.add(event_group)
        test_step = 'Verify an Eventgroup Entry Type: Subscribe message for eventgroup '+hex(event_group)
        # check other fields except event group here:
        utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings, major_ver=1)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock, major_ver=1)
    assert expected_event_groups == received_event_groups # subs for all events received


@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,PRS_SOMEIP_00183,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_send_notification(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends notification on  UDP for the subscribed events and fields
    '''
    test_step = 'Send event 0x01 notification'    
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(5, 1)
    assert msg == payload[9:]

    test_step = 'Send event 0xbb8 notification'
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(4, 1)    
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value


@order(4)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00452,PRS_SOMEIPSD_00270,PRS_SOMEIPSD_00845,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_unsubscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for unsubscribe message
    '''
    test_step = 'Receive UnSubscribe'
    print(test_step)

    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    msg = control_channel.get_message()
    assert msg == TestCommand.SEND_UNSUBSCRIBE
    
    expected_event_groups = {0x01, 0x03}
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        test_step = 'Verify UnSubscribe message'
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_event_groups.add(event_group)
        # check other fields here:
        utils.verify_unsubscribe(data, event_group, utils.protocol_type.UDP, settings, major_ver=1)
    assert received_event_groups == expected_event_groups # all event subs received
