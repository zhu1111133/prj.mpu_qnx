# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

from test_utils import *
from e2e_calculations import *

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
        settings.control_connection.send(bytearray([ScapyRequest.kGetLatestStructE2E.value]))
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
        # StructE2E.group5.a
        assert int.from_bytes(response[16:17], "little", signed=False) == 0xfb
        # StructE2E.data6
        assert int.from_bytes(response[17:], "little", signed=False) == 0x01
    else:
        time.sleep(0.1)
    
    settings.control_connection.send(bytearray([ScapyRequest.kGetSMState.value]))
    response = settings.control_connection.recv(1)
    assert response[0] == expected_sm_state.value
    
    settings.control_connection.send(bytearray([ScapyRequest.kGetE2EStatus.value]))
    response = settings.control_connection.recv(1)
    assert response[0] == expected_profile_check_status.value

def get_payload_e2e(counter_bytes, insert_error=False):
    data1 = get_profile_4_s2s_payload(counter_bytes, [0xff], [0x00, 0x00, 0x00, 0x65])
    data2 = get_profile_5_s2s_payload(counter_bytes[1:], [0x55, 0xfe, 0xfd, 0xff], [0x00, 0x66])
    data3 = get_profile_6_s2s_payload(counter_bytes[1:], [0x01], [0x00, 0x67])
    data4 = get_profile_7_s2s_payload([0x00, 0x00] + counter_bytes, [0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff], [0x00, 0x00, 0x00, 0x68])
    profile11_counter = counter_bytes[1] % 0x0F
    data5 = get_profile_11_s2s_payload(profile11_counter.to_bytes(1, 'big'), [0xfb], [0x00, 0x69], DataIdMode.NIBBLE, insert_error)
    payload_e2e = data1 + bytes([0x55]) + data2 + bytes([0x55, 0x55]) + data3 + bytes([0x55, 0x55]) + data4 + data5 + bytes([0x01, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55])
    return payload_e2e

@order(1)
def test_profile_check_status(sockets, get_settings):
    subscribe_socket, send_notif_socket, _, control_server_socket = sockets
    settings = get_settings
    settings.control_connection, _ = control_server_socket.socket.accept()
    stop_test = False
    max_delta_counter = 13
    e2e_counter = 0
    e2e2_counter = 0
    while not stop_test:
        control_message = settings.control_connection.recv(1)
        if len(control_message) != 1:
            stop_test = True
        elif control_message[0] == AdaptiveRequest.OFFER_INSTANCE.value:
            wait_for_find_service(GlobalSockets.sd.socket, settings.instance_20)
            offer_service(GlobalSockets.sd.socket, settings.instance_20, SRC_IP)
        elif control_message[0] == AdaptiveRequest.WAIT_FOR_EVENTS_SUBSCRIBE.value:
            wait_for_subscribes(subscribe_socket.socket, settings.instance_20, settings.event_groups)
        elif control_message[0] == AdaptiveRequest.SEND_E2E_KOK_EVENTS.value:
            counter_bytes = list(struct.pack('>H', e2e_counter))
            payload_e2e = get_payload_e2e(counter_bytes)
            send_s2s_notification(send_notif_socket.socket, settings.notificationE2E, payload_e2e)
            e2e_counter += 1
        elif control_message[0] == AdaptiveRequest.SEND_E2E_KREPEATED_EVENTS.value:
            counter_bytes = list(struct.pack('>H', e2e_counter - 1))
            payload_e2e = get_payload_e2e(counter_bytes)
            send_s2s_notification(send_notif_socket.socket, settings.notificationE2E, payload_e2e)
        elif control_message[0] == AdaptiveRequest.SEND_E2E_KWRONGSEQUENCE_EVENTS.value:
            counter_bytes = list(struct.pack('>H', e2e_counter + max_delta_counter + 1))
            payload_e2e = get_payload_e2e(counter_bytes)
            send_s2s_notification(send_notif_socket.socket, settings.notificationE2E, payload_e2e)
            e2e_counter += max_delta_counter + 2
        elif control_message[0] == AdaptiveRequest.SEND_E2E_KERROR_EVENTS.value:
            counter_bytes = list(struct.pack('>H', e2e_counter))
            payload_e2e = get_payload_e2e(counter_bytes, insert_error=True)
            send_s2s_notification(send_notif_socket.socket, settings.notificationE2E, payload_e2e)
            e2e_counter += 1
        elif control_message[0] == AdaptiveRequest.SEND_E2E2_KOK_EVENTS.value:
            counter_bytes = list(struct.pack('>H', e2e2_counter))
            payload_e2e = get_payload_e2e(counter_bytes)
            send_s2s_notification(send_notif_socket.socket, settings.notificationE2E2, payload_e2e)
            e2e2_counter += 1
        elif control_message[0] == AdaptiveRequest.SEND_E2E2_KREPEATED_EVENTS.value:
            counter_bytes = list(struct.pack('>H', e2e2_counter - 1))
            payload_e2e = get_payload_e2e(counter_bytes)
            send_s2s_notification(send_notif_socket.socket, settings.notificationE2E2, payload_e2e)
        elif control_message[0] == AdaptiveRequest.SEND_E2E2_KWRONGSEQUENCE_EVENTS.value:
            counter_bytes = list(struct.pack('>H', e2e2_counter + max_delta_counter + 1))
            payload_e2e = get_payload_e2e(counter_bytes)
            send_s2s_notification(send_notif_socket.socket, settings.notificationE2E2, payload_e2e)
            e2e2_counter += max_delta_counter + 2
        elif control_message[0] == AdaptiveRequest.SEND_E2E2_KERROR_EVENTS.value:
            counter_bytes = list(struct.pack('>H', e2e2_counter))
            payload_e2e = get_payload_e2e(counter_bytes, insert_error=True)
            send_s2s_notification(send_notif_socket.socket, settings.notificationE2E2, payload_e2e)
            e2e2_counter += 1
        elif control_message[0] == AdaptiveRequest.RESET_COUNTER.value:
            e2e_counter = 0
            e2e2_counter = 0
        elif control_message[0] == AdaptiveRequest.EXIT_TEST_CASE.value:
            break

@order(2)
def test_s2s_setup_skeleton_proxy(sockets, get_settings):
    """
    .. test_spec:: test_s2s_setup_skeleton_proxy
        :id: TS_BT_S2S_test_s2s_setup_skeleton_proxy
        :status: accepted
        :tests: SB_LIB_COM_MNGR, SB_LIB_PIPC
        :tags: test_interface
        
        **Test Scope**
            Test if S2S config is working correctly.

        **Test Design**
            Test consists of creating two skeletons and two proxies that are using the same service interface.
            App1 will create a skeleton with id 19 and a proxy with id 20, while Scapy will create a skeleton 
            with id 20 and a proxy with id 19. All events have S2S configured.
            eventE2E also has E2E configured.

        **Test Steps**
            1. App1 offers service 19 and creates client 20.
            2. Scapy Offers service 20 and creates client 19.
            3. App1 subscribes to service 20 from Scapy.
            4. Scapy subscribes to service 19 from App1.
    """
    subscribe_socket, _, _, control_server_socket = sockets
    settings = get_settings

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

@order(3)
def test_s2s_payload(sockets, get_settings):
    """
    .. test_spec:: test_s2s_payload
        :id: TS_BT_S2S_test_s2s_payload
        :status: accepted
        :tests: SWS_CM_EXT_80026_1, BP_DEP_ARA_SOMEIP, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
        :tags: test_req_based

        **Test Design**
            Send s2s notifications to App1, and expect that the same information is returned back.

            SWS_CM_EXT_80026_1: If SomeipEventDeployment.serializer is set to signalBased then the S2S SOMEIP message format
            is used. We are creating this message in send_s2s_notification which the gateway from the adaptive side should
            accept. When an app from adaptive side sends a S2S notification, the gateway should send it in the same SOMEIP
            message format - which is checked in wait_for_s2s_notification.

        **Test Steps**
            1. Send notification uint8 and check the value from App1
                **Expected Result:**
                positive

            2. Send notification uint32 and check the value from App1
                **Expected Result:**
                positive

            3. Send notification int16 and check the value from App1
                **Expected Result:**
                positive

            4. Send notification int32 and check the value from App1
                **Expected Result:**
                positive

            5. Send notification Stuct and check the value from App1
                **Expected Result:**
                positive

            6. Send notification Array and check the value from App1
                **Expected Result:**
                positive
            
            7. Send notification Enum and check the value from App1
                **Expected Result:**
                positive    
    """
    _, send_notif_socket, recv_notif_socket, _ = sockets
    settings = get_settings

    send_s2s_notification(send_notif_socket.socket, settings.notificationU8, PAYLOAD_U8)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationU8, PAYLOAD_U8, 1)
    settings.control_connection.send(bytearray([ScapyRequest.kGetLatestU8.value]))
    response = settings.control_connection.recv(1)
    # because of the s2s configuration the actual event value should be 2
    assert int.from_bytes(response, "little", signed=False) == 2


    send_s2s_notification(send_notif_socket.socket, settings.notificationU32, PAYLOAD_U32)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationU32, PAYLOAD_U32, 1)
    settings.control_connection.send(bytearray([ScapyRequest.kGetLatestU32.value]))
    response = settings.control_connection.recv(4)
    # because of the s2s configuration the actual event value should be 112233
    assert int.from_bytes(response, "little", signed=False) == 112233

    send_s2s_notification(send_notif_socket.socket, settings.notificationI16, PAYLOAD_I16)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationI16, PAYLOAD_I16, 1)
    settings.control_connection.send(bytearray([ScapyRequest.kGetLatestI16.value]))
    response = settings.control_connection.recv(2)
    # because of the s2s configuration the actual event value should be -3
    assert int.from_bytes(response, "little", signed=True) == -3

    send_s2s_notification(send_notif_socket.socket, settings.notificationI32, PAYLOAD_I32)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationI32, PAYLOAD_I32, 1)
    settings.control_connection.send(bytearray([ScapyRequest.kGetLatestI32.value]))
    response = settings.control_connection.recv(4)
    # because of the s2s configuration the actual event value should be -512
    assert int.from_bytes(response, "little", signed=True) == -512

    send_s2s_notification(send_notif_socket.socket, settings.notificationStruct, PAYLOAD_STRUCT)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationStruct, PAYLOAD_STRUCT, 1)
    settings.control_connection.send(bytearray([ScapyRequest.kGetLatestStruct.value]))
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
    settings.control_connection.send(bytearray([ScapyRequest.kGetLatestArray.value]))
    response = settings.control_connection.recv(10)
    # The array should be exactly the same as the payload
    assert response == PAYLOAD_ARRAY

    send_s2s_notification(send_notif_socket.socket, settings.notificationEnum, PAYLOAD_ENUM)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationEnum, PAYLOAD_ENUM, 1)
    settings.control_connection.send(bytearray([ScapyRequest.kGetLatestEnum.value]))
    response = settings.control_connection.recv(2)
    # The enum should be exactly the same as the payload
    assert response == PAYLOAD_ENUM

@order(4)
def test_s2s_e2e(sockets, get_settings):
    """
    .. test_spec:: test_s2s_e2e
        :id: TS_BT_S2S_test_s2s_e2e
        :status: accepted
        :tests: PRS_E2E_UC_00055, PRS_E2E_UC_00320, PRS_E2E_UC_00173,
                SWS_CM_EXT_90421_1, SWS_CM_EXT_90413, SWS_CM_EXT_90417, SWS_CM_EXT_10475,
                SB_LIB_COM_MNGR, SB_LIB_PIPC, SC_COM_E2E, SC_COM_S2S
        :tags: test_req_based

        **Test Design**
            Send s2s e2e notifications to App1, and expect that the same information is returned back
            for the cases were the notification check is kOk.

            PRS_E2E_UC_00055: multi-Byte data must be in the same order as the underlying communication network.
            Because we are using SOMEIP, the network byte order is Big Endian. Because of this, all payload protected
            ISignals have PACKING-BYTE-ORDER configured as MOST-SIGNIFICANT-BYTE-LAST. For example PAYLOAD_E2E_1_OK has
            payload protected by profile07 as 0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff - which means that the actual
            value is 0xfffffffffffffffc.

            PRS_E2E_UC_00320: the data to be protected must be multiple of 8 bits and aligned. The E2E ISignals and the 
            Payload ISignals are configured as multiple of 8 bits and are bite aligned (START-POSITION is divisible by 8).
            Because we are sending payloads according to the specification, we are expecting to get a check status on App1
            with kOk(if the payload is ok), or to get kError/kRepeted or kWrongSenquence if there is something wrong with the E2E header.
            Note: If the configuration is not according to specification, then ProfileDisabled will be used.

            PRS_E2E_UC_00173: unused areas of a messages should be filled with the value configured in ISignalIpdu.unusedBitPattern.
            We have the ISignalIpdu.unusedBitPattern configured as 0x55, which means that the unused areas should be filled with that
            value by the sender. For example, the last bytes from PAYLOAD_E2E_1_OK are 0x55, and we expect that App1 will fill out those
            values. This is checked in wait_for_s2s_notification.

            SWS_CM_EXT_10475: In app1, send the SMState obtained using GetE2EStateMachineState() to scapy and verify that it is as expected.

        **Test Steps**
            1. Check the initial state of the StateMachine to be kNoData
                **Expected Result:**
                positive

            2. Check that after the first kOk Notification the StateMachine transitions to kInit
                **Expected Result:**
                positive

            3. Check that after another 3 kOk Notifications the StateMachine transitions to kValid
                **Expected Result:**
                positive

            4. Check that the StateMachine transitions to kInvalid after 5 kError Notifications.
               Additionally, Notifications with kRepeated and kWrongSequence should not have an influence on the StateMachine.
                **Expected Result:**
                positive

            5. Check that the StateMachine transitions to kValid after 4 kOk notifications
                **Expected Result:**
                positive

            6. Check that the state of a non E2E event is kStateMDisabled
                **Expected Result:**
                positive

            7. Check that the status of a non E2E event is kCheckDisabled
                **Expected Result:**
                positive
    """
    _, send_notif_socket, recv_notif_socket, _ = sockets
    settings = get_settings
    
    settings.control_connection.send(bytearray([ScapyRequest.kGetSMState.value]))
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

    # Because Profile 11 MaxErrorStateValid is configured as 4, the StateMachine should transition to kInvalid after 5 kError notifications,
    # until then it should remain in kValid
    e2e_check(settings, send_notif_socket, None, PAYLOAD_E2E_5_NOK, None, SMState.kValid, ProfileCheckStatus.kError)

    # Notifications with kRepeated and kWrongSequence should not have an influence on the StateMachine
    e2e_check(settings, send_notif_socket, recv_notif_socket, PAYLOAD_E2E_6_OK, PAYLOAD_E2E_5_OK, SMState.kValid, ProfileCheckStatus.kOk)
    e2e_check(settings, send_notif_socket, None, PAYLOAD_E2E_7_REPETED, None, SMState.kValid, ProfileCheckStatus.kRepeated)
    e2e_counter = 7

    max_delta_counter = 13
    counter_bytes = list(struct.pack('>H', e2e_counter + max_delta_counter + 1))
    payload_e2e = get_payload_e2e(counter_bytes)
    e2e_check(settings, send_notif_socket, None, payload_e2e, None, SMState.kValid, ProfileCheckStatus.kWrongSequence)
    e2e_counter += max_delta_counter + 2

    counter_bytes = list(struct.pack('>H', e2e_counter))
    payload_e2e = get_payload_e2e(counter_bytes, insert_error=True)
    e2e_check(settings, send_notif_socket, None, payload_e2e, None, SMState.kValid, ProfileCheckStatus.kError)
    e2e_counter += 1

    counter_bytes = list(struct.pack('>H', e2e_counter))
    payload_e2e = get_payload_e2e(counter_bytes, insert_error=True)
    e2e_check(settings, send_notif_socket, None, payload_e2e, None, SMState.kValid, ProfileCheckStatus.kError)
    e2e_counter += 1

    counter_bytes = list(struct.pack('>H', e2e_counter))
    payload_e2e = get_payload_e2e(counter_bytes, insert_error=True)
    e2e_check(settings, send_notif_socket, None, payload_e2e, None, SMState.kValid, ProfileCheckStatus.kError)
    e2e_counter += 1

    counter_bytes = list(struct.pack('>H', e2e_counter))
    payload_e2e = get_payload_e2e(counter_bytes, insert_error=True)
    # On the fifth kError notification, the StateMachine should transition to kInvalid
    e2e_check(settings, send_notif_socket, None, payload_e2e, None, SMState.kInvalid, ProfileCheckStatus.kError)
    e2e_counter += 1

    # StateMachine should transition back to kValid after 4 kOk notifications

    counter_bytes = list(struct.pack('>H', e2e_counter))
    payload_e2e = get_payload_e2e(counter_bytes)
    e2e_check(settings, send_notif_socket, recv_notif_socket, payload_e2e, PAYLOAD_E2E_6_OK, SMState.kInvalid, ProfileCheckStatus.kOk)
    e2e_counter += 1

    counter_bytes = list(struct.pack('>H', e2e_counter))
    payload_e2e = get_payload_e2e(counter_bytes)
    e2e_check(settings, send_notif_socket, recv_notif_socket, payload_e2e, PAYLOAD_E2E_7_OK, SMState.kInvalid, ProfileCheckStatus.kOk)
    e2e_counter += 1

    counter_bytes = list(struct.pack('>H', e2e_counter))
    payload_e2e = get_payload_e2e(counter_bytes)
    e2e_check(settings, send_notif_socket, recv_notif_socket, payload_e2e, PAYLOAD_E2E_8_OK, SMState.kInvalid, ProfileCheckStatus.kOk)
    e2e_counter += 1

    counter_bytes = list(struct.pack('>H', e2e_counter))
    payload_e2e = get_payload_e2e(counter_bytes)
    e2e_check(settings, send_notif_socket, recv_notif_socket, payload_e2e, PAYLOAD_E2E_9_OK, SMState.kValid, ProfileCheckStatus.kOk)
    e2e_counter += 1

    # The StateMachine state of a non E2E event should be kStateMDisabled
    settings.control_connection.send(bytearray([ScapyRequest.kGetSMStateFromNonE2E.value]))
    response = settings.control_connection.recv(1)
    assert response[0] == SMState.kStateMDisabled.value

    # The ProfileCheckStatus of a non E2E event should be kCheckDisabled
    send_s2s_notification(send_notif_socket.socket, settings.notificationU8, PAYLOAD_U8)
    wait_for_s2s_notification(recv_notif_socket.socket, settings.notificationU8, PAYLOAD_U8, 1)
    settings.control_connection.send(bytearray([ScapyRequest.kGetLatestU8.value]))
    response = settings.control_connection.recv(1)
    # because of the s2s configuration the actual event value should be 2
    assert int.from_bytes(response, "little", signed=False) == 2

    settings.control_connection.send(bytearray([ScapyRequest.kGetE2EStatusFromNonE2E.value]))
    response = settings.control_connection.recv(1)
    assert response[0] == ProfileCheckStatus.kCheckDisabled.value
