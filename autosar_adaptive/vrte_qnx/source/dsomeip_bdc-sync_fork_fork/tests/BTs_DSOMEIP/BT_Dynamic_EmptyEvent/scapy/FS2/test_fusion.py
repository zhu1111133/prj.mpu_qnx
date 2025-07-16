# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.

#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
Test Fusion Empty Event
"""

# This acts in a similar way to radar, interacting with the fusion C++ application.

from enum import Enum
import pytest
import time
from enum import Enum

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from utils import cpu_load_utils


from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order


# Just a metadata class for name used in .rst
class someip_dynamic_emptyevent_fusion():
    pass


class settings:
    """
    Settings class.
    """

    """
    IP Identification fields
    """
    next_sd_id = 1
    next_someip_id = 0xa000

    """
    SOMEIP session id
    """
    session_id = 0
    
class TestCommand(str, Enum):
    START            = 'S'
    SEND_SUBSCRIBE   = '1'
    GET_SAMPLES      = '2'
    SEND_FIND        = '3'
    RECEIVED_OFFER   = '4'
    SEND_UNSUBSCRIBE = '5'
    EXIT             = 'E'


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

@pytest.fixture(name="unicast_tcp_radar_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_radar_address)
    yield sock.socket
    del sock

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock(network_settings.RADAR_IP, 31339)
    yield s
    s.send_message(TestCommand.EXIT)
    assert s.get_message(1, 3) == TestCommand.EXIT
    del s

@pytest.fixture(name="radar_connection", scope="module")
def fixture_radar_connection(unicast_tcp_radar_sock, control_channel):
    unicast_tcp_radar_sock.listen(2)
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE) 
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE # subscribe to eventgroup 
    unicast_tcp_radar_sock.settimeout(10)
    connection, _ = unicast_tcp_radar_sock.accept()
    yield connection

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIPSD_00845,TPS_MANI_03042__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock, control_channel):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START 
    print('\nTest started')
    control_channel.send_message(TestCommand.SEND_FIND)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND # offer received
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify Find Service message'
    utils.verify_find(data, major_ver=2, minor_ver=1)   
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.TCP, settings, multicast_sd_sock, major_ver=2, minor_ver=1)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER

@order(2)
@tests("SC_DSOMEIP_LIB")
def test_setup_connection(radar_connection):
    '''
    Test Design
    -----------

    Verify that TCP connection can be accepted with the IP address and port number of Endpoint Option
    '''
    test_step = 'Verify that TCP connection can be accepted'


@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,SWS_CM_80027__SOMEIP,PRS_SOMEIPSD_00845,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_subscribe(unicast_sd_sock, control_channel, cpu_load_fusion):
    '''
    Test Design
    -----------

    Waits for subscribe messages for zero-payload event and sends subscribe ack.
    '''
    cpu_load_fusion.start(event_name='RECEIVE_SUBSCRIBE', delay=1.0)
    for i in range(2):
        cpu_load_fusion.snapshot(f'EVENT_{i}')
        time.sleep(0.5)
    expected_event_groups = {12: utils.protocol_type.TCP}
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    utils.verify_subscribe_eventgroups(unicast_sd_sock, expected_event_groups, settings, setMajor=True, major_ver=2)
    cpu_load_fusion.stop()

@order(4)
@tests("SC_DSOMEIP_LIB")
def test_send_notification(radar_connection, control_channel, cpu_load_fusion):
    '''
    Test Design
    -----------

    Send zero-payload event.

    This should be supported according to AR21-11 SOMEIP Protocol specification:

        4.1.2.10 Payload [variable size]
        
        In the payload field the parameters are carried. The serialization of the parameters will
        be specified in the following section.
        The size of the SOME/IP payload field depends on the transport protocol used. With
        UDP the SOME/IP payload shall be between 0 and 1400 Bytes.
    '''
    test_step = 'Send event 12 (eventgroup 12) notification'
    payload = bytearray([])
    cpu_load_fusion.start(event_name='RECEIVE_NOTIFICATION', delay=0.001)
    data = utils.create_message(utils.someip_msg_info(12, 0x00, settings.session_id, "NOTIFICATION", payload), iface_ver=2)
    utils.send_message(data, utils.protocol_type.TCP, settings, radar_connection)
    control_channel.send_message(TestCommand.GET_SAMPLES)
    assert control_channel.get_message(1, 1) == TestCommand.GET_SAMPLES # notification received


@order(5)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,SWS_CM_80027__SOMEIP,PRS_SOMEIPSD_00496,PRS_SOMEIPSD_00845,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
def test_unsubscribe(unicast_sd_sock, control_channel, cpu_load_fusion):
    '''
    Test Design
    -----------

    Waits for subscribe messages for zero-payload event.
    '''
    test_step = 'Send event 12 (eventgroup 12) notification'
    expected_event_groups = {12: utils.protocol_type.TCP}
    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UNSUBSCRIBE # unsubscribe confirmed
    cpu_load_fusion.snapshot(event_name='VERIFY_SUBSCRIBE_SNAP')
    utils.verify_subscribe_eventgroups(unicast_sd_sock, expected_event_groups, settings, unsubscribe=True, setMajor=True, major_ver=2) # checks point 5 PRS_SOMEIPSD_00496
    cpu_load_fusion.stop()
