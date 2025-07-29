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
class someip_dynamic_Notification_UDP_server():
    pass

class TestCommand(str, Enum):
    START_TEST = 'S'
    SEND_SUBSCRIBE = '1'
    SEND_UNSUBSCRIBE = '2'
    RECEIVED_SERVICE = '4'
    SEND_FIND = '5'
    UPDATE_RATE_GETTER_TIMEOUT = '7'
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

#------------------------------------------------------------------------------
#                                 Tests
#------------------------------------------------------------------------------

@order(1)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00127,PRS_SOMEIPSD_00128,TPS_MANI_03042__SOMEIP_00001")
def test_receive_findservice_send_wrong_offer(unicast_sd_sock, multicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for Find Service and then sends offers with unknown parameters
    '''
    assert control_channel.get_message(1, 5) == TestCommand.START_TEST
    control_channel.send_message(TestCommand.SEND_FIND)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_FIND
    test_step = 'Receive multicast message (Find Service)'
    test_step = "In the 'get_sd' unicast_sd_sock is used as input which use SD_PORT"
    data = utils.get_sd(multicast_sd_sock)
    test_step = 'Verify A Service Entry Type: Find Service message'
    utils.verify_find(data, major_ver=0xfd, minor_ver=0xffffffff)
    test_step = "Sending offer with unknown major version"
    print(test_step)
    utils.send_offerservice(utils.protocol_type.UDP, settings, unicast_sd_sock, major_ver=0xae, minor_ver=1)
    with pytest.raises(socket.timeout):
        assert control_channel.get_message(1, 1) == TestCommand.EXIT
        pytest.fail('Offer with unknown major version was not ignored')

    test_step = "Sending offer with unknown instance id"
    print(test_step)
    utils.send_offerservice(utils.protocol_type.UDP, settings, unicast_sd_sock, major_ver=0xfd, minor_ver=1, inst_id=0x50)
    with pytest.raises(socket.timeout):
        assert control_channel.get_message(1, 1) == TestCommand.EXIT
        pytest.fail('Offer with unknown instance id was not ignored')

@order(2)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00351,PRS_SOMEIPSD_00220,PRS_SOMEIPSD_00600,PRS_SOMEIPSD_00601,PRS_SOMEIPSD_00603,PRS_SOMEIPSD_00267,PRS_SOMEIPSD_00268,PRS_SOMEIPSD_00156,PRS_SOMEIPSD_00161,PRS_SOMEIPSD_00162,PRS_SOMEIPSD_00163,PRS_SOMEIPSD_00164,PRS_SOMEIPSD_00845,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03021__SOMEIP_00001,TPS_MANI_03619__SOMEIP_00001")
def test_send_offerservice(multicast_sd_sock, unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Sends Offer Service
    '''
    test_step = 'Send Offer Service'
    test_step = "In the 'send_offerservice' function, port used to send the message is SD_PORT" 
    utils.send_offerservice(utils.protocol_type.UDP, settings, unicast_sd_sock, major_ver=0xfd, minor_ver=1)
    assert control_channel.get_message(1, 1) == TestCommand.RECEIVED_SERVICE

@order(3)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIP_00703,PRS_SOMEIP_00933,PRS_SOMEIP_00934,PRS_SOMEIP_00052,PRS_SOMEIP_00053,PRS_SOMEIP_00187,PRS_SOMEIPSD_00462,SWS_CM_80027__SOMEIP,PRS_SOMEIPSD_00305,PRS_SOMEIPSD_00306,PRS_SOMEIPSD_00602,PRS_SOMEIPSD_00845,TPS_MANI_03007__SOMEIP_00001,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03052__SOMEIP_00001,TPS_MANI_03064__SOMEIP_00001,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03008__SOMEIP_00001,TPS_MANI_03023__SOMEIP_00001,TPS_MANI_03024__SOMEIP_00001")
def test_subscribe(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    expected_event_groups = {0x01, 0x02, 0x03, 0x04}
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        received_event_groups.add(event_group)
        test_step = 'Verify an Eventgroup Entry Type: Subscribe message for eventgroup '+hex(event_group)
        # check other fields except event group here:
        utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings, major_ver=0xfd)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock, major_ver=0xfd)
    assert expected_event_groups == received_event_groups # subs for all events received

@order(4)
@tests("SC_DSOMEIP_LIB,PRS_SOMEIP_00925,PRS_SOMEIP_00926,PRS_SOMEIP_00909,PRS_SOMEIP_00183,PRS_SOMEIP_00139,PRS_SOMEIP_00943,TPS_MANI_03235__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001,TPS_MANI_03051__SOMEIP_00001,TPS_MANI_03057__SOMEIP_00001")
def test_send_notification(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, 0, "NOTIFICATION", payload), iface_ver=0xfd)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_byte_array(5, 1) == payload[9:]

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xfd])
    data = utils.create_message(utils.someip_msg_info(0x02, 0x00, 0, "NOTIFICATION", payload), iface_ver=0xfd)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_byte_array(1, 1) == payload[9:]
    
    test_step = 'Send event 0xbbc notification'
    payload = 0xffff
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, 0, "NOTIFICATION", payload.to_bytes(2, 'big')), iface_ver=0xfd)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert int.from_bytes(control_channel.get_byte_array(2, 1), 'little', signed=False) == payload


@order(5)
@tests("SC_DSOMEIP_SD_LIB,PRS_SOMEIPSD_00126,PRS_SOMEIPSD_00129,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001")
def test_send_wrong_notification(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Send notifications with unknown service and eventgroup IDs
    '''
    payload = 0xffff

    test_step = 'Send notification with unknown service id'
    print(test_step)
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, 0, "NOTIFICATION", payload.to_bytes(2, 'big')), iface_ver=0xfd, srv_id=0x20)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    with pytest.raises(socket.timeout):
        assert int.from_bytes(control_channel.get_byte_array(2, 1), 'little', signed=False) == payload
        pytest.fail('Notification with unknown service id not ignored')

    test_step = 'Send notification with unknown eventgroup id'
    print(test_step)
    data = utils.create_message(utils.someip_msg_info(0x10, 0x00, 0, "NOTIFICATION", payload.to_bytes(2, 'big')), iface_ver=0xfd)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    with pytest.raises(socket.timeout):
        assert int.from_bytes(control_channel.get_byte_array(2, 1), 'little', signed=False) == payload
        pytest.fail('Notification with unknown eventgroup id not ignored')


@order(6)
@tests("SC_DSOMEIP_SD_LIB,SC_DSOMEIP_LIB,PRS_SOMEIPSD_00452,PRS_SOMEIPSD_00270,PRS_SOMEIPSD_00845,TPS_MANI_03040__SOMEIP_00001,TPS_MANI_03041__SOMEIP_00001,TPS_MANI_03042__SOMEIP_00001")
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

    expected_event_groups = {0x01, 0x02, 0x03, 0x04}
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        test_step = 'Verify UnSubscribe message'
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_event_groups.add(event_group)
        # check other fields here:
        utils.verify_unsubscribe(data, event_group, utils.protocol_type.UDP, settings, major_ver=0xfd)
    assert received_event_groups == expected_event_groups # all event subs received


@order(7)
@tests("SC_DSOMEIP_SD_LIB")
def test_subscribe_again(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for subscribe messages and sends subscribe ack
    '''
    control_channel.send_message(TestCommand.SEND_SUBSCRIBE)
    assert control_channel.get_message(1, 1) == TestCommand.SEND_SUBSCRIBE
    expected_event_groups = {0x01, 0x02, 0x03, 0x04} # , 0x04, 0x07}
    received_event_groups = set()
    while received_event_groups < expected_event_groups:
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = utils.get_sd_ignore_type(unicast_sd_sock, [0x00, 0x01])
        event_group = utils.get_event_group(data)
        if event_group == -1:
            continue
        received_event_groups.add(event_group)
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        # check other fields:
        utils.verify_subscribe(data, event_group, utils.protocol_type.UDP, settings, major_ver=0xfd)
        test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
        utils.send_subscribeAck(event_group, settings, unicast_sd_sock, major_ver=0xfd)
    assert received_event_groups == expected_event_groups # all event subs received

@order(8)
@tests("SC_DSOMEIP_SD_LIB")
def test_send_notification_again(unicast_udp_radar_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for requests for RearObjectDistance Field Get and sends the correct responses
    '''
    test_step = 'Send event 0x01 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x05, 0x10, 0x20, 0x30, 0x40, 0x02])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, 0, "NOTIFICATION", payload), iface_ver=0xfd)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_byte_array(5, 1) == payload[9:]

    test_step = 'Send event 0x02 notification'
    payload = bytearray([0x00, 0x00, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x01, 0xff])
    data = utils.create_message(utils.someip_msg_info(0x01, 0x00, 0, "NOTIFICATION", payload), iface_ver=0xfd)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert control_channel.get_byte_array(1, 1) == payload[9:]

    test_step = 'Send event 0xbbc notification'
    payload = 0xffff
    data = utils.create_message(utils.someip_msg_info(0xbbc, 0x00, 0, "NOTIFICATION", payload.to_bytes(2, 'big')), iface_ver=0xfd)
    utils.send_message(data, utils.protocol_type.UDP, settings, unicast_udp_radar_sock)
    assert int.from_bytes(control_channel.get_byte_array(2, 1), 'little', signed=False) == payload


@order(9)
@tests("SC_DSOMEIP_LIB,SC_DSOMEIP_CFG_MNGR_LIB,CUSTOM_PARAM_SOMEIP_00001")
def test_update_rate_getter_timeout(unicast_sd_sock, control_channel: serv_sock_utils.ServSock):
    '''
    Test Design
    -----------

    Waits for UpdateRate field getter timeout

    Timeout should occurr because of configured method_response_timeout value in the design of Machine ma2:

    <MACHINE-DESIGN>
        <SHORT-NAME>MachineDesign_MA2</SHORT-NAME>
        <ADMIN-DATA>
            <SDGS>
            <SDG GID="DSOMEIP-CONFIG">
                <SD GID=" method_response_timeout">1</SD>
            </SDG>
            </SDGS>
        </ADMIN-DATA>
        ...
    '''
    CONFIGURED_METHOD_REPONSE_TIMEOUT = 1
    SAFETY_MARGIN = 2
    control_channel.send_message(TestCommand.UPDATE_RATE_GETTER_TIMEOUT)
    # After CONFIGURED_METHOD_REPONSE_TIMEOUT seconds, the someip method times out,
    # we allow for 2 more seconds to ensure the message on control channel arrives.
    test_step = 'Wait for method response timeout confirmation from client'
    assert control_channel.get_message(1, CONFIGURED_METHOD_REPONSE_TIMEOUT + SAFETY_MARGIN) == TestCommand.UPDATE_RATE_GETTER_TIMEOUT
