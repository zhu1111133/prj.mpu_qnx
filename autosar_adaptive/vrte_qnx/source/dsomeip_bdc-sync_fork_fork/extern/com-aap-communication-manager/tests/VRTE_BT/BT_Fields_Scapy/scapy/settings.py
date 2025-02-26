from test_utils import *

class RequestType(Enum):
    WAIT_FOR_OFFER_SERVICE                        = 1
    WAIT_FOR_STOP_OFFER                           = 2
    OFFER_SERVICE                                 = 3
    PERFORM_GET_CALL                              = 4
    PERFORM_SET_CALL                              = 5
    SUBSCRIBE_FIELD_NOTIFY                        = 6
    EXPECT_SUBSCRIPTION_FIELD_NOTIFY              = 7
    EXPECT_GET_CALL                               = 8
    EXPECT_SET_CALL                               = 9
    
class Settings:
    def __init__(self, src_ip, dst_ip, client_id):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        method_get = Method(1, MethodType.REQUEST, TransportProtocol.UDP)
        method_set = Method(2, MethodType.REQUEST, TransportProtocol.UDP)
        self.instance_notify = Instance(10, 1111, 5000, 0)
        self.instance_notify_proxy = Instance(10, 1112, 5001, 0)
        event_notify = Event(3, TransportProtocol.UDP)
        event_group_notify = EventGroup(5, [event_notify])
        self.event_groups = [event_group_notify]
        self.notification_notify = NotificationSettings(instance=self.instance_notify, event=event_notify, ips=self.ips)

        self.proxy = Instance(10,1111,5000,0)
        self.proxy_method_get = RequestSettings(instance=self.proxy, method=method_get, ips=self.ips, client_id=client_id)
        self.proxy_method_set = RequestSettings(instance=self.proxy, method=method_set, ips=self.ips, client_id=client_id)

        self.skeleton = Instance(10,1112,5001,0)
        self.skeleton_method_get = RequestSettings(instance=self.skeleton, method=method_get, ips=self.ips, client_id=client_id)
        self.skeleton_method_set = RequestSettings(instance=self.skeleton, method=method_set, ips=self.ips, client_id=client_id)

REQUEST_SET_PAYLOAD_OK = bytearray([
    0x00, 0x03  # Set value, request
])

RESPONSE_SET_PAYLOAD_OK = bytearray([
    0x00, 0x03  # Set value, response (same as request)
])

REQUEST_GET_PAYLOAD_OK = bytearray([
                 # Get method, without payload
])

RESPONSE_GET_PAYLOAD_OK = bytearray([
    0x00, 0x07  # Retrieved value
])

NOTIFICATION_PAYLOAD = bytearray([
    0x00, 0x03  # Retrieved value
])

NOTIFICATION_INITIAL_VALUE = bytearray([
    0x00, 0x00
])
