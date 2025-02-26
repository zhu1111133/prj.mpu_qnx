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

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Repetition_Phase_and_PRS_Example_Server():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_BRAKE_EVENT = '1'
    SEND_OFFER = '2'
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

    """
    Time definition according to the model
    """
    repetition_base_delay = 0.1  # value from model when the offer should come if SOMEIP_Sd enter in Repetition Phase
    initial_delay_min = 0.9 # value set acording to the model 
    initial_delay_max = 1.1
    error_margin = initial_delay_max / 4
    cyclic_offer_delay = 0.1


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
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00416,SWS_CM_00209__SOMEIP,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014,TPS_MANI_03026,TPS_MANI_03027")
def test_receive_offerservice_and_test_initial_wait_phase(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arival of the offer service from radar.
    '''
    print('\nwaiting to receive offer service message')
    assert control_channel.get_message(1, 5) == TestCommand.START
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    start = time.monotonic()
    test_step = 'Receive Offer Service'
    data = utils.get_sd(multicast_sd_sock)    #  checks PRS_SOMEIPSD_00404
    end = time.monotonic()
    utils.verify_offer(data, utils.protocol_type.UDP)
    test_step = 'Test if the application wait acording to the configuration in initial phase'
    assert settings.initial_delay_min < end - start + settings.error_margin and  settings.initial_delay_max > end - start - settings.error_margin # checks PRS_SOMEIPSD_00416


@order(2)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00416,PRS_SOMEIPSD_00404,PRS_SOMEIPSD_00405,PRS_SOMEIPSD_00406,PRS_SOMEIPSD_00407,SWS_CM_00209__SOMEIP,PRS_SOMEIPSD_00433,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014,TPS_MANI_03026,TPS_MANI_03027")
def test_receive_offerservice_and_check_repetition_phase(multicast_sd_sock):
    '''
    Test Design
    -----------

    Repeatedly wait for the arrival of the offer service from radar, send find service according to the PRS_SOMEIPSD_500 and verify timing.
    '''
    for i in range(2):
        test_step = 'Start a monotonous clock to test if the time between two offers corresponds to the one set in the model for Repetition Phase'
        start = time.monotonic()
        print('\nwaiting to receive offer service message')
        test_step = 'Receive Offer Service'
        data = utils.get_sd(multicast_sd_sock)
        end = time.monotonic()
        test_step = 'Verify Offer Service message'
        utils.verify_offer(data, utils.protocol_type.UDP)
        test_step = 'Verify if the delay in repetition phase is doubled at every step '
        if i > 0 :
            assert delay * 2 + settings.error_margin > end - start  # extra check for PRS_SOMEIPSD_00406
            assert delay * 2 - settings.error_margin < end - start  # extra check for PRS_SOMEIPSD_00406
        test_step = 'Test if the actual phase is repetition. If the test would be in the repetition phase, the time between 2 offers with this configuration would be more than 2s, otherwise, it would be between 1 and 1.5s'
        delay = end - start
        assert float(2 ** i) * settings.repetition_base_delay > end - start - settings.error_margin and float(2 ** i) * settings.repetition_base_delay < end - start + settings.error_margin   # checks PRS_SOMEIPSD_00416, PRS_SOMEIPSD_00405, PRS_SOMEIPSD_00406, PRS_SOMEIPSD_00407

@order(3)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00416,PRS_SOMEIPSD_00407,SWS_CM_00209__SOMEIP,PRS_SOMEIPSD_00582,PRS_SOMEIPSD_00433,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014,TPS_MANI_03026,TPS_MANI_03027")
def test_receive_offerservice_and_check_main_phase(multicast_sd_sock):
    '''
    Test Design
    -----------

    Repeatedly wait for the arrival of the offer service from radar and verify timing.
    '''
    for i in range(3):
        test_step = 'After the repetition phase has finished, start other monotonous clock to test if the time between two offers corresponds to the one set in the model for Main Phase'
        start = time.monotonic()
        print('\nwaiting to receive offer service message')
        test_step = 'Receive Offer Service'
        data = utils.get_sd(multicast_sd_sock)
        test_step = 'Verify Offer Service message'
        utils.verify_offer(data, utils.protocol_type.UDP)
        end = time.monotonic()
        test_step = 'Test if the actual phase is main'
        assert settings.cyclic_offer_delay > end-start - settings.error_margin and settings.cyclic_offer_delay < end-start + settings.error_margin  # checks PRS_SOMEIPSD_00416, PRS_SOMEIPSD_00407

@order(4)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00416,PRS_SOMEIPSD_00582,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03012,TPS_MANI_03013,TPS_MANI_03014,TPS_MANI_03026,TPS_MANI_03027")
def test_send_subscribe_verify_ack_and_nack(unicast_sd_sock):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Groups, waits for Subscribe ACK or NACK
    '''
    test_step = 'Send Subscribe eventgroup 0x01'
    utils.send_subscribe(0x01, 23, utils.protocol_type.UDP, settings, sock=unicast_sd_sock)
    data = utils.get_sd(unicast_sd_sock)
    test_step = 'Test if SubscrieAck come. If it come, is main phase.'
    utils.verify_subscribeAck(data, 0x01, settings)
