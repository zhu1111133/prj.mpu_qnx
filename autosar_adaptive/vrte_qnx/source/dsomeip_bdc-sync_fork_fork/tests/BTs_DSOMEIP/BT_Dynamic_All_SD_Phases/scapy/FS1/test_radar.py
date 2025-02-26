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
import struct
import time
from enum import Enum
import pytest
from utils import serv_sock_utils

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets



from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_test_all_SD_Phases_Radar():
    pass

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
    event1Counter = 1
    event3000Counter = 1000
 
    """
    Time definition according to the model
    """
    repetition_base_delay = 1  # value from model when the offer should come if SOMEIP_Sd enter in Repetition Phase
    service_offer_cyclic_delay = 1 # value set acording to the model
    initial_delay_min = 3 # value set acording to the model 
    initial_delay_max = 4 #value set acording to the model
    error_margin = 0.75



class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
    SEND_BRAKE_EVENT = '2'
    SEND_PARKING_BRAKE_EVENT = '3'
    SEND_UPDATE_RATE = '4'
    SEND_FRONT_OBJECT_DISTANCE = '5'
    STOP_OFFER_SERVICE = '6'
    EXIT = 'E'

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.FUSION_IP, 31338)
    yield s
    del s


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


#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00395,PRS_SOMEIPSD_00500,SWS_CM_00201__SOMEIP,PRS_SOMEIPSD_00400,PRS_SOMEIPSD_00401,PRS_SOMEIPSD_00399,PRS_SOMEIPSD_00496,PRS_SOMEIPSD_00845,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_EXT_0000102,PRS_SOMEIPSD_EXT_0000106,PRS_SOMEIPSD_EXT_0000110,PRS_SOMEIPSD_EXT_0000111,PRS_SOMEIPSD_EXT_0000301,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014,TPS_MANI_03026")
def test_receive_offerservice_and_test_initial_wait_phase(multicast_sd_sock, unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    test_step = "Test that on multicast socket OfferSevices were not sent before c++ call start_offer_services"
    with pytest.raises(socket.timeout):
        # Test PRS_SOMEIPSD_EXT_0000301
        utils.get_sd(multicast_sd_sock, timeout = settings.initial_delay_max + settings.error_margin)
    test_step = "Use a helper method to synchronize app and python test"
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    start = time.monotonic()
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock, timeout = settings.initial_delay_max + settings.error_margin)  # checks point 2
    test_step = 'Verify Offer Service' 
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfe, minor_ver=0xfffffffe) # checks point 2 PRS_SOMEIPSD_00496 and PRS_SOMEIPSD_EXT_0000106
    end = time.monotonic()
    print('[+] [1] Offer arrival time: ', end - start)
    test_step = 'Test if the application wait acording to the configuration in initial phase'
    assert settings.initial_delay_min < end - start + settings.error_margin   #checks point 1 and PRS_SOMEIPSD_EXT_0000102/1010/1111

@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00395,PRS_SOMEIPSD_00500,SWS_CM_00201__SOMEIP,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_EXT_0000107,PRS_SOMEIPSD_EXT_0000108,PRS_SOMEIPSD_EXT_0000112,PRS_SOMEIPSD_00422,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014")
def test_for_repetition_phase_and_ip_address(multicast_sd_sock, unicast_sd_sock):
    '''
    Test Design
    -----------

    Repeatedly wait for the arrival of the offer service from radar, send FindService according to the PRS_SOMEIPSD_500 and verify timing.
    '''
    start = time.monotonic()
    data = utils.get_sd(multicast_sd_sock, timeout = 2 ** 0 * settings.repetition_base_delay + settings.error_margin)
    end = time.monotonic()
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfe, minor_ver=0xfffffffe)
    assert   2 ** 0 * settings.repetition_base_delay - settings.error_margin < end-start     # checks point 1 and PRS_SOMEIPSD_EXT_0000112
    test_step = 'Send FindService in repetition phase with unicast flag set to 0x01'
    utils.send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfe, minor_ver=0xfffffffe)    # checks point 3
    test_step = 'Send FindService in repetition phase with unicast flag set to 0x00'
    utils.send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfe, minor_ver=0xfffffffe, unicast_flag = 0x00)    # checks point 3
    test_step = 'Receive OfferService on unicast as a response of FindService'
    for i in range (2):
        start = time.monotonic()
        data = utils.get_sd(unicast_sd_sock, timeout = 0.5)
        end = time.monotonic()
        utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfe, minor_ver=0xfffffffe) # checks PRS_SOMEIPSD_00422 and PRS_SOMEIPSD_EXT_0000107
    for i in range(1,3):
        test_step = 'Start a monotonous clock to test if the time between two offers corresponds to the one set in the model for Repetition Phase'
        start = time.monotonic()
        # checks point 2 and PRS_SOMEIPSD_EXT_0000108
        data = utils.get_sd_ignore_type(multicast_sd_sock, [0x00], timeout = 2 ** i * settings.repetition_base_delay + settings.error_margin)
        test_step = 'Verify Offer Service message'
        utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfe, minor_ver=0xfffffffe)
        end = time.monotonic()
        print('[+] [2] Time: ', end-start)
        test_step = 'Test if the application wait acording to the configuration in the repetition phase'
        assert   2 ** i * settings.repetition_base_delay - settings.error_margin < end-start     # checks point 1 and PRS_SOMEIPSD_EXT_0000108


@order(3)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00395,PRS_SOMEIPSD_00500,SWS_CM_00201__SOMEIP,PRS_SOMEIPSD_00411,PRS_SOMEIPSD_00412,PRS_SOMEIPSD_00413,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_EXT_0000109,PRS_SOMEIPSD_EXT_0000114,PRS_SOMEIPSD_EXT_0000115,PRS_SOMEIPSD_EXT_0000116,PRS_SOMEIPSD_00422,PRS_SOMEIPSD_00423,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014")
def test_for_main_phase_subscribe_and_ip_addresses(multicast_sd_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Repeatedly wait for the arrival of the offer service from radar and verify timing.
    '''
    for i in range(3):
        test_step = 'After the repetition phase has finished, start other monotonic clock to test if the time between two offers corresponds to the one set in the model for Main Phase'
        start = time.monotonic()
        print('\nwaiting to receive offer service message')
        data = utils.get_sd_ignore_type(multicast_sd_sock, [0x00], timeout=1 * settings.service_offer_cyclic_delay + settings.error_margin)         
        test_step = 'Verify Offer Service message'
        utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfe, minor_ver=0xfffffffe)
        end = time.monotonic()
        print('[+] [3] Time: ', end-start)
        test_step = 'Test if the application is in the main phase'
        assert 1 * settings.service_offer_cyclic_delay - settings.error_margin < end - start # test PRS_SOMEIPSD_EXT_0000109/1414/1515
    count = 0
    test_step = 'Flush sd multicast socket to ensure that FindService is sent in less time than service_offer_cyclic_delay/2'
    try:
        while True:
            data = utils.get_sd(multicast_sd_sock, 0.1)
            count +=1
    except socket.timeout:
        print(f'Flushed! {count}')
    test_step = 'Wait until next OfferService is send from gateway to respond with a FindService in less time than service_offer_cyclic_delay/2'
    data = utils.get_sd(multicast_sd_sock, timeout = 2)
    start = time.monotonic()
    test_step = 'Send FindService immediately after the OfferService was sent in main phase'
    utils.send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfe, minor_ver=0xfffffffe) # checks point 4 of PRS_SOMEIPSD_00500 and point 1 of PRS_SOMEIPSD_00423
    end = time.monotonic()
    test_step = 'Verify that timing between last OfferService and FindService is according to the first bullet of PRS_SOMEIPSD_00423'
    assert end-start < settings.service_offer_cyclic_delay/2
    data = utils.get_sd(unicast_sd_sock, timeout = 2) # test PRS_SOMEIPSD_EXT_0000116
    test_step = 'Verify OfferService received on unicast as a response of FindService above'
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfe, minor_ver=0xfffffffe) # checks point 4 of PRS_SOMEIPSD_00500 and point 1 of PRS_SOMEIPSD_00423 and PRS_SOMEIPSD_00422
    count = 0
    test_step = 'Flush sd multicast socket to ensure that FindService is sent after a sleep of service_offer_cyclic_delay/2'
    try:
        while True:
            data = utils.get_sd(multicast_sd_sock, 0.1)
            count +=1
    except socket.timeout:
        print(f'Flushed! {count}')
    test_step = 'Wait until next OfferService is send from gateway to respond with a FindService in less time than service_offer_cyclic_delay/2'
    data = utils.get_sd(multicast_sd_sock, timeout = 2)
    time.sleep(settings.service_offer_cyclic_delay/2 + 0.1)
    test_step = 'Send FindService in main phase with unicast flag set to 0x00'    
    utils.send_findservice(utils.protocol_type.UDP, settings, multicast_sd_sock, major_ver=0xfe, minor_ver=0xfffffffe, unicast_flag = 0x00)    # checks point 3
    test_step = 'Receive OfferService on unicast as a response of FindService'
    data = utils.get_sd(unicast_sd_sock, timeout = 2) # test PRS_SOMEIPSD_EXT_0000116
    utils.verify_offer(data, utils.protocol_type.UDP, major_ver=0xfe, minor_ver=0xfffffffe) # checks PRS_SOMEIPSD_00422

@order(4)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00500,PRS_SOMEIPSD_00496,PRS_SOMEIPSD_00845,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe_and_ip_addresses(unicast_sd_sock, control_channel) :   
    
    '''
    Test Design
    -----------

    Repeatedly wait for the arrival of the offer service from radar and verify timing.
    ''' 
    event_groups = [0x01,0x21]
    test_step = 'Send Subscribe eventgroup 0x01, 0x21'
    for event_group in event_groups:
        utils.send_subscribe(event_group, 23, utils.protocol_type.UDP, settings, major_ver=0xfe, sock=unicast_sd_sock)    #checks point 6
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01, 0x00])
    utils.verify_subscribeAck(data, 0x01, settings, major_ver=0xfe)    # checks point 7 of PRS_SOMEIPSD_00500 and point 6 of PRS_SOMEIPSD_00496
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x01, 0x00])
    utils.verify_subscribeAck(data, 0x21, settings, 0, major_ver=0xfe)    # checks point 7 of PRS_SOMEIPSD_00500 and point 7 of PRS_SOMEIPSD_00496


@order(5)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00500,PRS_SOMEIP_00053,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_notify(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x1'
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT.value)
    command = control_channel.get_message(1, 1)
    assert (TestCommand(command) == TestCommand.SEND_BRAKE_EVENT)
    data = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    payload1 = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x01]) 
    test_step = 'Verify the event notification'
    utils.verify_message(data, utils.someip_msg_info(0x01, 0x00, 0, 0x02, payload1), iface_ver=0xfe)  


@order(6)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00500,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001")
def test_send_unSubscribe(unicast_sd_sock, control_channel, unicast_udp_fusion_sock):
    '''
    Test Design
    -----------

    Sends Unsubscribe and test to see if notifiations stop
    '''
    test_step = 'Send UnSubscribe eventgroup:0x1'
    utils.send_subscribe(0x01, 0, utils.protocol_type.UDP, settings, major_ver=0xfe, sock=unicast_sd_sock)  # checks point 6
    
    time.sleep(1)
    
    control_channel.send_message(TestCommand.SEND_BRAKE_EVENT)
    assert control_channel.get_message(1, 2) == TestCommand.SEND_BRAKE_EVENT

    with pytest.raises(socket.timeout):
        utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
        pytest.fail('Unexpected events received after StopSubscribe')


@order(7)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00500,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001")
def test_send_subscribe_again(unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK
    '''
    test_step = 'Send Subscribe eventgroup 0x03'
    utils.send_subscribe(0x03, 23, utils.protocol_type.UDP, settings, major_ver=0xfe, sock=unicast_sd_sock)    # checks point 6
    data = utils.get_sd(unicast_sd_sock)
    test_step = 'Test Subscribe ACK for eventgrop 0x03'
    utils.verify_subscribeAck(data, 0x03, settings, major_ver=0xfe)


@order(8)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00703")
def test_receive_initial_events_again(unicast_udp_fusion_sock):
    '''

    Tests whether initial events arrive after a second Subscribe

    '''
    test_step = 'Wait for initial events'
    payload = bytearray([0x00, 0x00, 0x00, 0x00])
    front_object_distance = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP, 1)
    test_step = 'Verify Notification message 0xbbc'
    utils.verify_message(front_object_distance, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload), iface_ver=0xfe)

@order(9)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00500,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001")
def test_notify_again(unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for event/field notifications from radar after being previously subscribed.
    '''
    test_step = 'Receive event notifications from eventgroup:0x3'
    
    control_channel.send_message(TestCommand.SEND_UPDATE_RATE)
    command = control_channel.get_message(1, 1)
    assert command == TestCommand.SEND_UPDATE_RATE
    data = utils.get_message(unicast_udp_fusion_sock, utils.protocol_type.UDP)
    test_step = 'Construct the payload'
    payload = bytearray([0x00, 0x00, 0x03, 0xe8])
    payload = bytearray([0x00, 0x00, 0x0f, 0xa0])
    test_step = 'Verify the event notification'
    utils.verify_message(data, utils.someip_msg_info(0xbb8, 0x00, 0, 0x02, payload), iface_ver=0xfe)      # checks point 9



@order(10)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00500,PRS_SOMEIPSD_00496,PRS_SOMEIPSD_00845,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_receive_stop_offerservice_when_application_shut_down(multicast_sd_sock, unicast_udp_fusion_sock, control_channel):
    '''
    Test Design
    -----------
    Test if the application send a Stop Offer Service when shutting down.
    '''  
    print('\nwaiting to receive stop offer service message')
    control_channel.send_message(TestCommand.EXIT) #send exit and wait for stop offer
    data = utils.get_sd(multicast_sd_sock)
    sd = SD(data[len(SOMEIP()):len(data)])
    test_step = 'Skip service offers until find Stop Offer Service'
    while (sd.entry_array[0].ttl != 0) :
        data = utils.get_sd(multicast_sd_sock)
        sd = SD(data[len(SOMEIP()):len(data)])
    test_step = 'Verify Stop Offer Service message'
    utils.verify_offer(data, utils.protocol_type.UDP, 0, major_ver=0xfe, minor_ver=0xfffffffe)    # checks point 5 of PRS_SOMEIPSD_00500 and point 3 of PRS_SOMEIPSD_00496
