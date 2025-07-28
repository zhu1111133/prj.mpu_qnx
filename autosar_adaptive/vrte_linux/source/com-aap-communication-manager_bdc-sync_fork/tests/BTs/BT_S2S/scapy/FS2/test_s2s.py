from test_utils import *

import pytest
import time
import sys
import os

# This is needed to be able to find settings.py
sys.path.append(os.path.dirname(os.path.dirname(__file__)))
from settings import *

# Defines
order = pytest.mark.order

# Ip of the scapy machine
SRC_IP = '192.168.111.11'
# Ip of the adaptive machine
DST_IP = '192.168.111.10'

class ProfileCheckStatus(Enum):
    kOk            = 0
    kRepeated      = 1
    kWrongSequence = 2
    kError         = 3
    kCheckDisabled = 4

class SMState(Enum):
    kValid          = 0
    kNoData         = 1
    kInit           = 2
    kInvalid        = 3
    kStateMDisabled = 4

@pytest.fixture(name="get_settings", scope="module")
def fixture_get_settings():
    settings = Settings(SRC_IP, DST_IP)
    yield settings


@pytest.fixture(name="sockets", scope="module")
def fixture_setup_sockets():
    subscribe_socket = Socket(SRC_IP, SD_PORT, TransportProtocol.UDP, True, True)
    send_notif_socket = Socket(SRC_IP, 5001, TransportProtocol.UDP, True)
    recv_notif_socket = Socket(SRC_IP, 5000, TransportProtocol.UDP, True)
    control_server_socket = Socket(SRC_IP, 5200, TransportProtocol.TCP, True)
    yield subscribe_socket, send_notif_socket, recv_notif_socket, control_server_socket

def e2e_check(settings, send_socket, recv_socket, send_payload, expected_payload, expected_sm_state, expected_profile_check_status):
    send_s2s_notification(send_socket.socket, settings.notificationE2E, send_payload)
    if recv_socket is not None:
        wait_for_s2s_notification(recv_socket.socket, settings.notificationE2E, expected_payload, 1)
        settings.control_connection.send(bytearray([RequestType.kGetLatestStructE2E.value]))
        response = settings.control_connection.recv(24)
        # StructE2E.group1.a
        assert int.from_bytes(response[:2], "little", signed=False) == 0xff
        # StructE2E.group2.a
        assert int.from_bytes(response[2:4], "little", signed=False) == 0xfe
        # StructE2E.group2.b
        assert int.from_bytes(response[4:6], "little", signed=False) == 0xfffd
        # StructE2E.group3.a
        assert int.from_bytes(response[6:8], "little", signed=False) == 0x01
        # StructE2E.group4.a
        assert int.from_bytes(response[8:16], "little", signed=False) == 0xfffffffffffffffc
        # StructE2E.group5.b
        assert int.from_bytes(response[16:17], "little", signed=False) == 0xfb
        # StructE2E.data6
        assert int.from_bytes(response[17:], "little", signed=False) == 0x01
    else:
        time.sleep(0.1)
    
    settings.control_connection.send(bytearray([RequestType.kGetSMState.value]))
    response = settings.control_connection.recv(1)
    assert response[0] == expected_sm_state.value
    
    settings.control_connection.send(bytearray([RequestType.kGetE2EStatus.value]))
    response = settings.control_connection.recv(1)
    assert response[0] == expected_profile_check_status.value

@order(1)
def test_s2s_setup_skeleton_proxy(sockets, get_settings):
    subscribe_socket, _, _, control_server_socket = sockets
    settings = get_settings

    settings.control_connection, _ = control_server_socket.socket.accept()

    print('Wait for skeleton with id 19 to be offered from the other machine')
    wait_for_offer_service(GlobalSockets.sd.socket, settings.instance_19)

    print('Offer service with id 20')
    offer_service(GlobalSockets.sd.socket, settings.instance_20, SRC_IP)

    print('Wait for event subscribe for instance 20')
    wait_for_subscribes(subscribe_socket.socket, settings.instance_20, settings.event_groups)

    print('Subscribe to events offered by the other machine')
    subscribe(subscribe_socket.socket, settings.instance_19, settings.ips, settings.event_groups)

    print('Wait to receive acknowledgement from event subscriptions')
    wait_for_subscribe_ack(subscribe_socket.socket, settings.instance_19, settings.event_groups)

    # Small sleep to avoid race condition in the gateway between subscribe and send event
    time.sleep(0.1)

@order(2)
def test_s2s_payload(sockets, get_settings):
    _, send_notif_socket, recv_notif_socket, _ = sockets
    settings = get_settings

    send_s2s_notification(send_notif_socket.socket, settings.notificationU8, PAYLOAD_U8)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationU8, PAYLOAD_U8, 1)
    settings.control_connection.send(bytearray([RequestType.kGetLatestU8.value]))
    response = settings.control_connection.recv(1)
    # because of the s2s configuration the actual event value should be 2
    assert int.from_bytes(response, "little", signed=False) == 2


    send_s2s_notification(send_notif_socket.socket, settings.notificationU32, PAYLOAD_U32)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationU32, PAYLOAD_U32, 1)
    settings.control_connection.send(bytearray([RequestType.kGetLatestU32.value]))
    response = settings.control_connection.recv(4)
    # because of the s2s configuration the actual event value should be 112233
    assert int.from_bytes(response, "little", signed=False) == 112233

    send_s2s_notification(send_notif_socket.socket, settings.notificationI16, PAYLOAD_I16)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationI16, PAYLOAD_I16, 1)
    settings.control_connection.send(bytearray([RequestType.kGetLatestI16.value]))
    response = settings.control_connection.recv(2)
    # because of the s2s configuration the actual event value should be -3
    assert int.from_bytes(response, "little", signed=True) == -3

    send_s2s_notification(send_notif_socket.socket, settings.notificationI32, PAYLOAD_I32)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationI32, PAYLOAD_I32, 1)
    settings.control_connection.send(bytearray([RequestType.kGetLatestI32.value]))
    response = settings.control_connection.recv(4)
    # because of the s2s configuration the actual event value should be -512
    assert int.from_bytes(response, "little", signed=True) == -512

    send_s2s_notification(send_notif_socket.socket, settings.notificationStruct, PAYLOAD_STRUCT)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationStruct, PAYLOAD_STRUCT, 1)
    settings.control_connection.send(bytearray([RequestType.kGetLatestStruct.value]))
    response = settings.control_connection.recv(16)
    # Struct.Data1
    assert int.from_bytes(response[:8], "little", signed=False) == 0xaabbccddee
    # Struct.Data2.a
    assert int.from_bytes(response[8:9], "little", signed=True) == 23
    # Struct.Data2.b
    assert int.from_bytes(response[10:12], "little", signed=False) == 734
    # Struct.Data3.a
    assert int.from_bytes(response[12:13], "little", signed=True) == -7
    # Struct.Data3.b
    assert int.from_bytes(response[14:16], "little", signed=False) == 512

    send_s2s_notification(send_notif_socket.socket, settings.notificationArray, PAYLOAD_ARRAY)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationArray, PAYLOAD_ARRAY, 1)
    settings.control_connection.send(bytearray([RequestType.kGetLatestArray.value]))
    response = settings.control_connection.recv(10)
    # The array should be exactly the same as the payload
    assert response == PAYLOAD_ARRAY


@order(2)
def test_s2s_e2e(sockets, get_settings):
    _, send_notif_socket, recv_notif_socket, _ = sockets
    settings = get_settings
    
    settings.control_connection.send(bytearray([RequestType.kGetSMState.value]))
    response = settings.control_connection.recv(1)
    # Initial state of the StateMachine should be kNoData
    assert response[0] == SMState.kNoData.value

    # After the first kOk notification the StateMachine should be kInit
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_1_OK, PAYLOAD_E2E_1_OK, SMState.kInit, ProfileCheckStatus.kOk)

    # Because Profile 11 MinOkStateInit is configured as 3, the StateMachine should still be kInit for the next two kOk notifications
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_2_OK, PAYLOAD_E2E_2_OK, SMState.kInit, ProfileCheckStatus.kOk)
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_3_OK, PAYLOAD_E2E_3_OK, SMState.kInit, ProfileCheckStatus.kOk)

    # On the fourth kOk notification, the StateMachine should transition to kValid
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_4_OK, PAYLOAD_E2E_4_OK, SMState.kValid, ProfileCheckStatus.kOk)

    # Because Profile 11 MinErrorStateValid is configured as 3, the StateMachine should transition to kInvalid after 4 kError notifications,
    # until then it should remain in kValid
    e2e_check(settings, send_notif_socket, None, PAYLOAD_E2E_5_NOK, None, SMState.kValid, ProfileCheckStatus.kError)

    # Notifications with kRepeated and kWrongSequence should not have an influence on the StateMachine
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_6_OK, PAYLOAD_E2E_5_OK, SMState.kValid, ProfileCheckStatus.kOk)
    e2e_check(settings, send_notif_socket, None, PAYLOAD_E2E_7_REPETED, None, SMState.kValid, ProfileCheckStatus.kRepeated)
    e2e_check(settings, send_notif_socket, None, PAYLOAD_E2E_8_WRONG_SEQUENCE, None, SMState.kValid, ProfileCheckStatus.kWrongSequence)

    e2e_check(settings, send_notif_socket, None, PAYLOAD_E2E_9_NOK, None, SMState.kValid, ProfileCheckStatus.kError)
    e2e_check(settings, send_notif_socket, None, PAYLOAD_E2E_10_NOK, None, SMState.kValid, ProfileCheckStatus.kError)
    # On the fourth kError notification, the StateMachine should transition to kInvalid
    e2e_check(settings, send_notif_socket, None, PAYLOAD_E2E_11_NOK, None, SMState.kInvalid, ProfileCheckStatus.kError)

    # StateMachine should transition back to kValid after 3 kOk notifications
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_12_OK, PAYLOAD_E2E_6_OK, SMState.kInvalid, ProfileCheckStatus.kOk)
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_13_OK, PAYLOAD_E2E_7_OK, SMState.kInvalid, ProfileCheckStatus.kOk)
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_14_OK, PAYLOAD_E2E_8_OK, SMState.kValid, ProfileCheckStatus.kOk)
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_15_OK, PAYLOAD_E2E_9_OK, SMState.kValid, ProfileCheckStatus.kOk)

    settings.control_connection.send(bytearray([RequestType.kGetSMStateFromNonE2E.value]))
    response = settings.control_connection.recv(1)
    # The StateMachine state of e non E2E event should be kStateMDisabled
    assert response[0] == SMState.kStateMDisabled.value

