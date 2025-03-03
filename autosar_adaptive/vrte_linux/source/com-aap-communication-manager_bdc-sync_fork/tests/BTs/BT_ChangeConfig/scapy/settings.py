#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

from test_utils import *

def create_someip_message(request, msg_type, payload):
    sip = SOMEIP()
    sip.srv_id = request.instance.service_id
    sip.sub_id = 0 # METHOD_ID
    sip.method_id = request.method.method_id
    sip.client_id = request.client_id
    sip.session_id = request.session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = msg_type
    sip.retcode = SOMEIP.RET_E_OK
    sip.add_payload(payload)
    return sip

class RequestType(Enum):
    """
    Requests that can be handled by the test_changeconfig.py.
    The values must be the same as in the adaptive app.
    """
    OFFER_SERVICE          = 1
    EXPECT_EVENT_SUBSCRIBE = 2
    SEND_EVENT             = 3
    EXPECT_METHOD_CALL     = 4
    STOP_OFFER_SERVICE     = 5
    EXPECT_OFFER_SERVICE   = 6
    SEND_EVENT_SUBSCRIBE   = 7
    EXPECT_SEND_EVENT      = 8
    SEND_METHOD            = 9


class Settings:
    """
    Class that contains the test configuration.
    """
    def __init__(self, src_ip, dst_ip, src_client_id, dst_client_id, skeleton_udp_port, skeleton_tcp_port, proxy_udp_port, proxy_tcp_port):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        # Configuration taken from test arxmls
        self.skeleton = Instance(45,17,skeleton_udp_port,skeleton_tcp_port)
        self.proxy = Instance(45,16,proxy_udp_port,proxy_tcp_port)
        event_uint8 = Event(2, TransportProtocol.TCP)
        method_uint8 = Method(10, MethodType.REQUEST, TransportProtocol.UDP)

        event_group_uint8 = EventGroup(3, [event_uint8])
        self.skeleton_event_groups = [event_group_uint8]
        self.proxy_event_groups = [event_group_uint8]
        
        self.skeleton_notification_uint8 = NotificationSettings(instance=self.skeleton, event=event_uint8, ips=self.ips)
        self.skeleton_request_uint8 = RequestSettings(instance=self.skeleton, method=method_uint8, ips=self.ips, client_id=dst_client_id)
        self.proxy_notification_uint8 = NotificationSettings(instance=self.proxy, event=event_uint8, ips=self.ips)
        self.proxy_request_uint8 = RequestSettings(instance=self.proxy, method=method_uint8, ips=self.ips, client_id=src_client_id)

EXAMPLE_NOTIFICATION_PAYLOAD = bytearray([
    0x01
])

EXAMPLE_METHOD_REQUEST_PAYLOAD1 = bytearray([
    0x02
])

EXAMPLE_METHOD_RESPONSE_PAYLOAD1 = bytearray([
    0x03
])

EXAMPLE_METHOD_REQUEST_PAYLOAD2 = bytearray([
    0x03
])

EXAMPLE_METHOD_RESPONSE_PAYLOAD2 = bytearray([
    0x04
])
