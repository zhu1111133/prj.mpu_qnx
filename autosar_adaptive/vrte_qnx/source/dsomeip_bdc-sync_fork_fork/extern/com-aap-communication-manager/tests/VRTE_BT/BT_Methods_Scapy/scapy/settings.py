#===============================================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------------------------
# @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of
# its contents to others without express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#===============================================================================================

from test_utils import *
from e2e_calculations import *
import struct

class RequestType(Enum):
    WAIT_FOR_OFFER_SERVICE                          = 1
    WAIT_FOR_STOP_OFFER                             = 2
    OFFER_SERVICE                                   = 3
    PERFORM_E2E_METHOD_CALLS                        = 4
    PERFORM_METHOD_MULTI_ARGS_CALLS                 = 5
    EXPECT_E2E_METHOD_RESPONDE_OK                   = 6
    EXPECT_E2E_METHOD_CALL_RESPONDE_WRONG_COUNTER   = 7
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_1         = 8
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_2         = 9
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_3         = 10
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_4         = 11
    EXPECT_E2E_METHOD_FF_CALL                       = 12
    EXPECT_METHOD_MULTI_ARGS_CALL                   = 13
    EXPECT_METHOD_FF_MULTI_ARGS_CALL                = 14
    EXPECT_E2E_METHOD_FF_VOIDINPUT_CALL             = 15
    EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK          = 16
    EXPECT_E2E_METHOD_RESET_SESSION_ID              = 17
    # XXX_C needs a counter from the request side
    EXPECT_E2E_METHOD_RESPONDE_OK_C                 = 18
    EXPECT_E2E_METHOD_CALL_RESPONDE_WRONG_COUNTER_C = 19
    EXPECT_E2E_METHOD_CALL_RESPONDE_REPEATED_C      = 20
    EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C         = 21
    EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C        = 22
    EXPECT_E2E_METHOD_VOID_RET_RESPONDE_ERROR_C     = 23
    PERFORM_E2E_METHOD_MAX_DELTA_COUNTER            = 24

class Settings:
    def __init__(self, src_ip, dst_ip, client_id):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        method_e2e = Method(1, MethodType.REQUEST, TransportProtocol.UDP)
        method_ff_e2e = Method(2, MethodType.REQUEST_NO_RETURN, TransportProtocol.UDP)
        method_multi_args = Method(3, MethodType.REQUEST, TransportProtocol.UDP)
        method_ff_multi_args = Method(4, MethodType.REQUEST_NO_RETURN, TransportProtocol.UDP)
        method_ff_e2e_void_input = Method(5, MethodType.REQUEST_NO_RETURN, TransportProtocol.UDP)
        method_voidret_e2e = Method(6, MethodType.REQUEST, TransportProtocol.UDP)
        
        self.proxy = Instance(10,1111,5000,0)
        self.proxy_method_e2e = RequestSettings(instance=self.proxy, method=method_e2e, ips=self.ips, client_id=client_id)
        self.proxy_method_ff_e2e = RequestSettings(instance=self.proxy, method=method_ff_e2e, ips=self.ips, client_id=client_id)
        self.proxy_method_multi_args = RequestSettings(instance=self.proxy, method=method_multi_args, ips=self.ips, client_id=client_id)
        self.proxy_method_ff_multi_args = RequestSettings(instance=self.proxy, method=method_ff_multi_args, ips=self.ips, client_id=client_id)
        self.proxy_method_ff_e2e_void_input = RequestSettings(instance=self.proxy, method=method_ff_e2e_void_input, ips=self.ips, client_id=client_id)
        self.proxy_method_voidret_e2e = RequestSettings(instance=self.proxy, method=method_voidret_e2e, ips=self.ips, client_id=client_id)

        self.skeleton = Instance(10,1112,5001,0)
        self.skeleton_method_e2e = RequestSettings(instance=self.skeleton, method=method_e2e, ips=self.ips, client_id=client_id)
        self.skeleton_method_ff_e2e = RequestSettings(instance=self.skeleton, method=method_ff_e2e, ips=self.ips, client_id=client_id)
        self.skeleton_method_multi_args = RequestSettings(instance=self.skeleton, method=method_multi_args, ips=self.ips, client_id=client_id)
        self.skeleton_method_ff_multi_args = RequestSettings(instance=self.skeleton, method=method_ff_multi_args, ips=self.ips, client_id=client_id)
        self.skeleton_method_ff_e2e_void_input= RequestSettings(instance=self.skeleton, method=method_ff_e2e_void_input, ips=self.ips, client_id=client_id)
        self.skeleton_method_voidret_e2e = RequestSettings(instance=self.skeleton, method=method_voidret_e2e, ips=self.ips, client_id=client_id)
        
REQUEST_E2E_PAYLOAD_OK = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_OK = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x01]
)

REQUEST_E2E_VOID_RETURN_PAYLOAD_OK = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x4d],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x01, 0x91],
    payload = []
)

RESPONSE_E2E_VOID_RETURN_PAYLOAD_OK = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x4d],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x01, 0x91],
    payload = []
)

REQUEST_E2E_PAYLOAD_NOK1 = get_profile_4m_payload(
    counter=[0x00, 0x01],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x06, 0xef, 0xbb, 0xbf, 0x41, 0x41, 0x00],
    insert_error=True
)

REQUEST_E2E_PAYLOAD_NOK2 = get_profile_4m_payload(
    counter=[0x00, 0x02],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x07, 0xef, 0xbb, 0xbf, 0x41, 0x41, 0x41, 0x00],
    insert_error=True
)

REQUEST_E2E_FF_PAYLOAD_OK = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x49],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0x65],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

REQUEST_E2E_FF_VOID_INPUT_PAYLOAD_OK = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x4a],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x01, 0x2D],
    payload = []
)

REQUEST_E2E_FF_VOID_INPUT_PAYLOAD_NOK1 = get_profile_4m_payload(
    counter=[0x00, 0x01],
    data_id=[0x00, 0x00, 0x08, 0x4a],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x01, 0x2D],
    payload = [],
    insert_error=True
)

REQUEST_E2E_FF_VOID_INPUT_PAYLOAD_NOK2 = get_profile_4m_payload(
    counter=[0x00, 0x02],
    data_id=[0x00, 0x00, 0x08, 0x4a],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x01, 0x2D],
    payload = [],
    insert_error=True
)

REQUEST_E2E_FF_PAYLOAD_NOK1 = get_profile_4m_payload(
    counter=[0x00, 0x01],
    data_id=[0x00, 0x00, 0x08, 0x49],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0x65],
    payload=[0x00, 0x00, 0x00, 0x06, 0xef, 0xbb, 0xbf, 0x41, 0x41, 0x00],
    insert_error=True
)

REQUEST_E2E_FF_PAYLOAD_NOK2 = get_profile_4m_payload(
    counter=[0x00, 0x02],
    data_id=[0x00, 0x00, 0x08, 0x49],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0x65],
    payload=[0x00, 0x00, 0x00, 0x07, 0xef, 0xbb, 0xbf, 0x41, 0x41, 0x41, 0x00],
    insert_error=True
)

REQUEST_PAYLOAD_MULTI_ARGS = bytearray([
    0x00, 0x00, 0x00, 0x07, # String Length field
    0xef, 0xbb, 0xbf,       # BOM 
    0x41, 0x42, 0x43, 0x00, # ABC\0
    0x01,                   # Counter1
    0x00, 0x00, 0x00, 0x02  # Counter2
])

RESPONSE_PAYLOAD_MULTI_ARGS = bytearray([
    0x00, 0x00, 0x00, 0x03, # StringSize (See .hadl)
    0x01                    # ErrorCode (See .hadl)
])

REQUEST_E2E_PAYLOAD_WRONG_COUNTER = get_profile_4m_payload(
    counter=[0x00, 0x01],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x06, 0xef, 0xbb, 0xbf, 0x41, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_WRONG_COUNTER = get_profile_4m_payload(
    counter=[0x00, 0x02],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x02]
)

REQUEST_E2E_PAYLOAD_ERROR_1 = get_profile_4m_payload(
    counter=[0x00, 0x02],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x07, 0xef, 0xbb, 0xbf, 0x41, 0x41, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_ERROR_1 = get_profile_4m_payload(
    counter=[0x00, 0x02],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x03],
    insert_error=True
)

REQUEST_E2E_PAYLOAD_ERROR_2 = get_profile_4m_payload(
    counter=[0x00, 0x03],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x08, 0xef, 0xbb, 0xbf, 0x41, 0x41, 0x41, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_ERROR_2 = get_profile_4m_payload(
    counter=[0x00, 0x03],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x04],
    insert_error=True
)

REQUEST_E2E_PAYLOAD_ERROR_3 = get_profile_4m_payload(
    counter=[0x00, 0x04],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x09, 0xef, 0xbb, 0xbf, 0x41, 0x41, 0x41, 0x41, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_ERROR_3 = get_profile_4m_payload(
    counter=[0x00, 0x04],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05],
    insert_error=True
)

REQUEST_E2E_PAYLOAD_ERROR_4 = get_profile_4m_payload(
    counter=[0x00, 0x05],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x0a, 0xef, 0xbb, 0xbf, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_ERROR_4 = get_profile_4m_payload(
    counter=[0x00, 0x05],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x06],
    insert_error=True
)

REQUEST_E2E_FF_PAYLOAD = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x49],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0x65],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

REQUEST_E2E_PAYLOAD_MAX_DELTA_COUNTER_1 = get_profile_4m_payload(
    counter=[0x00, 0x01],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_MAX_DELTA_COUNTER_1 = get_profile_4m_payload(
    counter=[0x00, 0x01],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x01]
)

# 1 less counter value than before counter value
REQUEST_E2E_PAYLOAD_MAX_DELTA_COUNTER_2 = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_MAX_DELTA_COUNTER_2 = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x01]
)

# same counter value than before counter value
REQUEST_E2E_PAYLOAD_MAX_DELTA_COUNTER_3 = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_MAX_DELTA_COUNTER_3 = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x01]
)

# 2 larger counter value than before counter value
REQUEST_E2E_PAYLOAD_MAX_DELTA_COUNTER_4 = get_profile_4m_payload(
    counter=[0x00, 0x02],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

RESPONSE_E2E_PAYLOAD_MAX_DELTA_COUNTER_4 = get_profile_4m_payload(
    counter=[0x00, 0x02],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x01]
)

# XXX_C needs to update the content according to the counter from the request side
REQUEST_E2E_PAYLOAD_C = { 
    "counter":[0x00, 0x00],
    "data_id":[0x00, 0x00, 0x08, 0x48],
    "message_type_and_result":[0x00],
    "source_id":[0x00, 0x00, 0xc9],
    "payload":[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
}

RESPONSE_E2E_PAYLOAD_OK_C = { 
    "counter": [0x00, 0x00],
    "data_id": [0x00, 0x00, 0x08, 0x48],
    "message_type_and_result": [0x40],
    "source_id": [0x00, 0x00, 0xc9],
    "payload": [0x00, 0x00, 0x00, 0x01]
}

RESPONSE_E2E_PAYLOAD_ERROR_C = {
    "counter":[0x00, 0x02],
    "data_id":[0x00, 0x00, 0x08, 0x48],
    "message_type_and_result":[0x40],
    "source_id":[0x00, 0x00, 0xc9],
    "payload":[0x00, 0x00, 0x00, 0x03],
    "insert_error":True
}

REQUEST_E2E_VOID_RETURN_PAYLOAD_C = { 
    "counter":[0x00, 0x00],
    "data_id":[0x00, 0x00, 0x08, 0x4d],
    "message_type_and_result":[0x00],
    "source_id":[0x00, 0x01, 0x91],
    "payload ": []
}

RESPONSE_E2E_VOID_RETURN_PAYLOAD_OK_C = {
    "counter":[0x00, 0x00],
    "data_id":[0x00, 0x00, 0x08, 0x4d],
    "message_type_and_result":[0x40],
    "source_id":[0x00, 0x01, 0x91],
    "payload ": [],
}

RESPONSE_E2E_VOID_RETURN_PAYLOAD_ERROR_C = {
    "counter":[0x00, 0x00],
    "data_id":[0x00, 0x00, 0x08, 0x4d],
    "message_type_and_result":[0x40],
    "source_id":[0x00, 0x01, 0x91],
    "payload ": [],
    "insert_error":True
}

msgs = {
    RequestType.EXPECT_E2E_METHOD_RESPONDE_OK_C.value: [REQUEST_E2E_PAYLOAD_C, RESPONSE_E2E_PAYLOAD_OK_C],
    RequestType.EXPECT_E2E_METHOD_CALL_RESPONDE_REPEATED_C.value: [REQUEST_E2E_PAYLOAD_C, RESPONSE_E2E_PAYLOAD_OK_C],
    RequestType.EXPECT_E2E_METHOD_CALL_RESPONDE_WRONG_COUNTER_C.value: [REQUEST_E2E_PAYLOAD_C, RESPONSE_E2E_PAYLOAD_OK_C],
    RequestType.EXPECT_E2E_METHOD_CALL_RESPONDE_ERROR_C.value: [REQUEST_E2E_PAYLOAD_C, RESPONSE_E2E_PAYLOAD_ERROR_C],
    RequestType.EXPECT_E2E_METHOD_VOID_RET_RESPONDE_OK_C.value: [REQUEST_E2E_VOID_RETURN_PAYLOAD_C, RESPONSE_E2E_VOID_RETURN_PAYLOAD_OK_C],
    RequestType.EXPECT_E2E_METHOD_VOID_RET_RESPONDE_ERROR_C.value: [REQUEST_E2E_VOID_RETURN_PAYLOAD_C, RESPONSE_E2E_VOID_RETURN_PAYLOAD_ERROR_C]
}
