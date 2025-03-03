# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

from test_utils import *

class RequestType(Enum):
    """
    Requests that can be handled by the test_example.py.
    The values must be the same as in the adaptive app.
    """
    OFFER_EXAMPLE          = 1
    EXPECT_EVENT_SUBSCRIBE = 2
    SEND_EVENT             = 3
    EXPECT_METHOD_CALL     = 4


class Settings:
    """
    Class that contains the test configuration.
    """
    def __init__(self, src_ip, dst_ip):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        # Configuration taken from test arxmls
        self.instance_example = Instance(45,17,27268,0)
        event_uint8 = Event(2, TransportProtocol.UDP)
        method_uint8 = Method(10, MethodType.REQUEST, TransportProtocol.UDP)

        event_group_uint8 = EventGroup(3, [event_uint8])
        self.example_event_groups = [event_group_uint8]
        
        self.notification_uint8 = NotificationSettings(instance=self.instance_example, event=event_uint8, ips=self.ips)
        self.request_uint8 = RequestSettings(instance=self.instance_example, method=method_uint8, ips=self.ips)

EXAMPLE_NOTIFICATION_PAYLOAD = bytearray([
    0x01
])

EXAMPLE_METHOD_REQUEST_PAYLOAD = bytearray([
    0x02
])

EXAMPLE_METHOD_RESPONSE_PAYLOAD = bytearray([
    0x03
])
