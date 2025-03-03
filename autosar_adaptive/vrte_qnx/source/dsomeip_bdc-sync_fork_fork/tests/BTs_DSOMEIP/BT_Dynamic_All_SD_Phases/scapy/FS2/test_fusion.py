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

# This acts in a similar way to radar, interacting with the fusion C++ application.

import os
import sys
import socket
import struct
import pytest
import time
import paramiko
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
class someip_dynamic_test_all_SD_Phases_Fusion():
    pass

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
    session_id = 1
 
    """
    Time definition according to the model
    """
    repetition_base_delay = 1  # value in seconds when the 2nd find should come without any offer or method in Repetition Phase
    initial_wait_delay_min = 3 # value set acording to the model
    initial_wait_delay_max = 4 # value set acording to the model 
    error_margin = 0.5

class TestCommand(str, Enum):
    START = 'S'
    SEND_SUBSCRIBE = '1'
    SEND_ADJUST = '2'
    START_FIND = '3'
    SERVICE_FOUND = '4'
    ADJUST_OK      = '5'
    EXIT = 'E'

def verify_n_subscribe_into_one_packet(data, settings, event_groups):
    """
    Verify offer.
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
    #assert someip.session_id == settings.session_id
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type  == 0x02
    assert someip.retcode  == 0x00
    length_of_entries_array = int.from_bytes(data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    assert length_of_entries_array == 2 * len(event_groups)*16  #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                                     #Reboot, Unicast flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    for it, eventgroup in enumerate(event_groups):
        print(it, eventgroup)
        assert sd.entry_array[2 * it].type == 0x06                  #Subscribe
        assert sd.entry_array[2 * it].index_1 == it                 #Index1
        assert sd.entry_array[2 * it].index_2 == 0x0                #Index2
        assert sd.entry_array[2 * it].n_opt_1 == 0x1
        assert sd.entry_array[2 * it].n_opt_2 == 0x0
        assert sd.entry_array[2 * it].srv_id == 0x63                #Service ID
        assert sd.entry_array[2 * it].inst_id == 0x13               #Instance ID
        assert sd.entry_array[2 * it].major_ver == 0xfe             #Major Version
        assert sd.entry_array[2 * it].ttl == 0x0                    #TTL
        assert sd.entry_array[2 * it].res == 0
        assert sd.entry_array[2 * it].cnt == 1
        assert sd.entry_array[2 * it].eventgroup_id == eventgroup   #Event Group

        assert sd.entry_array[2 * it + 1].type == 0x06                  #Subscribe
        assert sd.entry_array[2 * it + 1].index_1 == it                 #Index1
        assert sd.entry_array[2 * it + 1].index_2 == 0x0                #Index2
        assert sd.entry_array[2 * it + 1].n_opt_1 == 0x1
        assert sd.entry_array[2 * it + 1].n_opt_2 == 0x0
        assert sd.entry_array[2 * it + 1].srv_id == 0x63                #Service ID
        assert sd.entry_array[2 * it + 1].inst_id == 0x13               #Instance ID
        assert sd.entry_array[2 * it + 1].major_ver == 0xfe             #Major Version
        if eventgroup==0x06 :
            assert sd.entry_array[2 * it + 1].ttl == 0xffffff           #TTL
        else :
            assert sd.entry_array[2 * it + 1].ttl == 0x17               #TTL
        assert sd.entry_array[2 * it + 1].res == 0
        assert sd.entry_array[2 * it + 1].cnt == 1
        assert sd.entry_array[2 * it + 1].eventgroup_id == eventgroup   #Event Group

    # length_of_options_array = int.from_bytes(data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')
    
    # assert sd.entry_array[0].n_opt_1 == 0x1
    # assert length_of_options_array == 100728848
    assert sd.option_array[0].type == 0x04          #IPv4
    assert sd.option_array[0].addr == network_settings.FUSION_IP
    assert sd.option_array[0].l4_proto == 17    #UDP
    assert sd.option_array[0].port == network_settings.UDP_FUSION_PORT


@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31338)
    assert s.get_message(1, 1) == TestCommand.START #confirm the start of the application
    yield s
    s.send_message(TestCommand.EXIT) #exit
    del s
    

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

@pytest.fixture(name="multicast_sd_sock_close", scope="module")
def fixture_multicast_sd_sock_close():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock


@pytest.fixture
def get_setup():
    return settings()

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00400,PRS_SOMEIPSD_00401,PRS_SOMEIPSD_00399,PRS_SOMEIPSD_00496,PRS_SOMEIPSD_00501,PRS_SOMEIPSD_00845,PRS_SOMEIPSD_EXT_0000203,PRS_SOMEIPSD_EXT_0000224,PRS_SOMEIPSD_EXT_0000225,PRS_SOMEIPSD_EXT_0000226,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03012,TPS_MANI_03026")
def test_receive_findservice_and_check_initial_wait(multicast_sd_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for after Find Service the initial wait has elapsed 
    '''
    test_step = "Use a helper method to synchronize app and python test"

    assert control_channel.get_message(1, 1) == TestCommand.START_FIND #confirm the start of the find service
    start = time.monotonic()
    test_step = 'Receive multicast message (Find Service) which is not in initial_phase'

    data = utils.get_sd(multicast_sd_sock, timeout = settings.initial_wait_delay_max  + settings.error_margin)  # checks point 1 of PRS_SOMEIPSD_00501
    
    end = time.monotonic()
    test_step = 'Verify timing for initial wait phase'
    assert settings.initial_wait_delay_min - settings.error_margin < end - start  # Test PRS_SOMEIPSD_EXT_0000203/0224/0225
    utils.verify_find(data, major_ver=0xfe, minor_ver=0xfffffffe) # Test PRS_SOMEIPSD_EXT_0000226

@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00395, PRS_SOMEIPSD_00500, PRS_SOMEIPSD_00408, PRS_SOMEIPSD_00501,PRS_SOMEIPSD_EXT_0000221,PRS_SOMEIPSD_EXT_0000227,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001")
def test_receive_findservice_send_offerservice_and_check_the_timing_for_repetition(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''


    test_step = 'After the initial wait has elapsed, start a monotonous clock to test after how long Find Service receive'
    start = time.monotonic()
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock, timeout = 2 ** 0 * settings.repetition_base_delay + settings.error_margin)  # checks point 1 of PRS_SOMEIPSD_00501
    test_step = 'Verify Find Service message'
    utils.verify_find(data, major_ver=0xfe, minor_ver=0xfffffffe)
    test_step = 'Send Offer Service'
    end = time.monotonic()
    print('Time: ', end - start)
    test_step = 'Test if the actual Phase is Repetition'
    assert   2 ** 0 * settings.repetition_base_delay - settings.error_margin < end-start # Test PRS_SOMEIPSD_EXT_0000227
    test_step = 'Send offer service after Repetition Phase finished'

    utils.send_offerservice(utils.protocol_type.UDP, settings, sock=multicast_sd_sock, ttl=3, major_ver=0xfe, minor_ver=0xfffffffe)   # checks point 2 of PRS_SOMEIPSD_00501

    assert control_channel.get_message(1, 1) == TestCommand.SERVICE_FOUND

    
    test_step = 'Test if client stop send Find Service after Offer Service'

    with pytest.raises(socket.timeout):
        r = utils.get_sd_ignore_type(multicast_sd_sock, [0x01], 1) # Test PRS_SOMEIPSD_EXT_0000221

@order(3)
@tests("SC_DSOMEIP_SD_LIB, SC_DSOMEIP_LIB, PRS_SOMEIPSD_00395, PRS_SOMEIPSD_00500, PRS_SOMEIPSD_00408, PRS_SOMEIPSD_00496, PRS_SOMEIPSD_00501, PRS_SOMEIPSD_00845,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe(unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    event_groups = [0x01, 0x02, 0x03]
    
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE) #for 0x6
    command = control_channel.get_message(1, 1)
    assert (command == TestCommand.SEND_SUBSCRIBE)
    
    data = utils.get_sd(unicast_sd_sock, 1)
    data_step = 'Verify subscribe entry with 4 entries array'
    verify_n_subscribe_into_one_packet(data, settings, [0x1, 0x2, 0x3, 0x6]) # checks point 3 of PRS_SOMEIPSD_00501
    for event_group in event_groups:
        utils.send_subscribeAck(event_group, settings, sock=unicast_sd_sock, major_ver=0xfe) # checks point 4 of PRS_SOMEIPSD_00501
    utils.send_subscribeAck(0x06, settings, sock=unicast_sd_sock, ttl=0, major_ver=0xfe) # checks point 4 of PRS_SOMEIPSD_00501


    with pytest.raises(socket.timeout):
        r = utils.get_sd(unicast_sd_sock, 1)


@order(4)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_offerservice_repeatedly_for_main_phase_and_receive_no_findservice(multicast_sd_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Offer Service TTL expire in 3 seconds
    Verify TTL do not expire if sends Offer Service in 3 seconds
    '''

    test_step = 'Wait for Offer Service TTL expire'
    time.sleep(5)
    
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock, settings.initial_wait_delay_max + settings.error_margin) 
    test_step = 'Verify Find Service message'
    utils.verify_find(data, major_ver=0xfe, minor_ver=0xfffffffe)

    event_groups = [0x01, 0x02, 0x03, 0x04]

    for i in range(5):
        test_step = 'Send Offer Service'
        utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, ttl=3 ,major_ver=0xfe, minor_ver=0xfffffffe)
        data = utils.get_sd(unicast_sd_sock)
        data_step = 'Verify subscribe entry with 3 entries array'

        verify_n_subscribe_into_one_packet(data, settings, [0x1, 0x2, 0x3])
        test_step = 'Test if client does not send Find Service by resetting Offer Service TTL timer'

    count = 1
    try:
        while True:
            utils.get_sd_ignore_type(multicast_sd_sock, [0x01], 0.1)
            count += 1
    except socket.timeout:
        print(f'Flushed! {count}')
    time.sleep(1)
    
    with pytest.raises(socket.timeout):
        r = utils.get_sd_ignore_type(multicast_sd_sock, [0x01], 3 - settings.error_margin)

@order(5)
@tests("SC_DSOMEIP_SD_LIB, SC_DSOMEIP_LIB, PRS_SOMEIPSD_00430")
def test_receive_findservice_and_send_stop_offerservice(multicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for Find Service and sends Stop Offer Service
    Verify client stop sending Find Service after Stop Offer Service
    '''
    test_step = "wait for Offer Service TTL expire"
    time.sleep(1)
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock,  settings.initial_wait_delay_max + settings.error_margin)
    test_step = 'Verify Find Service message'
    utils.verify_find(data, major_ver=0xfe, minor_ver=0xfffffffe)

    test_step = 'Send Stop Offer Service during Repetition Phase'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, ttl=0 ,major_ver=0xfe, minor_ver=0xfffffffe)
    test_step = 'Test if client stop sending Find Service after Stop Offer Service'
    with pytest.raises(socket.timeout):
        r = utils.get_sd_ignore_type(multicast_sd_sock, [0x01], 2 ** 0 * settings.repetition_base_delay + settings.error_margin)
    test_step = 'Send offer service'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock, ttl=4 ,major_ver=0xfe, minor_ver=0xfffffffe)


@order(6)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_subscribe_ack_and_response(unicast_sd_sock, unicast_udp_radar_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for subscribe messages and then sends subscribe ack and method (response)
    '''
    event_groups = [0x01, 0x02, 0x03]
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE) #for 0x6
    command = control_channel.get_message(1, 1)
    assert (command == TestCommand.SEND_SUBSCRIBE)
    data = utils.get_sd(unicast_sd_sock, 10)
    data_step = 'Verify subscribe entry with 3 entries array'
    verify_n_subscribe_into_one_packet(data, settings, [0x1, 0x2, 0x3])
    for event_group in event_groups:
            utils.send_subscribeAck(event_group, settings, unicast_sd_sock, major_ver=0xfe)

    m_id = 0x0fa0
    c_id = 0xb00

    control_channel.send_message(TestCommand.SEND_ADJUST) #for 0xfa0
    command = control_channel.get_message(1, 1)
    assert (command == TestCommand.SEND_ADJUST)

    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Verify Request message'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    
    settings.session_id = 1
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload), iface_ver=0xfe)
    payload = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload), iface_ver=0xfe)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    command = control_channel.get_message(1, 1)
    assert command == TestCommand.ADJUST_OK  #confirm the status 
    
