from test_utils import *
from e2e_calculations import *

class RequestType(Enum):
    OFFER_SERVICE                                = 1
    WAIT_FOR_OFFER_SERVICE                       = 2
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_VALUE      = 3
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_BAD        = 4
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_WORSE      = 5
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_UNMODELLED = 6
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_INVALID    = 7
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_VALUE       = 8
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_BAD         = 9
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_WORSE       = 10
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_UNMODELLED  = 11
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_OLD_STYLE   = 12
    EXPECT_E2E_METHOD_REPLY_VALUE                = 13
    EXPECT_E2E_METHOD_REPLY_BAD                  = 14
    EXPECT_E2E_METHOD_REPLY_UNMODELLED           = 15
    CALL_SINGLE_DOMAIN_METHO_EXPECT_VALUE        = 16
    CALL_SINGLE_DOMAIN_METHO_EXPECT_BAD          = 17
    CALL_SINGLE_DOMAIN_METHO_EXPECT_WORSE        = 18
    CALL_MULTI_DOMAIN_METHOD_EXPECT_VALUE        = 19
    CALL_MULTI_DOMAIN_METHOD_EXPECT_BAD          = 20
    CALL_MULTI_DOMAIN_METHOD_EXPECT_WORSE        = 21
    CALL_E2E_METHOD_EXPECT_VALUE                 = 22
    CALL_E2E_METHOD_EXPECT_BAD                   = 23
    EXPECT_E2E_METHOD_REPLY_CRC_ERROR            = 24

class Settings:
    def __init__(self, src_ip, dst_ip, client_id):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        method_single_domain = Method(1, MethodType.REQUEST, TransportProtocol.UDP)
        method_multi_domain = Method(2, MethodType.REQUEST, TransportProtocol.UDP)
        method_e2e = Method(3, MethodType.REQUEST, TransportProtocol.UDP)

        self.proxy = Instance(10, 19, 5000, 0)
        self.proxy_method_single_domain = RequestSettings(instance=self.proxy, method=method_single_domain, ips=self.ips, client_id=client_id)
        self.proxy_method_multi_domain = RequestSettings(instance=self.proxy, method=method_multi_domain, ips=self.ips, client_id=client_id)
        self.proxy_method_e2e = RequestSettings(instance=self.proxy, method=method_e2e, ips=self.ips, client_id=client_id)

        self.skeleton = Instance(10, 20, 5001, 0)
        self.skeleton_method_single_domain = RequestSettings(instance=self.skeleton, method=method_single_domain, ips=self.ips, client_id=client_id)
        self.skeleton_method_multi_domain = RequestSettings(instance=self.skeleton, method=method_multi_domain, ips=self.ips, client_id=client_id)
        self.skeleton_method_e2e = RequestSettings(instance=self.skeleton, method=method_e2e, ips=self.ips, client_id=client_id)


REQUEST_METHOD_SINGLE_DOMAIN = bytearray([
    0x00, 0x00, 0x00, 0xAB
])

REPLY_METHOD_SINGLE_DOMAIN_VALUE = bytearray([
    0x00, 0x00, 0x00, 0xCD
])

REPLY_METHOD_SINGLE_DOMAIN_BAD = bytearray([
    0x00, 0x00, 0x00, 0x0E, # Union length field
    0x01, # Union selector
    0x00, 0x0C, # Struct length field
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, # domain value
    0x00, 0x00, 0x00, 0x65 # code value
])

REPLY_METHOD_SINGLE_DOMAIN_WORSE = bytearray([
    0x00, 0x00, 0x00, 0x0E, # Union length field
    0x01, # Union selector
    0x00, 0x0C, # Struct length field
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, # domain value
    0x00, 0x00, 0x00, 0x66 # code value
])

REPLY_METHOD_SINGLE_DOMAIN_UNMODELLED = bytearray([
    0x00, 0x00, 0x00, 0x0E, # Union length field
    0x01, # Union selector
    0x00, 0x0C, # Struct length field
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xCD, # domain value
    0x00, 0x00, 0x00, 0xC9 # code value
])

REPLY_METHOD_SINGLE_DOMAIN_INVALID = bytearray([
    0x00, 0x00, 0x00, 0x0E, # Union length field
    0x02, # Wrong Union selector
    0x00, 0x0C, # Struct length field
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, # domain value
    0x00, 0x00, 0x00, 0x65 # code value
])


REQUEST_METHOD_MULTI_DOMAIN = bytearray([
    0x00, 0x00, 0x00, 0xAB
])

REPLY_METHOD_MULTI_DOMAIN_VALUE = bytearray([
    0x00, 0x00, 0x00, 0xCD
])

REPLY_METHOD_MULTI_DOMAIN_BAD = bytearray([
    0x00, 0x00, 0x00, 0x0E, # Union length field
    0x01, # Union selector
    0x00, 0x0C, # Struct length field
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, # domain value
    0x00, 0x00, 0x00, 0x65 # code value
])

REPLY_METHOD_MULTI_DOMAIN_WORSE = bytearray([
    0x00, 0x00, 0x00, 0x0E, # Union length field
    0x01, # Union selector
    0x00, 0x0C, # Struct length field
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xCD, # domain value
    0x00, 0x00, 0x00, 0xCA # code value
])

REPLY_METHOD_MULTI_DOMAIN_UNMODELLED = bytearray([
    0x00, 0x00, 0x00, 0x0E, # Union length field
    0x01, # Union selector
    0x00, 0x0C, # Struct length field
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, # domain value
    0x00, 0x00, 0x00, 0x66 # code value
])

REQUEST_E2E_PAYLOAD_OK_0 = get_profile_4m_payload(
    counter=[0x00, 0x00], 
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

REQUEST_E2E_PAYLOAD_OK_1 = get_profile_4m_payload(
    counter=[0x00, 0x01], 
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

REQUEST_E2E_PAYLOAD_OK_2 = get_profile_4m_payload(
    counter=[0x00, 0x02], 
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

REQUEST_E2E_PAYLOAD_OK_3 = get_profile_4m_payload(
    counter=[0x00, 0x03],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x00],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x05, 0xef, 0xbb, 0xbf, 0x41, 0x00]
)

REPLY_E2E_PAYLOAD_OK = get_profile_4m_payload(
    counter=[0x00, 0x00],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x40],
    source_id=[0x00, 0x00, 0xc9],
    payload=[0x00, 0x00, 0x00, 0x01]
)

REPLY_E2E_PAYLOAD_BAD = get_profile_4m_payload(
    counter=[0x00, 0x01],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x50],
    source_id=[0x00, 0x00, 0xc9],
    payload=[
        0x00, 0x00, 0x00, 0x0E, # Union length field
        0x01, # Union selector
        0x00, 0x0C, # Struct length field
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, # domain value
        0x00, 0x00, 0x00, 0x65 # code value
    ]
)

REPLY_E2E_PAYLOAD_UNMODELLED = get_profile_4m_payload(
    counter=[0x00, 0x02],
    data_id=[0x00, 0x00, 0x08, 0x48],
    message_type_and_result=[0x50],
    source_id=[0x00, 0x00, 0xc9],
    payload=[
        0x00, 0x00, 0x00, 0x0E, # Union length field
        0x01, # Union selector
        0x00, 0x0C, # Struct length field
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, # domain value
        0x00, 0x00, 0x00, 0x66 # code value
    ]
)

REPLY_E2E_PAYLOAD_CRC_ERROR = bytearray([
    0x00, 0x23, # E2E length
    0x00, 0x03, # E2E Counter
    0x00, 0x00, 0x08, 0x48, # E2E Data ID
    0xFF, 0xFF, 0xFF, 0xFF, # E2E CRC
    0x50,  # E2E Message Type and Result
    0x00, 0x00, 0xc9, # E2E Source ID
    0x00, 0x00, 0x00, 0x0E, # Union length field
    0x01, # Union selector
    0x00, 0x0C, # Struct length field
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, # domain value
    0x00, 0x00, 0x00, 0x65 # code value
])
