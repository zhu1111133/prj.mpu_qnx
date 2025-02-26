# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
#
#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
"""
TestClient
"""

# This acts in a similar way to fusion, interacting with the radar C++ application.
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import rqm_id, tests
from utils import utils
from utils import sockets
from utils import serv_sock_utils
from enum import Enum

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip_dynamic_TCP_KeepAlive_client():
    pass

class TestCommand(str, Enum):
    START = 'S'
    SEND_OFFER = '1'
    EXIT = 'E'

class settings:
    """
    Settings class.
    """
    """
    SOMEIP session id
    """
    session_id = 0
    session_id_sd_multicast_receive = 1

# When the sniff function is called and receives a packet, this function is called.
# Check if the packet is a keepalive packet and return True, causing sniff function to stop.
def stop_func(pkt):
    if pkt.haslayer(TCP):
        # The received packet is considered keepalive packet if it is sent from radar IP and its Flag is 0x10.
        if pkt[TCP].flags == 0x10 and pkt[IP].src == network_settings.RADAR_IP:
            print(f"Receive packet fom {pkt[IP].src}:{pkt[TCP].sport} to {pkt[IP].dst}:{pkt[TCP].dport} \
            with flags {pkt[TCP].flags} seq {pkt[TCP].seq}, ack {pkt[TCP].ack}")
            return True
        else:
            return False
    else:
        return False

@pytest.fixture(name="multicast_sd_sock", scope="module")
def fixture_multicast_sd_sock():
    sock = sockets.sd_socket_class(network_settings.sd_multicast_address, network_settings.MULTICAST_GROUP)
    yield sock.socket
    del sock

@pytest.fixture(name="unicast_tcp_fusion_sock", scope="module")
def fixture_unicast_tcp_fusion_sock():
    sock = sockets.tcp_socket_class(network_settings.tcp_fusion_address)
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
def test_receive_offerservice_before_keepalive(multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Wait for the arrival of the offer service from radar before receiving keepalive.
    '''
    assert control_channel.get_message(1, 1) == TestCommand.START
    print('\nwaiting to receive offer service message')
    control_channel.send_message(TestCommand.SEND_OFFER)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_OFFER
    test_step = 'Receive Offer Service'
    data = multicast_sd_sock.recv(network_settings.MAX_TCP_SIZE)
    test_step = 'Verify Offer Service message'
    settings.session_id_sd_multicast_receive = utils.verify_offer(data, utils.protocol_type.TCP, session_id = settings.session_id_sd_multicast_receive)


@order(2)
def test_receive_keepalive_packet(unicast_tcp_fusion_sock):
    '''
    Test Design
    -----------

    Wait for the packets from TCP radar port on radar IP and verify if it is a keepalive packet.
    If the keepalive packet can not be received, this test will fail.
    '''
    test_step = 'Connect TCP socket'
    unicast_tcp_fusion_sock.connect(network_settings.tcp_radar_address)
    test_step = 'Receive TCP keepalive packets'
    sniff(filter=f"tcp and host {network_settings.RADAR_IP} and port {network_settings.TCP_RADAR_PORT}", stop_filter=stop_func)
