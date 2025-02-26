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
    OFFER_LENGTH_FIELD0           = 1
    OFFER_LENGTH_FIELD1           = 2
    OFFER_LENGTH_FIELD2           = 3
    OFFER_LENGTH_FIELD4           = 4
    OFFER_LENGTH_FIELD_NONE       = 5
    LENGTH_FIELD0_SUBSCRIBE       = 6
    LENGTH_FIELD1_SUBSCRIBE       = 7
    LENGTH_FIELD2_SUBSCRIBE       = 8
    LENGTH_FIELD4_SUBSCRIBE       = 9
    LENGTH_FIELD_NONE_SUBSCRIBE   = 10
    SEND_LENGTH_FIELD0_EVENTS     = 11
    SEND_LENGTH_FIELD1_EVENTS     = 12
    SEND_LENGTH_FIELD2_EVENTS     = 13
    SEND_LENGTH_FIELD4_EVENTS     = 14
    SEND_LENGTH_FIELD_NONE_EVENTS = 15

class Settings:
    def __init__(self, src_ip, dst_ip):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        self.instance_length_field0 = Instance(1,1,2101,0)
        event_l0_struct = Event(1, TransportProtocol.UDP)
        event_l0_string = Event(2, TransportProtocol.UDP)
        event_l0_array = Event(3, TransportProtocol.UDP)
        event_group_l0 = EventGroup(1, [event_l0_struct, event_l0_string, event_l0_array])
        self.event_groups_l0 = [event_group_l0]
        self.notification_l0_struct = NotificationSettings(instance=self.instance_length_field0, event=event_l0_struct, ips=self.ips)
        self.notification_l0_string = NotificationSettings(instance=self.instance_length_field0, event=event_l0_string, ips=self.ips)
        self.notification_l0_array = NotificationSettings(instance=self.instance_length_field0, event=event_l0_array, ips=self.ips)

        self.instance_length_field1 = Instance(2,2,2102,0)
        event_l1_struct = Event(1, TransportProtocol.UDP)
        event_l1_string = Event(2, TransportProtocol.UDP)
        event_l1_array = Event(3, TransportProtocol.UDP)
        event_l1_map = Event(4, TransportProtocol.UDP)
        event_l1_variant = Event(5, TransportProtocol.UDP)
        event_l1_vector = Event(6, TransportProtocol.UDP)
        event_l1_compare_array = Event(7, TransportProtocol.UDP)
        event_l1_struct_variant = Event(8, TransportProtocol.UDP)
        event_l1_struct_tlv = Event(9, TransportProtocol.UDP)
        event_group_l1 = EventGroup(2, [event_l1_struct, event_l1_string, event_l1_array, event_l1_map, event_l1_variant, event_l1_vector, event_l1_compare_array, event_l1_struct_variant, event_l1_struct_tlv])
        self.event_groups_l1 = [event_group_l1]
        self.notification_l1_struct = NotificationSettings(instance=self.instance_length_field1, event=event_l1_struct, ips=self.ips)
        self.notification_l1_string = NotificationSettings(instance=self.instance_length_field1, event=event_l1_string, ips=self.ips)
        self.notification_l1_array = NotificationSettings(instance=self.instance_length_field1, event=event_l1_array, ips=self.ips)
        self.notification_l1_map = NotificationSettings(instance=self.instance_length_field1, event=event_l1_map, ips=self.ips)
        self.notification_l1_variant = NotificationSettings(instance=self.instance_length_field1, event=event_l1_variant, ips=self.ips)
        self.notification_l1_vector = NotificationSettings(instance=self.instance_length_field1, event=event_l1_vector, ips=self.ips)
        self.notification_l1_compare_array = NotificationSettings(instance=self.instance_length_field1, event=event_l1_compare_array, ips=self.ips)
        self.notification_l1_struct_variant = NotificationSettings(instance=self.instance_length_field1, event=event_l1_struct_variant, ips=self.ips)
        self.notification_l1_struct_tlv = NotificationSettings(instance=self.instance_length_field1, event=event_l1_struct_tlv, ips=self.ips)

        self.instance_length_field2 = Instance(3,3,2103,0)
        event_l2_struct = Event(1, TransportProtocol.UDP)
        event_l2_string = Event(2, TransportProtocol.UDP)
        event_l2_array = Event(3, TransportProtocol.UDP)
        event_l2_map = Event(4, TransportProtocol.UDP)
        event_l2_variant = Event(5, TransportProtocol.UDP)
        event_l2_vector = Event(6, TransportProtocol.UDP)
        event_l2_struct_variant = Event(7, TransportProtocol.UDP)
        event_l2_struct_tlv = Event(8, TransportProtocol.UDP)
        event_group_l2 = EventGroup(3, [event_l2_struct, event_l2_string, event_l2_array, event_l2_map, event_l2_variant, event_l2_vector, event_l2_struct_variant, event_l2_struct_tlv])
        self.event_groups_l2 = [event_group_l2]
        self.notification_l2_struct = NotificationSettings(instance=self.instance_length_field2, event=event_l2_struct, ips=self.ips)
        self.notification_l2_string = NotificationSettings(instance=self.instance_length_field2, event=event_l2_string, ips=self.ips)
        self.notification_l2_array = NotificationSettings(instance=self.instance_length_field2, event=event_l2_array, ips=self.ips)
        self.notification_l2_map = NotificationSettings(instance=self.instance_length_field2, event=event_l2_map, ips=self.ips)
        self.notification_l2_variant = NotificationSettings(instance=self.instance_length_field2, event=event_l2_variant, ips=self.ips)
        self.notification_l2_vector = NotificationSettings(instance=self.instance_length_field2, event=event_l2_vector, ips=self.ips)
        self.notification_l2_struct_variant = NotificationSettings(instance=self.instance_length_field2, event=event_l2_struct_variant, ips=self.ips)
        self.notification_l2_struct_tlv = NotificationSettings(instance=self.instance_length_field2, event=event_l2_struct_tlv, ips=self.ips)

        self.instance_length_field4 = Instance(4,4,2104,0)
        event_l4_struct = Event(1, TransportProtocol.UDP)
        event_l4_string = Event(2, TransportProtocol.UDP)
        event_l4_array = Event(3, TransportProtocol.UDP)
        event_l4_map = Event(4, TransportProtocol.UDP)
        event_l4_variant = Event(5, TransportProtocol.UDP)
        event_l4_vector = Event(6, TransportProtocol.UDP)
        event_l4_struct_variant = Event(7, TransportProtocol.UDP)
        event_l4_struct_tlv = Event(8, TransportProtocol.UDP)
        event_group_l4 = EventGroup(4, [event_l4_struct, event_l4_string, event_l4_array, event_l4_map, event_l4_variant, event_l4_vector, event_l4_struct_variant, event_l4_struct_tlv])
        self.event_groups_l4 = [event_group_l4]
        self.notification_l4_struct = NotificationSettings(instance=self.instance_length_field4, event=event_l4_struct, ips=self.ips)
        self.notification_l4_string = NotificationSettings(instance=self.instance_length_field4, event=event_l4_string, ips=self.ips)
        self.notification_l4_array = NotificationSettings(instance=self.instance_length_field4, event=event_l4_array, ips=self.ips)
        self.notification_l4_map = NotificationSettings(instance=self.instance_length_field4, event=event_l4_map, ips=self.ips)
        self.notification_l4_variant = NotificationSettings(instance=self.instance_length_field4, event=event_l4_variant, ips=self.ips)
        self.notification_l4_vector = NotificationSettings(instance=self.instance_length_field4, event=event_l4_vector, ips=self.ips)
        self.notification_l4_struct_variant = NotificationSettings(instance=self.instance_length_field4, event=event_l4_struct_variant, ips=self.ips)
        self.notification_l4_struct_tlv = NotificationSettings(instance=self.instance_length_field4, event=event_l4_struct_tlv, ips=self.ips)

        self.instance_length_field_none = Instance(5,5,2105,0)
        event_lNone_struct = Event(1, TransportProtocol.UDP)
        event_lNone_string = Event(2, TransportProtocol.UDP)
        event_lNone_array = Event(3, TransportProtocol.UDP)
        event_lNone_map = Event(4, TransportProtocol.UDP)
        event_lNone_vector = Event(5, TransportProtocol.UDP)
        event_group_lNone = EventGroup(5, [event_lNone_struct, event_lNone_string, event_lNone_array, event_lNone_map, event_lNone_vector])
        self.event_groups_lNone = [event_group_lNone]
        self.notification_lNone_struct = NotificationSettings(instance=self.instance_length_field_none, event=event_lNone_struct, ips=self.ips)
        self.notification_lNone_string = NotificationSettings(instance=self.instance_length_field_none, event=event_lNone_string, ips=self.ips)
        self.notification_lNone_array = NotificationSettings(instance=self.instance_length_field_none, event=event_lNone_array, ips=self.ips)
        self.notification_lNone_map = NotificationSettings(instance=self.instance_length_field_none, event=event_lNone_map, ips=self.ips)
        self.notification_lNone_vector = NotificationSettings(instance=self.instance_length_field_none, event=event_lNone_vector, ips=self.ips)

PAYLOAD_L0_STRUCT = bytearray([                            # Struct
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0x23,                                              # int8_t
    ])

PAYLOAD_L0_STRING = bytearray([                            # String
        0x00, 0x00, 0x00, 0x08,                            # Length Field of String
        0xef, 0xbb, 0xbf,                                  # BOM
        0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
    ])

PAYLOAD_L0_ARRAY = bytearray([                             # Array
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
    ])

PAYLOAD_L0_STRUCT_UNEXPECTED_DATA = bytearray([            # Struct (Containing unexpected data)
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0x23,                                              # int8_t
        0xff,                                              # unexpected data of Struct (Provider add a struct member to the end of the toplevel struct)
    ])

PAYLOAD_L1_STRUCT = bytearray([                            # Struct
        0x10,                                              # Length Field of Struct 
        0x0E,                                              # Length Field of SubStruct 
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0x23,                                              # int8_t
    ])

PAYLOAD_L1_STRING = bytearray([                            # String
        0x08,                                              # Length Field of String
        0xef, 0xbb, 0xbf,                                  # BOM
        0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
    ])

PAYLOAD_L1_ARRAY = bytearray([                             # Array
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
    ])

PAYLOAD_L1_MAP = bytearray([                               # Map
        0x08,                                              # Length Field of Map
        0x22, 0x33, 0x44, 0x55,                            # Map[0]
        0x66, 0x77, 0x88, 0x99,                            # Map[1]
    ])

PAYLOAD_L1_VARIANT = bytearray([                           # Variant
        0x01,                                              # Length Field of Variant
        0x01,                                              # Type Field of Variant
        0x99,                                              # Variant(uint8_t)
    ])

PAYLOAD_L1_VECTOR = bytearray([                            # Vector
        0x06,                                              # Length Field of Vector
        0x11, 0x22,                                        # Vector[0]
        0x33, 0x44,                                        # Vector[1]
        0x55, 0x66,                                        # Vector[2]
    ])

PAYLOAD_L1_COMPAREARRAY = bytearray([                      # CompareArray(Data to confirm that the data formats of Vector and Array are the same)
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
    ])

PAYLOAD_L1_STRUCT_VARIANT = bytearray([                    # Struct (Length greater than expected Variant length)
        0x06,                                              # Length Field of Struct
        0x02,                                              # Length Field of Variant
        0x01,                                              # Type Field of Variant
        0x99,                                              # Variant data of uint8_t
        0x00,                                              # unexpected data of Variant
        0xAA, 0xBB,                                        # uint16_t data
    ])

PAYLOAD_L1_STRUCT_UNEXPECTED_DATA = bytearray([            # Struct (Containing unexpected data)
        0x12,                                              # Length Field of Struct 
        0x0F,                                              # Length Field of SubStruct 
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0xff,                                              # unexpected data of SubStruct (Provider add a struct member to the end of a sub-struct)
        0x23,                                              # int8_t
        0xff,                                              # unexpected data of Struct (Provider add a struct member to the end of the toplevel struct)
    ])

PAYLOAD_L1_STRUCT_TLV = bytearray([                       # StructTlv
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

PAYLOAD_L1_STRUCT_TLV_WITHOUT_OPTIONAL_MEMBER = bytearray([  # StructTlv (Optional member is not present)
        0x15,                                                # struct length field (number of bytes this struct occupies)
        0x10, 0x0B, 0x34, 0x12,                              # optional<uint16_t>
        0x40, 0x21, 0x0E,                                    # optional<vector<uint16_t>> TLV tag + Length Field
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,            # vector[0] to Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,            # vector[7] to Vector[13]
    ])    

PAYLOAD_L2_STRUCT = bytearray([                            # Struct
        0x00, 0x11,                                        # Length Field of Struct 
        0x00, 0x0E,                                        # Length Field of SubStruct 
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0x23,                                              # int8_t
    ])

PAYLOAD_L2_STRING = bytearray([                            # String
        0x00, 0x08,                                        # Length Field of String
        0xef, 0xbb, 0xbf,                                  # BOM
        0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
    ])

PAYLOAD_L2_ARRAY = bytearray([                             # Array
        0x00, 0x28,                                        # Length Field of Array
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
    ])

PAYLOAD_L2_MAP = bytearray([                               # Map
        0x00, 0x08,                                        # Length Field of Map
        0x22, 0x33, 0x44, 0x55,                            # Map[0]
        0x66, 0x77, 0x88, 0x99,                            # Map[1]
    ])

PAYLOAD_L2_VARIANT = bytearray([                           # Variant
        0x00, 0x02,                                        # Length Field of Variant
        0x00, 0x02,                                        # Type Field of Variant
        0x88, 0x99,                                        # Variant(uint16_t)
    ])
    
PAYLOAD_L2_VECTOR = bytearray([                            # Vector
        0x00, 0x06,                                        # Length Field of Vector
        0x11, 0x22,                                        # Vector[0]
        0x33, 0x44,                                        # Vector[1]
        0x55, 0x66,                                        # Vector[2]
    ])

PAYLOAD_L2_STRUCT_VARIANT = bytearray([                    # Struct (Length greater than expected Variant length)
        0x00, 0x0A,                                        # Length Field of Struct
        0x00, 0x04,                                        # Length Field of Variant
        0x00, 0x02,                                        # Type Field of Variant
        0x88, 0x99,                                        # Variant data of uint16_t
        0x00, 0x01,                                        # unexpected data of Variant
        0xAA, 0xBB,                                        # uint16_t data
    ])

PAYLOAD_L2_STRUCT_UNEXPECTED_DATA = bytearray([            # Struct (Containing unexpected data)
        0x00, 0x13,                                        # Length Field of Struct 
        0x00, 0x0F,                                        # Length Field of SubStruct 
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0xff,                                              # unexpected data of SubStruct (Provider add a struct member to the end of a sub-struct)
        0x23,                                              # int8_t
        0xff,                                              # unexpected data of Struct (Provider add a struct member to the end of the toplevel struct)
    ])

PAYLOAD_L2_STRUCT_TLV = bytearray([                       # StructTlv
        0x00, 0x34,                                       # struct length field (number of bytes this struct occupies)
        0x10, 0x0B, 0x34, 0x12,                           # optional<uint16_t>
        0x40, 0x16, 0x00, 0x1A,                           # optional<string> TLV tag + Length Field
        0xEF, 0xBB, 0xBF,                                 # BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,         # string
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,         # string
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,         # string
        0x21, 0x00,                                       # string + '\0'
        0x40, 0x21, 0x00, 0x0E,                           # optional<vector<uint16_t>> TLV tag + Length Field
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,         # vector[0] to Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,         # vector[7] to Vector[13]
    ])

PAYLOAD_L2_STRUCT_TLV_WITHOUT_OPTIONAL_MEMBER = bytearray([  # StructTlv (Optional member is not present)
        0x00, 0x16,                                          # struct length field (number of bytes this struct occupies)
        0x10, 0x0B, 0x34, 0x12,                              # optional<uint16_t>
        0x40, 0x21, 0x00, 0x0E,                              # optional<vector<uint16_t>> TLV tag + Length Field
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,            # vector[0] to Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,            # vector[7] to Vector[13]
    ])

PAYLOAD_L4_STRUCT = bytearray([                            # Struct
        0x00, 0x00, 0x00, 0x13,                            # Length Field of Struct 
        0x00, 0x00, 0x00, 0x0E,                            # Length Field of SubStruct 
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0x23,                                              # int8_t
    ])

PAYLOAD_L4_STRING = bytearray([                            # String
        0x00, 0x00, 0x00, 0x08,                            # Length Field of String
        0xef, 0xbb, 0xbf,                                  # BOM
        0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
    ])

PAYLOAD_L4_ARRAY = bytearray([                             # Array
        0x00, 0x00, 0x00, 0x28,                            # Length Field of Array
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
    ])

PAYLOAD_L4_MAP = bytearray([                               # Map
        0x00, 0x00, 0x00, 0x08,                            # Length Field of Map
        0x22, 0x33, 0x44, 0x55,                            # Map[0]
        0x66, 0x77, 0x88, 0x99,                            # Map[1]
    ])

PAYLOAD_L4_VARIANT = bytearray([                           # Variant
        0x00, 0x00, 0x00, 0x04,                            # Length Field of Variant
        0x00, 0x00, 0x00, 0x03,                            # Type Field of Variant
        0x66, 0x77, 0x88, 0x99,                            # Variant(uint32_t)
    ])

PAYLOAD_L4_VECTOR = bytearray([                            # Vector
        0x00, 0x00, 0x00, 0x06,                            # Length Field of Vector
        0x11, 0x22,                                        # Vector[0]
        0x33, 0x44,                                        # Vector[1]
        0x55, 0x66,                                        # Vector[2]
    ])

PAYLOAD_L4_STRUCT_VARIANT = bytearray([                    # Struct (Length greater than expected Variant length)
        0x00, 0x00, 0x00, 0x12,                            # Length Field of Struct
        0x00, 0x00, 0x00, 0x08,                            # Length Field of Variant
        0x00, 0x00, 0x00, 0x03,                            # Type Field of Variant
        0x66, 0x77, 0x88, 0x99,                            # Variant data of uint32_t
        0x00, 0x01, 0x02, 0x03,                            # unexpected data of Variant
        0xAA, 0xBB,                                        # uint16_t data
    ])

PAYLOAD_L4_STRUCT_UNEXPECTED_DATA = bytearray([             # Struct (Containing unexpected data)
        0x00, 0x00, 0x00, 0x15,                            # Length Field of Struct 
        0x00, 0x00, 0x00, 0x0F,                            # Length Field of SubStruct 
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0xff,                                              # unexpected data of SubStruct (Provider add a struct member to the end of a sub-struct)
        0x23,                                              # int8_t
        0xff,                                              # unexpected data of Struct (Provider add a struct member to the end of the toplevel struct)
    ])

PAYLOAD_L4_STRUCT_TLV = bytearray([                       # StructTlv
        0x00, 0x00, 0x00, 0x38,                           # struct length field (number of bytes this struct occupies)
        0x10, 0x0B, 0x34, 0x12,                           # optional<uint16_t>
        0x40, 0x16, 0x00, 0x00, 0x00, 0x1A,               # optional<string> TLV tag + Length Field
        0xEF, 0xBB, 0xBF,                                 # BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,         # string
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,         # string
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,         # string
        0x21, 0x00,                                       # string + '\0'
        0x40, 0x21, 0x00, 0x00, 0x00, 0x0E,               # optional<vector<uint16_t>> TLV tag + Length Field
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,         # vector[0] to Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,         # vector[7] to Vector[13]
    ])

PAYLOAD_L4_STRUCT_TLV_WITHOUT_OPTIONAL_MEMBER = bytearray([  # StructTlv (Optional member is not present)
        0x00, 0x00, 0x00, 0x18,                              # struct length field (number of bytes this struct occupies)
        0x10, 0x0B, 0x34, 0x12,                              # optional<uint16_t>
        0x40, 0x21, 0x00, 0x00, 0x00, 0x0E,                  # optional<vector<uint16_t>> TLV tag + Length Field
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,            # vector[0] to Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,            # vector[7] to Vector[13]
    ])

PAYLOAD_LNONE_STRUCT = bytearray([                         # Struct
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0x23,                                              # int8_t
    ])
PAYLOAD_LNONE_STRING = bytearray([                         # String
        0x00, 0x00, 0x00, 0x08,                            # Length Field of String
        0xef, 0xbb, 0xbf,                                  # BOM
        0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
    ])
PAYLOAD_LNONE_MAP = bytearray([                            # Map
        0x00, 0x00, 0x00, 0x08,                            # Length Field of Map
        0x22, 0x33, 0x44, 0x55,                            # Map[0]
        0x66, 0x77, 0x88, 0x99,                            # Map[1]
    ])
PAYLOAD_LNONE_VECTOR = bytearray([                         # Vector
        0x00, 0x00, 0x00, 0x06,                            # Length Field of Vector
        0x11, 0x22,                                        # Vector[0]
        0x33, 0x44,                                        # Vector[1]
        0x55, 0x66,                                        # Vector[2]
    ])

PAYLOAD_LNONE_STRUCT_UNEXPECTED_DATA = bytearray([         # Struct (Containing unexpected data)
        0x34, 0x56,                                        # int16_t
        0x78, 0x9a, 0xbc, 0xde,                            # int32_t
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf1,    # int64_t
        0x23,                                              # int8_t
        0xff,                                              # unexpected data of Struct (Provider add a struct member to the end of the toplevel struct)
    ])

PAYLOAD_LNONE_ARRAY = bytearray([                         # Array
       0x00, 0x00, 0x00, 0x28,                            # Length Field of Array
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
   ])
