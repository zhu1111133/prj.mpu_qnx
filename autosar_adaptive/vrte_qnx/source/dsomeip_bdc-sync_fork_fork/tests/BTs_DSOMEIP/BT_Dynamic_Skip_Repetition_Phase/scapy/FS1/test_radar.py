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
import time
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils, sockets
from utils import serv_sock_utils
from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_Skip_Repetition_Phase_Client():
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
 
    """
    Time definition according to the model
    """
    repetition_base_delay = 100  # value from model when the offer should come if SOMEIP_Sd enter in Repetition Phase
    service_offer_cyclic_delay = 2 # time set according to the model, 2 seconds in model. Also I could compare end-start with Repetition_base_delay which have a much bigger value
    margin_of_error = service_offer_cyclic_delay / 4.0 # margin of error in seconds.

@pytest.fixture(name="control_channel", scope="module", autouse=True)
def fixture_control_channel():
    s = serv_sock_utils.ServSock('192.168.111.11', 31338)
    yield s
    del s

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_CFG_MNGR_LIB,SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00409,PRS_SOMEIPSD_00410,PRS_SOMEIPSD_00433,PRS_SOMEIPSD_EXT_0000113,TPS_MANI_03013,TPS_MANI_03027")
def test_receive_offerservice_and_check_the_timing(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Repeatedly wait for the arrival of the offer service from radar and verify timing.
    '''
    
    test_step = 'Listen on socket first OfferService with initial_wait timing'
    control_channel.send_message('1')
    print('\nwaiting to receive offer service message')
    message = control_channel.get_message(timeout=5)
    assert message == '5'
    data = utils.get_sd(multicast_sd_sock)
    for i in range(3):
        control_channel.send_message('1')
        message = control_channel.get_message(timeout=5)
        assert message == '5'
        test_step = 'After the initial wait has elapsed, start a monotonous clock to test if the time between two offers corresponds to the one set in the model'
        start = time.monotonic()
        print('\nwaiting to receive offer service message')
        test_step = 'Receive Offer Service'
        data = utils.get_sd(multicast_sd_sock)
        test_step = 'Verify Offer Service message'
        utils.verify_offer(data, utils.protocol_type.UDP)
        end = time.monotonic()
        print(end - start)
        test_step = 'Test if the actual phase is main. If the test would be in the repetition phase, the time between 2 offers with this configuration would be more than 100s, otherwise, it would be between 2 and 2.5s'
        assert settings.repetition_base_delay > end-start + settings.margin_of_error  # PRS_SOMEIPSD_409 - if the time to receive and  verify the offer is less than 100s then it skip the repetition phase. As the Repetition_base_delay is 100s, the time between 2 offers should be more than 100s in Repetition Phase
        assert settings.service_offer_cyclic_delay + settings.margin_of_error > end-start # Checks PRS_SOMEIPSD_EXT_0000113 and PRS_SOMEIPSD_410 - we are in the Main phase
