
from test_utils import *

class RequestType(Enum):
    OFFER_PRIMITIVE           = 1
    OFFER_STRING              = 2
    OFFER_VECTOR              = 3
    OFFER_STRUCT              = 4
    OFFER_EMUN                = 5
    OFFER_VARIANT             = 6
    OFFER_ARRAY               = 7
    PRIMITIVE_EVENT_SUBSCRIBE = 8
    STRING_EVENT_SUBSCRIBE    = 9
    VECTOR_EVENT_SUBSCRIBE    = 10
    STRUCT_EVENT_SUBSCRIBE    = 11
    ENUM_EVENT_SUBSCRIBE      = 12
    VARIANT_EVENT_SUBSCRIBE   = 13
    ARRAY_EVENT_SUBSCRIBE     = 14
    SEND_PRIMITIVE_EVENTS     = 15
    SEND_STRING_EVENT         = 16
    SEND_VECTOR_EVENT         = 17
    SEND_STRUCT_EVENT         = 18
    SEND_ENUM_EVENT           = 19
    SEND_VARIANT_UINT_EVENT   = 20
    SEND_VARIANT_STRING_EVENT = 21
    SEND_ARRAY_EVENTS         = 22

class Settings:
    def __init__(self, src_ip, dst_ip):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        self.instance_primitive = Instance(2004,2004,2104,0)
        event_bool = Event(201, TransportProtocol.UDP)
        event_int8 = Event(202, TransportProtocol.UDP)
        event_int16 = Event(203, TransportProtocol.UDP)
        event_int32 = Event(204, TransportProtocol.UDP)
        event_int64 = Event(205, TransportProtocol.UDP)
        event_uint8 = Event(206, TransportProtocol.UDP)
        event_uint16 = Event(207, TransportProtocol.UDP)
        event_uint32 = Event(208, TransportProtocol.UDP)
        event_uint64 = Event(209, TransportProtocol.UDP)
        event_float = Event(210, TransportProtocol.UDP)
        event_double = Event(211, TransportProtocol.UDP)
        event_group1_primitive = EventGroup(200, [event_bool, event_int8, event_int16, event_int32, event_int64, event_uint8, 
            event_uint16, event_uint32, event_uint64, event_float, event_double])
        self.primitive_event_groups = [event_group1_primitive]
        self.notification_bool = NotificationSettings(instance=self.instance_primitive, event=event_bool, ips=self.ips)
        self.notification_int8 = NotificationSettings(instance=self.instance_primitive, event=event_int8, ips=self.ips)
        self.notification_int16 = NotificationSettings(instance=self.instance_primitive, event=event_int16, ips=self.ips)
        self.notification_int32 = NotificationSettings(instance=self.instance_primitive, event=event_int32, ips=self.ips)
        self.notification_int64 = NotificationSettings(instance=self.instance_primitive, event=event_int64, ips=self.ips)
        self.notification_uint8 = NotificationSettings(instance=self.instance_primitive, event=event_uint8, ips=self.ips)
        self.notification_uint16 = NotificationSettings(instance=self.instance_primitive, event=event_uint16, ips=self.ips)
        self.notification_uint32 = NotificationSettings(instance=self.instance_primitive, event=event_uint32, ips=self.ips)
        self.notification_uint64 = NotificationSettings(instance=self.instance_primitive, event=event_uint64, ips=self.ips)
        self.notification_float = NotificationSettings(instance=self.instance_primitive, event=event_float, ips=self.ips)
        self.notification_double = NotificationSettings(instance=self.instance_primitive, event=event_double, ips=self.ips)

        self.instance_string = Instance(2005,2005,2105,0)
        event_string = Event(212, TransportProtocol.UDP)
        event_group1_string = EventGroup(201, [event_string])
        self.string_event_groups = [event_group1_string]
        self.notification_string = NotificationSettings(instance=self.instance_string, event=event_string, ips=self.ips)

        self.instance_vector = Instance(2007, 2007, 2107, 0)
        event_vector = Event(218, TransportProtocol.UDP)
        event_group1_vector = EventGroup(203, [event_vector])
        self.vector_event_groups = [event_group1_vector]
        self.notification_vector = NotificationSettings(instance=self.instance_vector, event=event_vector, ips=self.ips)

        self.instance_struct = Instance(2009, 2009, 2109, 0)
        event_struct = Event(219, TransportProtocol.UDP)
        event_group1_struct = EventGroup(205, [event_struct])
        self.struct_event_groups = [event_group1_struct]
        self.notification_struct = NotificationSettings(instance=self.instance_struct, event=event_struct, ips=self.ips)

        self.instance_enum = Instance(2010, 2010, 2110, 0)
        event_enum = Event(213, TransportProtocol.UDP)
        event_group1_enum = EventGroup(206, [event_enum])
        self.enum_event_groups = [event_group1_enum]
        self.notification_enum = NotificationSettings(instance=self.instance_enum, event=event_enum, ips=self.ips)
        
        self.instance_variant = Instance(2011, 2011, 2111, 0)
        event_variant = Event(217, TransportProtocol.UDP)
        event_group1_variant = EventGroup(207, [event_variant])
        self.variant_event_groups = [event_group1_variant]
        self.notification_variant = NotificationSettings(instance=self.instance_variant, event=event_variant, ips=self.ips)

        self.instance_array = Instance(2006, 2006, 2106, 0)
        event_array_uint8 = Event(214, TransportProtocol.UDP)
        event_array_uint16 = Event(215, TransportProtocol.UDP)
        event_array_uint32 = Event(216, TransportProtocol.UDP)
        event_multi_dimensional_u8Array = Event(220, TransportProtocol.UDP)
        event_group1_array = EventGroup(202, [event_array_uint8, event_array_uint16, event_array_uint32, event_multi_dimensional_u8Array])
        self.array_event_groups = [event_group1_array]
        self.notification_array_uint8 = NotificationSettings(instance=self.instance_array, event=event_array_uint8, ips=self.ips)
        self.notification_array_uint16 = NotificationSettings(instance=self.instance_array, event=event_array_uint16, ips=self.ips)
        self.notification_array_uint32 = NotificationSettings(instance=self.instance_array, event=event_array_uint32, ips=self.ips)
        self.notification_multi_dimensional_array_uint8 = NotificationSettings(instance=self.instance_array, event=event_multi_dimensional_u8Array, ips=self.ips)


PRIMITIVE_BOOL_PAYLOAD = bytearray([
        0x01                                               # bool
    ])

PRIMITIVE_INT8_PAYLOAD = bytearray([
        0x12                                               # int8_t
    ])

PRIMITIVE_INT16_PAYLOAD = bytearray([
        0x34, 0x56                                         # int16_t
    ])

PRIMITIVE_INT32_PAYLOAD = bytearray([
        0x78, 0x9a, 0xbc, 0xde                             # int32_t
    ])

PRIMITIVE_INT64_PAYLOAD = bytearray([
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1     # int64_t
    ])

PRIMITIVE_UINT8_PAYLOAD = bytearray([
        0x12                                               # uint8_t
    ])

PRIMITIVE_UINT16_PAYLOAD = bytearray([
        0x34, 0x56                                         # uint16_t
    ])

PRIMITIVE_UINT32_PAYLOAD = bytearray([
        0x78, 0x9a, 0xbc, 0xde                             # uint32_t
    ])

PRIMITIVE_UINT64_PAYLOAD = bytearray([
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1     # uint64_t
    ])

PRIMITIVE_FLOAT_PAYLOAD = bytearray([
        0x3f, 0x80, 0x00, 0x00                             # float
    ])

PRIMITIVE_DOUBLE_PAYLOAD = bytearray([
        0x3f, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00     # double
    ])

STRING_PAYLOAD = bytearray([
        0x00, 0x00, 0x00, 0x08,                            # Length of string (default)
        0xef, 0xbb, 0xbf,                                  # BOM
        0x41, 0x42, 0x43, 0x44, 0x00                       # String, \0
    ])

ARRAY_UINT8_PAYLOAD = bytearray([
        0x00, 0x00, 0x00, 0x0a,                            # Length of array (default)
        0x00,                                              # Array[0]
        0x01,                                              # Array[1]
        0x02,                                              # Array[2]
        0x03,                                              # Array[3]
        0x04,                                              # Array[4]
        0x05,                                              # Array[5]
        0x06,                                              # Array[6]
        0x07,                                              # Array[7]
        0x08,                                              # Array[8]
        0x09                                               # Array[9]
    ])

ARRAY_UINT16_PAYLOAD = bytearray([
        0x00, 0x00, 0x00, 0x14,                            # Length of array (default)
        0x00,0x00,                                         # Array[0]
        0x11,0x11,                                         # Array[1]
        0x22,0x22,                                         # Array[2]
        0x33,0x33,                                         # Array[3]
        0x44,0x44,                                         # Array[4]
        0x55,0x55,                                         # Array[5]
        0x66,0x66,                                         # Array[6]
        0x77,0x77,                                         # Array[7]
        0x88,0x88,                                         # Array[8]
        0x99,0x99                                          # Array[9]
    ])

ARRAY_UINT32_PAYLOAD = bytearray([
        0x00, 0x00, 0x00, 0x28,                            # Length of array (default)
        0x00, 0x00, 0x00, 0x00,                            # Array[0]
        0x11, 0x11, 0x11, 0x11,                            # Array[1]
        0x22, 0x22, 0x22, 0x22,                            # Array[2]
        0x33, 0x33, 0x33, 0x33,                            # Array[3]
        0x44, 0x44, 0x44, 0x44,                            # Array[4]
        0x55, 0x55, 0x55, 0x55,                            # Array[5]
        0x66, 0x66, 0x66, 0x66,                            # Array[6]
        0x77, 0x77, 0x77, 0x77,                            # Array[7]
        0x88, 0x88, 0x88, 0x88,                            # Array[8]
        0x99, 0x99, 0x99, 0x99                             # Array[9]
    ])

ARRAY_MULTIDIMENSIONAL_UINT8_PAYLOAD = bytearray([
        0x00, 0x00, 0x00, 0x38,                                                # Length of array (default)
        0x00, 0x00, 0x00, 0x0a,                                                # Length of array Array[0]
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,  0x07, 0x08, 0x09,           # Array[0]
        0x00, 0x00, 0x00, 0x0a,                                                # Length of array Array[1]
        0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,  0x11, 0x12, 0x13,           # Array[1]
        0x00, 0x00, 0x00, 0x0a,                                                # Length of array Array[2]
        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a,  0x1b, 0x1c, 0x1d,           # Array[2]
        0x00, 0x00, 0x00, 0x0a,                                                # Length of array Array[3]
        0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24,  0x25, 0x26, 0x27            # Array[3]
    ])

VECTOR_PAYLOAD = bytearray([
        0x00, 0x00, 0x00, 0x06,                            # Length Field of Vector
        0x11, 0x22,                                        # Vector[0]
        0x33, 0x44,                                        # Vector[1]
        0x55, 0x66,                                        # Vector[2]
    ])

VARIANT_UINT16_PAYLOAD = bytearray([                       # Variant(uint16_t)
        0x00, 0x00, 0x00, 0x02,                            # Length Field of Variant
        0x01,                                              # Type Field of Variant
        0x99, 0x88                                         # Variant(uint16_t)
    ])

VARIANT_STRING_PAYLOAD = bytearray([                       # Variant(StringVector)
        0x00, 0x00, 0x00, 0x10,                            # Length Field of Variant
        0x02,                                              # Type Field of Variant
        0x00, 0x00, 0x00, 0x0c,                            # Length of vector (default)
        0x00, 0x00, 0x00, 0x08,                            # Length of string (default)
        0xef, 0xbb, 0xbf,                                  # BOM
        0x41, 0x42, 0x43, 0x44, 0x00                       # String, \0
        ])

STRUCT_PAYLOAD = bytearray([
        0x7b,                                              # Length Field of Struct
        0x07,                                              # Length Field of SubStruct
        0x12,                                              # int8_t
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x01,                                              # bool
        0x12,                                              # int8_t
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0x12,                                              # uint8_t
        0x34, 0x56,                                        # uint16_t
        0x78, 0x9a, 0xbc, 0xde,                            # uint32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # uint64_t
        0x3f, 0x80, 0x00, 0x00,                            # float
        0x3f, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,    # double
        0x08,                                              # Length Field of String
        0xef, 0xbb, 0xbf,                                  # BOM
        0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
        0x00, 0x03,                                        # Enumeration
        0x28,                                              # Length Field of Array
        0x00, 0x00, 0x00, 0x01,                            # Array[0]
        0x00, 0x00, 0x00, 0x02,                            # Array[1]
        0x00, 0x00, 0x00, 0x03,                            # Array[2]
        0x00, 0x00, 0x00, 0x04,                            # Array[3]
        0x00, 0x00, 0x00, 0x05,                            # Array[4]
        0x00, 0x00, 0x00, 0x06,                            # Array[5]
        0x00, 0x00, 0x00, 0x07,                            # Array[6]
        0x00, 0x00, 0x00, 0x08,                            # Array[7]
        0x00, 0x00, 0x00, 0x09,                            # Array[8]
        0x00, 0x00, 0x00, 0x0a,                            # Array[9]
        0x06,                                              # Length Field of Vector
        0x11, 0x22,                                        # Vector[0]
        0x33, 0x44,                                        # Vector[1]
        0x55, 0x66,                                        # Vector[2]
        0x08,                                              # Length Field of Map
        0x22, 0x33, 0x44, 0x55,                            # Map[0]
        0x66, 0x77, 0x88, 0x99,                            # Map[1]
        0x02,                                              # Length Field of Variant
        0x02,                                              # Type Field of Variant
        0x99, 0x88                                         # Variant(uint16_t)
    ])

ENUM_PAYLOAD = bytearray([
        0x00, 0x03                                         # Enumeration
    ])
