
# =================================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------------------
# @copyright (c) 2022-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its
# contents to others without express authorization is prohibited. Offenders will be held liable for
# the payment of damages. All rights reserved in the event of the grant of a patent, utility model
# or design.
# =================================================================================================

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
        event_struct_tlv = Event(306, TransportProtocol.UDP)

        event_group1 = EventGroup(2, [event_struct, event_string, event_array, event_variant, event_struct_tlv])
        self.event_groups = [event_group1]

        self.notification_struct = NotificationSettings(instance=self.instance, event=event_struct, ips=self.ips)
        self.notification_string = NotificationSettings(instance=self.instance, event=event_string, ips=self.ips)
        self.notification_array = NotificationSettings(instance=self.instance, event=event_array, ips=self.ips)
        self.notification_variant = NotificationSettings(instance=self.instance, event=event_variant, ips=self.ips)
        self.notification_struct_tlv = NotificationSettings(instance=self.instance, event=event_struct_tlv, ips=self.ips)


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

CORRECT_STRUCT_STRUCT_TLV_PAYLOAD = bytearray([           # StructTlv
        0x32,                                             # struct length field (number of bytes this struct occupies)
        0x10, 0x0B, 0x34, 0x12,                           # optional<uint16_t>
        0x40, 0x16, 0x1A,                                 # optional<string> TLV tag + Length Field
        0xEF, 0xBB, 0xBF,                                 # BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,         # string
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,         # string
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,         # string
        0x21, 0x00,                                       # string + '\0'
        0x40, 0x21, 0x0E,                                 # optional<vector<uint16_t>> TLV tag + Length Field
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,         # vector[0] to Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,         # vector[7] to Vector[13]
    ])

MALFORMED_STRUCT_STRUCT_TLV_PAYLOAD = bytearray([         # StructTlv
        0x0C,                                             # struct length field (number of bytes this struct occupies)
        0x10, 0x0B, 0x34, 0x12,                           # optional<uint16_t>
        0x40, 0x16, 0x1A,                                 # optional<string> TLV tag + Length Field
        0xEF, 0xBB, 0xBF,                                 # BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,         # string
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,         # string
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,         # string
        0x21, 0x00,                                       # string + '\0'
        0x40, 0x21, 0x0E,                                 # optional<vector<uint16_t>> TLV tag + Length Field
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,         # vector[0] to Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,         # vector[7] to Vector[13]
    ])
