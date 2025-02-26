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

from enum import Enum
import pytest

# Common network settings for radar/fusion
import network_settings

from lib.marks import tests
from utils import utils, serv_sock_utils
from utils import sockets

from scapy.all import *
load_contrib('automotive.someip')

# Defines
order = pytest.mark.order

# Just a metadata class for name used in .rst
class someip__Dynamic_Packing_Entries_Together_server():
    pass

class TestCommand(str, Enum):
    START_TEST                 = 'S'
    SEND_SUBSCRIBE             = '1'
    SEND_UNSUBSCRIBE           = '2'
    RECEIVED_SERVICE           = '4'
    SEND_FIND                  = '5'
    UPDATE_RATE_GETTER_TIMEOUT = '7'
    EXIT                       = 'E'

class settings:
    """
    Settings class.
    """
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

    """
    Setup delay
    """
    loop_interval=1
    delay_until_next_act=1.5*loop_interval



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
    assert s.get_message(1, 5) == TestCommand.EXIT
    del s
    
def send_subscribeAck(eventGroup, eventGroup1, settings, sock, ttl = 23):
    """
    Send SubscribeAck.
    """
    settings.session_id += 1
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = settings.session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea1 = SDEntry_EventGroup()
    ea1.type = 0x07 #Subscribe Ack
    ea1.index_1=0x0
    ea1.index_2=0x0
    ea1.n_opt_1=0x0
    ea1.n_opt_2=0x0
    ea1.srv_id = 0x0063
    ea1.inst_id = 0x0013
    ea1.major_ver = 1
    ea1.ttl = ttl
    ea1.res = 0
    ea1.cnt = 1
    ea1.eventgroup_id = eventGroup

    ea2 = SDEntry_EventGroup()
    ea2.type = 0x07 #Subscribe Ack
    ea2.index_1=0x0
    ea2.index_2=0x0
    ea2.n_opt_1=0x0
    ea2.n_opt_2=0x0
    ea2.srv_id = 0x0063
    ea2.inst_id = 0x0013
    ea2.major_ver = 1
    ea2.ttl = ttl
    ea2.res = 0
    ea2.cnt = 1
    ea2.eventgroup_id = eventGroup1

    sd = SD()
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray([ea1,ea2])

    subscribeAck = sip/sd

    print('\nSending subscribe Ack...')
    message = bytes(subscribeAck)
    sock.sendto(message,(network_settings.FUSION_IP, network_settings.SD_PORT))
    
def verify_sd_serialization(data, entries = 1):
    sd_length = int.from_bytes(data[4 : 4 + 4], "big", signed=False)
    assert sd_length == len(data) - 8       # length 4 bytes (remaining bytes in SD)
    c_id = int.from_bytes(data[8 : 8 + 2], "big", signed=False)
    assert c_id == 0x0000                   # client ID 2 bytes (shall be 0x0000)
    s_id = int.from_bytes(data[8 + 2 : 8 + 4], "big", signed=False)
    assert data[12] == 0x01                 # protocol version 1 byte (0x01)
    assert data[12 + 1] == 0x01             # interface version 1 byte (0x01)
    assert data[12 + 2] == 0x02             # message type 1 byte (0x02)
    assert data[12 + 3] == 0x00             # return code 1 byte (0x00)
    assert data[12 + 4] == 0xc0
    for i in range(3):
        assert data[12 + 5 + i] == 0x00     # reserved field 3 bytes
    for i in range(3):
        assert data[12 + 8 + i] == 0x00     # length of entries array
    assert data[12 + 11] == entries * 0x20  # last byte of entries array


def verify_subscribe(data, protocol, settings, eventGroup = []):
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
    assert length_of_entries_array == 64                    #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                                 #Reboot, Unicast, and EIDC flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    for it, eventgroup in enumerate(eventGroup):
        assert sd.entry_array[2 * it].type == 0x06                   #Subscribe
        assert sd.entry_array[2 * it].index_1 == it                 #Index1
        assert sd.entry_array[2 * it].index_2 == 0x0                 #Index2
        assert sd.entry_array[2 * it].n_opt_1 == 0x1
        assert sd.entry_array[2 * it].n_opt_2 == 0x0                 #
        assert sd.entry_array[2 * it].srv_id == 0x63                 #Service ID
        assert sd.entry_array[2 * it].inst_id == 0x13                #Instance ID
        assert sd.entry_array[2 * it].major_ver == 0x01              #Major Version
        assert sd.entry_array[2 * it].ttl == 0x00                    #Unsubscribe
        assert sd.entry_array[2 * it].res == 0                       #
        assert sd.entry_array[2 * it].cnt == 1                       #
        assert sd.entry_array[2 * it].eventgroup_id == eventgroup    #Event Group

        assert sd.entry_array[2 * it + 1].type == 0x06                  #Subscribe
        assert sd.entry_array[2 * it + 1].index_1 == it                 #Index1
        assert sd.entry_array[2 * it + 1].index_2 == 0x0                #Index2
        assert sd.entry_array[2 * it + 1].n_opt_1 == 0x1
        assert sd.entry_array[2 * it + 1].n_opt_2 == 0x0
        assert sd.entry_array[2 * it + 1].srv_id == 0x63                #Service ID
        assert sd.entry_array[2 * it + 1].inst_id == 0x13               #Instance ID
        assert sd.entry_array[2 * it + 1].major_ver == 0x01             #Major Version
        assert sd.entry_array[2 * it + 1].ttl == 0x17                   #TTL
        assert sd.entry_array[2 * it + 1].res == 0
        assert sd.entry_array[2 * it + 1].cnt == 1
        assert sd.entry_array[2 * it + 1].eventgroup_id == eventgroup   #Event Group

    # length_of_options_array = int.from_bytes(data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')                #
    # assert length_of_options_array == 32            #Length of options array (the single instance's options info)
    for option in sd.option_array:
        assert option.type == 0x04          #IPv4
        assert option.addr == network_settings.FUSION_IP
        assert option.l4_proto == 17    #UDP
        assert option.port == network_settings.UDP_FUSION_PORT

    verify_sd_serialization(data, 2)

def verify_unsubscribe(data, protocol, settings, eventGroup = []):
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
    assert length_of_entries_array == 32                    #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                                 #Reboot, Unicast, and EIDC flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    for it, eventgroup in enumerate(eventGroup):
        assert sd.entry_array[it].type == 0x06                   #Subscribe
        assert sd.entry_array[it].index_1 == it                 #Index1
        assert sd.entry_array[it].index_2 == 0x0                 #Index2
        assert sd.entry_array[it].n_opt_1 == 0x1
        assert sd.entry_array[it].n_opt_2 == 0x0                 #
        assert sd.entry_array[it].srv_id == 0x63                 #Service ID
        assert sd.entry_array[it].inst_id == 0x13                #Instance ID
        assert sd.entry_array[it].major_ver == 0x01              #Major Version
        assert sd.entry_array[it].res == 0                       #
        assert sd.entry_array[it].cnt == 1                       #
        assert sd.entry_array[it].eventgroup_id == eventgroup    #Event Group

    length_of_options_array = int.from_bytes(data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')
    # assert length_of_options_array == 24            #Length of options array (the single instance's options info)
    for option in sd.option_array:
        assert option.type == 0x04          #IPv4
        assert option.addr == network_settings.FUSION_IP
        assert option.l4_proto == 17    #UDP
        assert option.port == network_settings.UDP_FUSION_PORT

    verify_sd_serialization(data) 
#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_receive_findservice_send_offerservice(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends Offer Service
    '''
    assert control_channel.get_message(1, 5) == TestCommand.START_TEST
    control_channel.send_message(TestCommand.SEND_FIND)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND
    test_step = 'Receive multicast message (Find Service)'
    data = utils.get_sd_ignore_type(multicast_sd_sock, [0x01])
    test_step = 'Verify Find Service message'
    utils.verify_find(data)
    test_step = 'Send Offer Service'
    utils.send_offerservice(utils.protocol_type.UDP, settings, multicast_sd_sock)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_SERVICE
  

@order(2)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00266,PRS_SOMEIPSD_00800")
def test_subscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    expected_event_groups = [0x01, 0x02]
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00])
    sd = SD(data[len(SOMEIP()):len(data)])
    list_event_group_id = [sd.entry_array[0].eventgroup_id, sd.entry_array[2].eventgroup_id]    
    print(list_event_group_id)
    for eventgroup in expected_event_groups: 
        assert eventgroup in list_event_group_id
        test_step = 'Verify Subscribe message for eventgroup '
        print( 'index instance'+str(list_event_group_id.index(eventgroup)))
    verify_subscribe(data, utils.protocol_type.UDP, settings, list_event_group_id)
    send_subscribeAck(list_event_group_id[0],list_event_group_id[1], settings, unicast_sd_sock)         

@order(3)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_send_notification(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send notifications for brakeEvent and UpdateRate
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_byte_array(5, 1) == payload[9:]

    test_step = 'Send event 0xbb8 notification'
    payload = bytearray([0x00, 0x00, 0x03, 0xe8])
    payload_value = 1000
    payload = payload_value.to_bytes(4, 'big')
    data = utils.create_message(utils.someip_msg_info(0xbb8, 0x00, settings.session_id, "NOTIFICATION", payload))
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    msg = control_channel.get_byte_array(4,1)
    assert int.from_bytes(msg[:2], "little", signed=False) == payload_value
    

@order(4)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00266")
def test_unsubscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for unsubscribe message
    '''
    control_channel.send_message(TestCommand.SEND_UNSUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_UNSUBSCRIBE
    test_step = 'Receive UnSubscribe'
    print(test_step)
    expected_event_groups = [0x01, 0x02]
    data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
    sd = SD(data[len(SOMEIP()):len(data)])
    list_event_group_id = [sd.entry_array[0].eventgroup_id, sd.entry_array[1].eventgroup_id]    
    for eventgroup in expected_event_groups: 
        assert eventgroup in list_event_group_id
        test_step = 'Verify Subscribe message for eventgroup '
        print( 'index instance'+str(list_event_group_id.index(eventgroup)))
    verify_unsubscribe(data, utils.protocol_type.UDP, settings, list_event_group_id)
    time.sleep(0.1)