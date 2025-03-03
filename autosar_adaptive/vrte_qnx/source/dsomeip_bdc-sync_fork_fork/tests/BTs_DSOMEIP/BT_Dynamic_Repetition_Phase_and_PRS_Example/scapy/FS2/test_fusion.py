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
import pytest
from scapy.fields import RawVal
from enum import Enum

# Common network settings for radar/fusion
sys.path.append(os.path.dirname(os.path.dirname(__file__)))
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
class someip_dynamic_Repetition_Phase_and_PRS_Example_Client():
    pass

class TestCommand(str, Enum):
    START                     = 'S'
    FIND_SERVICE              = '1'
    CALL_ADJUST               = '2'
    ADJUST_RECEIVED_CORRECTLY = '3'
    ADJUST_RECEIVED_WRONG     = '4'
    RECEIVED_OFFER            = '5'
    EXIT                      = 'E'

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
    repetition_base_delay = 0.1  # value from model when the offer should come if SOMEIP_Sd enter in Repetition Phase
    initial_delay = 10 # value set acording to the model 
    sleep_in_init = 5 # both init and deinit have 5 seconds sleep in their implementation
    error_margin = 0.2


@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------


@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00416,PRS_SOMEIPSD_00500,SWS_CM_00209__SOMEIP,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014,TPS_MANI_03026,TPS_MANI_03027")
def test_receive_findservice_and_test_initial_wait_phase(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the find service from radar.
    '''
    assert control_channel.get_message(1, 5) == TestCommand.START
    print('Send Find Service command')
    control_channel.send_message(TestCommand.FIND_SERVICE)
    assert control_channel.get_message(1, 1) == TestCommand.FIND_SERVICE
    start = time.monotonic()
    data = utils.get_sd(multicast_sd_sock)
    end = time.monotonic()
    utils.verify_find(data)
    test_step = 'Test if the application wait acording to the configuration in initial phase'
    assert settings.initial_delay < end - start + settings.error_margin   # checks PRS_SOMEIPSD_00416

@order(2)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00416,PRS_SOMEIPSD_00404,PRS_SOMEIPSD_00405,PRS_SOMEIPSD_00406,PRS_SOMEIPSD_00407,SWS_CM_00209__SOMEIP,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014,TPS_MANI_03026,TPS_MANI_03027")
def test_receive_findservice_and_check_repetition_phase(multicast_sd_sock):
    '''
    Test Design
    -----------

    Repeatedly wait for the arrival of the find service from radar, send find service according to the PRS_SOMEIPSD_500 and verify timing.
    '''
    for i in range(2):
        test_step = 'Start a monotonous clock to test if the time between two offers corresponds to the one set in the model for Repetition Phase'
        start = time.monotonic()
        print('\nwaiting to receive find service message')
        test_step = 'Receive Find Service'
        data = utils.get_sd(multicast_sd_sock)   # checks PRS_SOMEIPSD_00404
        test_step = 'Verify Find Service message'
        utils.verify_find(data)
        end = time.monotonic()
        test_step = 'Verify if the delay in repetition phase is doubled at every step '
        if i > 0 :
            assert delay * 2 + settings.error_margin > end - start  # extra check for PRS_SOMEIPSD_00406
            assert delay * 2 - settings.error_margin < end - start  # extra check for PRS_SOMEIPSD_00406
        test_step = 'Test if the actual phase is repetition'
        assert   float(2 ** i) * settings.repetition_base_delay < end - start + settings.error_margin   # checks PRS_SOMEIPSD_00416, PRS_SOMEIPSD_00405, PRS_SOMEIPSD_00406, PRS_SOMEIPSD_00407
        delay = end - start

@order(3)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00416,PRS_SOMEIPSD_00407,PRS_SOMEIPSD_00415,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014,TPS_MANI_03026,TPS_MANI_03027")
def test_method_call_arrives_and_enter_main_phase(multicast_sd_sock, unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    This proves that the client has discovered the service.
    '''
    test_step = 'Receive Request message (Adjust Method Call). If method come, it is main phase'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_OFFER
    m_id = 0x0fa0 # Adjust Method Call
    # client_id in COM is based on end byte of IP address and a counter (192.168.111.[11], client 0 = 0x0b 0x00)
    # See: WI #9896
    c_id = 0xb00
    control_channel.send_message(TestCommand.CALL_ADJUST)
    assert control_channel.get_message(1, 1) == TestCommand.CALL_ADJUST
    test_step = 'Listen for the next message and check if it is the method request, not the find or find eventgroup cyclic'
    r = utils.get_message(unicast_udp_radar_sock, utils.protocol_type.UDP)
    test_step = 'Construct the payload and verify the message request'
    payload = bytearray([0x00, 0x00, 0x00, 0x10,                                
                        0x10, 0x20, 0x30, 0x40,
                        0x11, 0x21, 0x31, 0x41,
                        0x12, 0x22, 0x32, 0x42,
                        0x00, 0x00, 0x00, 0x00])
    utils.verify_message(r, utils.someip_msg_info(m_id, c_id, settings.session_id, 0x00, payload))   # checks PRS_SOMEIPSD_00416, PRS_SOMEIPSD_00407, PRS_SOMEIPSD_00415
    payload = bytearray([0x01]) + payload
    test_step = 'Send Response message back'
    data = utils.create_message(utils.someip_msg_info(m_id, c_id, settings.session_id, "RESPONSE", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_message(1, 1) == TestCommand.ADJUST_RECEIVED_CORRECTLY
