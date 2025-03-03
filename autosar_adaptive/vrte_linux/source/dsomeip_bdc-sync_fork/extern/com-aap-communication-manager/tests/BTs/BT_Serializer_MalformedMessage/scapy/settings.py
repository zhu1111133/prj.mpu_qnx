
from test_utils import *

class RequestType(Enum):
    OFFER_INSTANCE            = 1
    WAIT_FOR_EVENTS_SUBSCRIBE = 2
    SEND_EVENTS               = 3

class Settings:
    def __init__(self, src_ip, dst_ip):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        self.instance = Instance(2004,2004,2104,0)
        event_struct = Event(302, TransportProtocol.UDP)
        event_string = Event(303, TransportProtocol.UDP)
        event_array = Event(305, TransportProtocol.UDP)
        event_variant = Event(304, TransportProtocol.UDP)

        event_group1 = EventGroup(2, [event_struct, event_string, event_array, event_variant])
        self.event_groups = [event_group1]

        self.notification_struct = NotificationSettings(instance=self.instance, event=event_struct, ips=self.ips)
        self.notification_string = NotificationSettings(instance=self.instance, event=event_string, ips=self.ips)
        self.notification_array = NotificationSettings(instance=self.instance, event=event_array, ips=self.ips)
        self.notification_variant = NotificationSettings(instance=self.instance, event=event_variant, ips=self.ips)


CORRECT_STRUCT_PAYLOAD = bytearray([
    0x07,                                              # Length Field of Struct
    0x12,                                              # int8_t
    0x34, 0x56,                                        # int16_t
    0x78, 0x9a, 0xbc, 0xde,                            # int32_t
])

MALFORMED_STRUCT_PAYLOAD = bytearray([
    0x01,                                              # Length Field of Struct
    0x12,                                              # int8_t
    0x34, 0x56,                                        # int16_t
    0x78, 0x9a, 0xbc, 0xde,                            # int32_t
])

CORRECT_STRING_PAYLOAD = bytearray([
    0x08,                                              # Length Field of String
    0xef, 0xbb, 0xbf,                                  # BOM
    0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
])

MALFORMED_STRING_PAYLOAD = bytearray([
    0x10,                                              # Length Field of String
    0xef, 0xbb, 0xbf,                                  # BOM
    0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
])

CORRECT_ARRAY_PAYLOAD = bytearray([
    0x0a,                                              # Length Field of Array(uint8_t)
    0x01,                                              # Array[0]
    0x02,                                              # Array[1]
    0x03,                                              # Array[2]
    0x04,                                              # Array[3]
    0x05,                                              # Array[4]
    0x06,                                              # Array[5]
    0x07,                                              # Array[6]
    0x08,                                              # Array[7]
    0x09,                                              # Array[8]
    0x0a,                                              # Array[9]
])

MALFORMED_ARRAY_PAYLOAD = bytearray([
    0x01,                                              # Length Field of Array(uint8_t)
    0x01,                                              # Array[0]
    0x02,                                              # Array[1]
    0x03,                                              # Array[2]
    0x04,                                              # Array[3]
    0x05,                                              # Array[4]
    0x06,                                              # Array[5]
    0x07,                                              # Array[6]
    0x08,                                              # Array[7]
    0x09,                                              # Array[8]
    0x0a,                                              # Array[9]
])

CORRECT_VARIANT_STRUCT_PAYLOAD = bytearray([
    0x08,                                              # Length Field of Variant
    0x01,                                              # Type Field of Variant
    0x07,                                              # Length Field of Struct
    0x12,                                              # int8_t
    0x34, 0x56,                                        # int16_t
    0x78, 0x9a, 0xbc, 0xde,                            # int32_t
])

MALFORMED_VARIANT_STRUCT_PAYLOAD = bytearray([
    0x01,                                              # Length Field of Variant
    0x01,                                              # Type Field of Variant
    0x07,                                              # Length Field of Struct
    0x12,                                              # int8_t
    0x34, 0x56,                                        # int16_t
    0x78, 0x9a, 0xbc, 0xde,                            # int32_t
])

CORRECT_VARIANT_STRING_PAYLOAD = bytearray([
    0x09,                                              # Length Field of Variant
    0x02,                                              # Type Field of Variant
    0x08,                                              # Length Field of String
    0xef, 0xbb, 0xbf,                                  # BOM
    0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
])

MALFORMED_VARIANT_STRING_PAYLOAD = bytearray([
    0x01,                                              # Length Field of Variant
    0x02,                                              # Type Field of Variant
    0x08,                                              # Length Field of String
    0xef, 0xbb, 0xbf,                                  # BOM
    0x41, 0x42, 0x43, 0x44, 0x45,                      # String, withut \0
])

CORRECT_VARIANT_ARRAY_PAYLOAD = bytearray([
    0x0b,                                              # Length Field of Variant
    0x03,                                              # Type Field of Variant
    0x0a,                                              # Length Field of Array
    0x01,                                              # Array[0]
    0x02,                                              # Array[1]
    0x03,                                              # Array[2]
    0x04,                                              # Array[3]
    0x05,                                              # Array[4]
    0x06,                                              # Array[5]
    0x07,                                              # Array[6]
    0x08,                                              # Array[7]
    0x09,                                              # Array[8]
    0x0a,                                              # Array[9]
])

MALFORMED_VARIANT_ARRAY_PAYLOAD = bytearray([
    0x01,                                              # Length Field of Variant
    0x03,                                              # Type Field of Variant
    0x0a,                                              # Length Field of Array
    0x01,                                              # Array[0]
    0x02,                                              # Array[1]
    0x03,                                              # Array[2]
    0x04,                                              # Array[3]
    0x05,                                              # Array[4]
    0x06,                                              # Array[5]
    0x07,                                              # Array[6]
    0x08,                                              # Array[7]
    0x09,                                              # Array[8]
    0x0a,                                              # Array[9]
])
