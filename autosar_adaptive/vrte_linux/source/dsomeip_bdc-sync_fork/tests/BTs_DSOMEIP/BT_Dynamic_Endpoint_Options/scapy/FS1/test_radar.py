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

import pytest

# Common network settings for radar/fusion
import network_settings

import socket

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Endpoint_Options_radar():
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


@pytest.fixture(name="unicast_udp_radar_sock3", scope="module")
def fixture_unicast_udp_radar_sock3():
    sock = sockets.udp_socket_class(network_settings.udp_radar_address3)
    yield sock.socket
    del sock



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
    if wildcard:
        ea.inst_id = 0xffff
        ea.major_ver = 0xff
        ea.ttl = 0xffffff
        ea.minor_ver = 0xffffffff
    else:
        ea.inst_id = 0x0013
        ea.major_ver = 0x01
        ea.ttl = 30
        ea.minor_ver = 0x00000000

    sd = SD()

    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.RADAR_IP
    oa.l4_proto = 17  # UDP
    oa.port = network_settings.UDP_RADAR_PORT
    ea.n_opt_1 = 0x1

    oa2 = SDOption_IP4_EndPoint()
    oa2.addr = network_settings.RADAR_IP
    oa2.l4_proto = 17  # UDP
    oa2.port = network_settings.UDP_RADAR_PORT2
    ea.n_opt_2 = 0x2
    sd.set_optionArray([oa, oa2])
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    find = sip/sd

    print('\nSending find service...')
    message = bytes(find)
    sock.sendto(message,(network_settings.MULTICAST_GROUP,network_settings.SD_PORT))


# ------------------------------------------------------------------------------
#                                 Tests
# ------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00251,PRS_SOMEIPSD_00250,PRS_SOMEIPSD_00259,PRS_SOMEIPSD_00540,PRS_SOMEIPSD_00151,PRS_SOMEIPSD_00152,PRS_SOMEIPSD_00153,PRS_SOMEIPSD_00154,PRS_SOMEIPSD_00156,PRS_SOMEIPSD_00160,PRS_SOMEIPSD_00161,PRS_SOMEIPSD_00162,PRS_SOMEIPSD_00163,PRS_SOMEIPSD_00164,PRS_SOMEIPSD_00262,PRS_SOMEIPSD_00264,PRS_SOMEIPSD_00265,PRS_SOMEIPSD_00355,PRS_SOMEIPSD_00356,PRS_SOMEIPSD_00357,PRS_SOMEIPSD_00358,PRS_SOMEIPSD_00826,PRS_SOMEIPSD_00360,PRS_SOMEIPSD_00380,PRS_SOMEIPSD_00361,PRS_SOMEIPSD_00417,PRS_SOMEIPSD_00420,PRS_SOMEIPSD_00421,PRS_SOMEIPSD_00157,PRS_SOMEIPSD_00600,PRS_SOMEIPSD_00601,PRS_SOMEIPSD_00602,PRS_SOMEIPSD_00603,PRS_SOMEIPSD_00268,PRS_SOMEIPSD_00529")
def test_receive_offerservice_and_test_unicast_offerservice(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    test_step = 'Send Find Service to get Offer Service on unicast'
    test_step = "In the 'send_findservice' function, port used to send the message is SD_PORT" 
    test_step = "In the 'send_findservice' function, second Enpoint Options has wrong port"
    send_findservice_n_opt_2_wrong(utils.protocol_type.UDP, settings, multicast_sd_sock)
    start = time.monotonic()
    test_step = 'Receive Offer Service on multicast'
    test_step = "In the 'get_sd' sd_sock_multicast is used as input which use SD_PORT" 
    data = utils.get_sd_ignore_type(multicast_sd_sock, [0x00])
    test_step = 'Verify Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP)
    s_id_multicast = int.from_bytes(data[8 + 2 : 8 + 4], "big", signed=False)
    test_step = 'Verify Offer Service multicast session ID - shall increment by 1'
    data = utils.get_sd(multicast_sd_sock)
    new_s_id_multicast = int.from_bytes(data[8 + 2 : 8 + 4], "big", signed=False)
    assert new_s_id_multicast == (s_id_multicast + 1)

    test_step = 'Receive Offer Service on unicast'
    test_step = "In the 'get_sd' sd_sock_unicast is used as input which use SD_PORT"
    data = utils.get_sd(unicast_sd_sock)
    end = time.monotonic()
    test_step = 'Verify timing of Unicast Offer if it corespond with model configuration'
    assert end - start + settings.margin_error > settings.request_response_delay_min and end - start - settings.margin_error < settings.request_response_delay_max
    test_step = 'Verify Offer Service unicast session ID - shall start with 1 as it\'s the 1st unicast SD'
    s_id_unicast = int.from_bytes(data[8 + 2 : 8 + 4], "big", signed=False)
    assert s_id_unicast == 1
    settings.session_id += 1

@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00443,PRS_SOMEIPSD_00446,PRS_SOMEIPSD_00449,PRS_SOMEIPSD_00703,PRS_SOMEIPSD_00462,PRS_SOMEIPSD_00465,PRS_SOMEIPSD_00419,PRS_SOMEIPSD_00156,PRS_SOMEIPSD_00161,PRS_SOMEIPSD_00162,PRS_SOMEIPSD_00163,PRS_SOMEIPSD_00164")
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
        utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)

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
        utils.verify_subscribeAck(data[data_events.index(event_group)], event_group, settings)
        index +=1
    end = time.monotonic()
    assert end - start < settings.request_response_delay_min


@order(3)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00529")
def test_notify(unicast_udp_fusion_sock, unicast_udp_radar_sock3):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1,0x2,0x3,0x4'
    print(test_step)
    data1 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    data2 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    data3 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    data4 = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)

    # Events and Field Notification don't come in a particular order
    data_events = [data1.event_id, data2.event_id, data3.event_id, data4.event_id]
    data = [data1, data2, data3, data4]

    events = [0x01, 0x02, 0xbbc]
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    payload2 = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    payload3 = bytearray([0xff, 0xff])
    payload = [payload1, payload2, payload3]

    # Initialize counter of 0x01 event (exact counter depend on timing of subscribe)
    assert (0x01 in data_events)
    event1Payload = data[data_events.index(0x01)].payload
    assert (len(event1Payload) == len(payload1))
    settings.event1Counter = bytes(event1Payload)[13]
    payload1[13] = settings.event1Counter

    # Initialize counter of 0x02 event (exact counter depend on timing of subscribe)
    assert (0x02 in data_events)
    event2Payload = data[data_events.index(0x02)].payload
    assert (len(event2Payload) == len(payload2))
    settings.event2Counter = bytes(event2Payload)[9]
    payload2[9] = settings.event2Counter

    # Verify Notifications received
    index = 0
    for event in events:
        assert (event in data_events)
        test_step = 'Verify Notification message '+hex (event)
        print(test_step + ' at index '+str(data_events.index(event)))
        utils.verify_message(data[data_events.index(event)], utils.someip_msg_info(event, 0x00, 0, 0x02, payload[index]))
        assert data[data_events.index(event)].session_id == 0
        index +=1

    test_step = 'Verify if messages on the wrong port from the second Endpoint Option dont arrive'
    print(test_step)
    unicast_udp_radar_sock3.settimeout(3)
    with pytest.raises(socket.timeout):
        data = unicast_udp_radar_sock3.recv(4096)
