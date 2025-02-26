# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# @copyright (c) 2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of
# its contents to others without express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
#  utility model or design.
# ============================================================================================

from test_utils import *

class RequestType(Enum):
    OFFER_STRUCT_TLV_FIXED_LENGTH_FIELD          = 1
    OFFER_STRUCT_TLV_DYNAMIC_LENGTH_FIELD        = 2
    OFFER_STRUCT_TLV_WITH_OPTIONAL_MEMBERS       = 3
    STRUCT_TLV_FIXED_LENGTH_FIELD_SUBSCRIBE      = 4
    STRUCT_TLV_DYNAMIC_LENGTH_FIELD_SUBSCRIBE    = 5
    STRUCT_TLV_WITH_OPTIONAL_MEMBERS_SUBSCRIBE   = 6
    SEND_STRUCT_TLV_FIXED_LENGTH_FIELD_EVENTS    = 7
    SEND_STRUCT_TLV_DYNAMIC_LENGTH_FIELD_EVENTS  = 8
    SEND_STRUCT_TLV_WITH_OPTIONAL_MEMBERS_EVENTS = 9

class Settings:
    def __init__(self, src_ip, dst_ip):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        self.instance_struct_tlv_fixed_length_field = Instance(1,1,2101,0)
        event_structTlv_fixedLengthField = Event(1, TransportProtocol.UDP)
        event_group_flf = EventGroup(1, [event_structTlv_fixedLengthField])
        self.event_groups_flf = [event_group_flf]
        self.notification_structTlv_fixedLengthField = NotificationSettings(instance=self.instance_struct_tlv_fixed_length_field, event=event_structTlv_fixedLengthField, ips=self.ips)

        self.instance_struct_tlv_dynamic_length_field = Instance(2,2,2102,0)
        event_structTlv_dynamicLengthField = Event(1, TransportProtocol.UDP)
        event_group_dlf = EventGroup(2, [event_structTlv_dynamicLengthField])
        self.event_groups_dlf = [event_group_dlf]
        self.notification_structTlv_dynamicLengthField = NotificationSettings(instance=self.instance_struct_tlv_dynamic_length_field, event=event_structTlv_dynamicLengthField, ips=self.ips)

        self.instance_struct_tlv_with_optional_members = Instance(3,3,2103,0)
        event_structTlv_withOptionalMembers = Event(1, TransportProtocol.UDP)
        event_group_om = EventGroup(3, [event_structTlv_withOptionalMembers])
        self.event_groups_om = [event_group_om]
        self.notification_structTlv_withOptionalMembers = NotificationSettings(instance=self.instance_struct_tlv_with_optional_members, event=event_structTlv_withOptionalMembers, ips=self.ips)

PAYLOAD_STRUCT_TLV_FIXED_LENGTH_FIELD = bytearray([  # TLV Struct
        0xAE, 0x00, 0x00, 0x00,                      # bytes 1 to 4       Length Field of top-level Struct
        0x00, 0x00,                                  # bytes 5 to 6       Tag for .a
        0x01,                                        # bytes 7            .a: uint8_t
        0x00, 0x01,                                  # bytes 8 to 9       Tag for .b
        0x02,                                        # bytes 10           .b: uint8_t
        0x40, 0x02,                                  # bytes 11 to 12     Tag for .c
        0x41, 0x00, 0x00, 0x00,                      # bytes 13 to 16     Length Field of .c: struct
        0x03,                                        # bytes 17               .c1: uint8_t
        0x04,                                        # bytes 18               .c2: uint8_t  
        0x2B, 0x00, 0x00, 0x00,                      # bytes 19 to 22         Length Field of .c3: struct
        0x05,                                        # bytes 23                   .c31: uint8_t
        0x25, 0x00, 0x00, 0x00,                      # bytes 24 to 27             Length Field of .c32: struct
        0x06,                                        # bytes 28                       .c321: uint8_t
        0x1F, 0x00, 0x00, 0x00,                      # bytes 29 to 32                 Length Field of .c322: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 33 to 39                 Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,    # bytes 40 to 46                 Array[7]  to  Array[13]
        0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B,    # bytes 47 to 53                 Array[14] to  Array[20]
        0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22,    # bytes 54 to 60                 Array[21] to  Array[27]
        0x23, 0x24, 0x25,                            # bytes 61 to 63                 Array[28] to  Array[30]
        0x27,                                        # bytes 64                       .c323: uint8_t
        0x28,                                        # bytes 65                   .c33: uint8_t
        0x0B, 0x00, 0x00, 0x00,                      # bytes 66 to 69         Length Field of .c4: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 70 to 76         Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11,                      # bytes 77 to 80         Array[7]  to  Array[10]
        0x07,                                        # bytes 81               .c5: uint8_t
        0x00, 0x03,                                  # bytes 82 to 83     Tag for .d
        0x29,                                        # bytes 84           .d: uint8_t
        0x40, 0x04,                                  # bytes 85 to 86     Tag for .e
        0x02, 0x00, 0x00, 0x00,                      # bytes 87 to 90     Length Field of .e: struct
        0x2A,                                        # bytes 91               .e1: uint8_t
        0x2B,                                        # bytes 92               .e2: uint8_t
        0x40, 0x05,                                  # bytes 93 to 94     Tag for .f
        0x1A, 0x00, 0x00, 0x00,                      # bytes 95 to 98     Length Field of .f: string
        0xEF, 0xBB, 0xBF,                            # bytes 99 to 101    BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,    # bytes 102 to 108   String
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,    # bytes 109 to 115   String
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,    # bytes 116 to 122   String
        0x21, 0x00,                                  # bytes 123 to 124   String, \0
        0x40, 0x06,                                  # bytes 125 to 126   Tag for .g
        0x08, 0x00, 0x00, 0x00,                      # bytes 127 to 130   Length Field of .g: variant
        0x01, 0x00, 0x00, 0x00,                      # bytes 131 to 134   Type Field of .g
        0x2A, 0x00, 0x00, 0x00,                      # bytes 135 to 138   Variant(int32_t)
        0x40, 0x07,                                  # bytes 139 to 140   Tag for .h
        0x12, 0x00, 0x00, 0x00,                      # bytes 141 to 144   Length Field of .h: vector
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,    # bytes 145 to 151   Vector[0]   to  Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,    # bytes 152 to 158   Vector[7]   to  Vector[13]
        0x33, 0x33, 0x33, 0x33,                      # bytes 159 to 162   Vector[14]  to  Vector[17]
        0x40, 0x08,                                  # bytes 163 to 164   Tag for .i
        0x0A, 0x00, 0x00, 0x00,                      # bytes 165 to 168   Length Field of .i: array
        0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,    # bytes 169 to 175   Array[0]  to  Array[6]
        0x1F, 0x1F, 0x1F,                            # bytes 176 to 178   Array[7]  to  Array[9]
    ])

PAYLOAD_STRUCT_TLV_FIXED_LENGTH_FIELD_WITH_UNKNOW_DATA_ID = bytearray([  # TLV Struct
        0xB1, 0x00, 0x00, 0x00,                      # bytes 1 to 4       Length Field of top-level Struct
        0x00, 0x00,                                  # bytes 5 to 6       Tag for .a
        0x01,                                        # bytes 7            .a: uint8_t
        0x00, 0x15,                                  # bytes 8 to 9       unknow data id: 21  Tag for unknow data
        0x45,                                        # bytes 10           unknow data: uint8_t
        0x00, 0x01,                                  # bytes 11 to 12     Tag for .b
        0x02,                                        # bytes 13           .b
        0x40, 0x02,                                  # bytes 14 to 15     Tag for .c
        0x41, 0x00, 0x00, 0x00,                      # bytes 16 to 19     Length Field of .c: struct
        0x03,                                        # bytes 20               .c1: uint8_t
        0x04,                                        # bytes 21               .c2: uint8_t
        0x2B, 0x00, 0x00, 0x00,                      # bytes 22 to 25         Length Field of .c3: struct
        0x05,                                        # bytes 26                   .c31: uint8_t
        0x25, 0x00, 0x00, 0x00,                      # bytes 27 to 30             Length Field of .c32: struct
        0x06,                                        # bytes 31                       .c321: uint8_t
        0x1F, 0x00, 0x00, 0x00,                      # bytes 32 to 35                 Length Field of .c322: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 36 to 42                 Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,    # bytes 43 to 49                 Array[7]  to  Array[13]
        0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B,    # bytes 50 to 56                 Array[14] to  Array[20]
        0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22,    # bytes 57 to 63                 Array[21] to  Array[27]
        0x23, 0x24, 0x25,                            # bytes 64 to 66                 Array[28] to  Array[30]
        0x27,                                        # bytes 67                       .c323: uint8_t
        0x28,                                        # bytes 68                   .c33: uint8_t
        0x0B, 0x00, 0x00, 0x00,                      # bytes 69 to 72         Length Field of .c4: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 73 to 79         Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11,                      # bytes 80 to 83         Array[7]  to  Array[10]
        0x07,                                        # bytes 84               .c5: uint8_t  
        0x00, 0x03,                                  # bytes 85 to 86     Tag for .d
        0x29,                                        # bytes 87           .d: uint8_t
        0x40, 0x04,                                  # bytes 88 to 89     Tag for .e
        0x02, 0x00, 0x00, 0x00,                      # bytes 90 to 93     Length Field of .e: struct
        0x2A,                                        # bytes 94               .e1: uint8_t
        0x2B,                                        # bytes 95               .e2: uint8_t
        0x40, 0x05,                                  # bytes 96 to 97     Tag for .f
        0x1A, 0x00, 0x00, 0x00,                      # bytes 98 to 101    Length Field of .f: string
        0xEF, 0xBB, 0xBF,                            # bytes 102 to 104   BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,    # bytes 105 to 111   String
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,    # bytes 112 to 118   String
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,    # bytes 119 to 125   String
        0x21, 0x00,                                  # bytes 126 to 127   String, \0
        0x40, 0x06,                                  # bytes 128 to 129   Tag for .g
        0x08, 0x00, 0x00, 0x00,                      # bytes 130 to 133   Length Field of .g: variant
        0x01, 0x00, 0x00, 0x00,                      # bytes 134 to 137   Type Field of .g
        0x2A, 0x00, 0x00, 0x00,                      # bytes 138 to 141   Variant(int32_t)
        0x40, 0x07,                                  # bytes 142 to 143   Tag for .h
        0x12, 0x00, 0x00, 0x00,                      # bytes 144 to 147   Length Field of .h: vector
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,    # bytes 148 to 154   Vector[0]   to  Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,    # bytes 155 to 161   Vector[7]   to  Vector[13]
        0x33, 0x33, 0x33, 0x33,                      # bytes 162 to 165   Vector[14]  to  Vector[17]
        0x40, 0x08,                                  # bytes 166 to 167   Tag for .i
        0x0A, 0x00, 0x00, 0x00,                      # bytes 168 to 171   Length Field of .i: array 
        0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,    # bytes 172 to 178   Array[0]  to  Array[6]
        0x1F, 0x1F, 0x1F,                            # bytes 179 to 181   Array[7]  to  Array[9]
    ])

PAYLOAD_STRUCT_TLV_FIXED_LENGTH_FIELD_DUPLICATED_DATA_ID = bytearray([  # TLV Struct
        0xAE, 0x00, 0x00, 0x00,                      # bytes 1 to 4       Length Field of top-level Struct
        0x00, 0x00,                                  # bytes 5 to 6       Tag for .a
        0x01,                                        # bytes 7            .a: uint8_t
        0x00, 0x00,                                  # bytes 8 to 9       Tag for duplicated data with id 0
        0x02,                                        # bytes 10           duplicated data: uint8_t
        0x40, 0x02,                                  # bytes 11 to 12     Tag for .c
        0x41, 0x00, 0x00, 0x00,                      # bytes 13 to 16     Length Field of .c: struct
        0x03,                                        # bytes 17               .c1: uint8_t
        0x04,                                        # bytes 18               .c2: uint8_t  
        0x2B, 0x00, 0x00, 0x00,                      # bytes 19 to 22         Length Field of .c3: struct
        0x05,                                        # bytes 23                   .c31: uint8_t
        0x25, 0x00, 0x00, 0x00,                      # bytes 24 to 27             Length Field of .c32: struct
        0x06,                                        # bytes 28                       .c321: uint8_t
        0x1F, 0x00, 0x00, 0x00,                      # bytes 29 to 32                 Length Field of .c322: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 33 to 39                 Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,    # bytes 40 to 46                 Array[7]  to  Array[13]
        0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B,    # bytes 47 to 53                 Array[14] to  Array[20]
        0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22,    # bytes 54 to 60                 Array[21] to  Array[27]
        0x23, 0x24, 0x25,                            # bytes 61 to 63                 Array[28] to  Array[30]
        0x27,                                        # bytes 64                       .c323: uint8_t
        0x28,                                        # bytes 65                   .c33: uint8_t
        0x0B, 0x00, 0x00, 0x00,                      # bytes 66 to 69         Length Field of .c4: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 70 to 76         Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11,                      # bytes 77 to 80         Array[7]  to  Array[10]
        0x07,                                        # bytes 81               .c5: uint8_t
        0x00, 0x03,                                  # bytes 82 to 83     Tag for .d
        0x29,                                        # bytes 84           .d: uint8_t
        0x40, 0x04,                                  # bytes 85 to 86     Tag for .e
        0x02, 0x00, 0x00, 0x00,                      # bytes 87 to 90     Length Field of .e: struct
        0x2A,                                        # bytes 91               .e1: uint8_t
        0x2B,                                        # bytes 92               .e2: uint8_t
        0x40, 0x05,                                  # bytes 93 to 94     Tag for .f
        0x1A, 0x00, 0x00, 0x00,                      # bytes 95 to 98     Length Field of .f: string
        0xEF, 0xBB, 0xBF,                            # bytes 99 to 101    BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,    # bytes 102 to 108   String
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,    # bytes 109 to 115   String
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,    # bytes 116 to 122   String
        0x21, 0x00,                                  # bytes 123 to 124   String, \0
        0x40, 0x06,                                  # bytes 125 to 126   Tag for .g
        0x08, 0x00, 0x00, 0x00,                      # bytes 127 to 130   Length Field of .g: variant
        0x01, 0x00, 0x00, 0x00,                      # bytes 131 to 134   Type Field of .g
        0x2A, 0x00, 0x00, 0x00,                      # bytes 135 to 138   Variant(int32_t)
        0x40, 0x07,                                  # bytes 139 to 140   Tag for .h
        0x12, 0x00, 0x00, 0x00,                      # bytes 141 to 144   Length Field of .h: vector
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,    # bytes 145 to 151   Vector[0]   to  Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,    # bytes 152 to 158   Vector[7]   to  Vector[13]
        0x33, 0x33, 0x33, 0x33,                      # bytes 159 to 162   Vector[14]  to  Vector[17]
        0x40, 0x08,                                  # bytes 163 to 164   Tag for .i
        0x0A, 0x00, 0x00, 0x00,                      # bytes 165 to 168   Length Field of .i: array
        0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,    # bytes 169 to 175   Array[0]  to  Array[6]
        0x1F, 0x1F, 0x1F,                            # bytes 176 to 178   Array[7]  to  Array[9]
    ])

PAYLOAD_STRUCT_TLV_FIXED_LENGTH_FIELD_WITH_MISSING_NON_OPTIONAL_MEMBER = bytearray([  # TLV Struct
        0x67, 0x00, 0x00, 0x00,                      # bytes 1 to 4       Length Field of top-level Struct
        0x00, 0x00,                                  # bytes 5 to 6       Tag for .a
        0x01,                                        # bytes 7            .a: uint8_t
        0x00, 0x01,                                  # bytes 8 to 9       Tag for .b
        0x02,                                        # bytes 10           .b: uint8_t;
        # non optional member with id 3 is missing
        0x00, 0x03,                                  # bytes 11 to 12     Tag for .d
        0x29,                                        # bytes 13           .d: uint8_t
        0x40, 0x04,                                  # bytes 14 to 15     Tag for .e
        0x02, 0x00, 0x00, 0x00,                      # bytes 16 to 19     Length Field of .e: struct
        0x2A,                                        # bytes 20              .e1: uint8_t
        0x2B,                                        # bytes 21              .e2: uint8_t
        0x40, 0x05,                                  # bytes 22 to 23     Tag for .f
        0x1A, 0x00, 0x00, 0x00,                      # bytes 24 to 27     Length Field of .f: string
        0xEF, 0xBB, 0xBF,                            # bytes 28 to 30     BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,    # bytes 31 to 37     String
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,    # bytes 38 to 44     String
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,    # bytes 45 to 51     String
        0x21, 0x00,                                  # bytes 52 to 53     String, \0
        0x40, 0x06,                                  # bytes 54 to 55     Tag for .g    
        0x08, 0x00, 0x00, 0x00,                      # bytes 56 to 59     Length Field of .g: variant
        0x01, 0x00, 0x00, 0x00,                      # bytes 60 to 63     Type Field of .g
        0x2A, 0x00, 0x00, 0x00,                      # bytes 64 to 67     Variant(int32_t)
        0x40, 0x07,                                  # bytes 68 to 69     Tag for .h
        0x12, 0x00, 0x00, 0x00,                      # bytes 70 to 73     Length Field of .h: vector
        0xFF, 0xFF, 0xFE, 0xFF, 0xFD, 0xFF, 0xFC,    # bytes 74 to 80     Vector[0]   to  Vector[6]
        0xFF, 0xFB, 0xFF, 0xFA, 0xFF, 0xFD, 0x00,    # bytes 81 to 87     Vector[7]   to  Vector[13]
        0xFE, 0x00, 0xFF, 0x00,                      # bytes 88 to 91     Vector[14]  to  Vector[17]
        0x40, 0x08,                                  # bytes 92 to 93     Tag for .i 
        0x0A, 0x00, 0x00, 0x00,                      # bytes 94 to 97     Length Field of .i: array 
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 98 to 104    Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10,                            # bytes 105 to 107   Array[7]  to  Array[9]
    ])

PAYLOAD_NO_TLV_STRUCT_LENGTH_FIELD = bytearray([     # Struct
        0x9B, 0x00, 0x00, 0x00,                      # bytes 1 to 4       Length Field of top-level Struct
        0x01,                                        # bytes 5            .a: uint8_t
        0x02,                                        # bytes 6            .b: uint8_t
        0x41, 0x00, 0x00, 0x00,                      # bytes 7 to 8       Length Field of .c: struct 
        0x03,                                        # bytes 9                .c1: uint8_t
        0x04,                                        # bytes 10               .c2: uint8_t
        0x2B, 0x00, 0x00, 0x00,                      # bytes 11 to 14         Length Field of .c3: struct
        0x05,                                        # bytes 15                   .c31: uint8_t
        0x25, 0x00, 0x00, 0x00,                      # bytes 16 to 19             Length Field of .c32: struct
        0x06,                                        # bytes 20                      .c321: uint8_t
        0x1F, 0x00, 0x00, 0x00,                      # bytes 21 to 24                Length Field of .c322: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 25 to 31                Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,    # bytes 32 to 38                Array[7]  to  Array[13]
        0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B,    # bytes 39 to 45                Array[14] to  Array[20]
        0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22,    # bytes 46 to 52                Array[21] to  Array[27]
        0x23, 0x24, 0x25,                            # bytes 53 to 55                Array[28] to  Array[30]
        0x27,                                        # bytes 56                      .c323: uint8_t
        0x28,                                        # bytes 57                  .c33: uint8_t
        0x0B, 0x00, 0x00, 0x00,                      # bytes 58 to 61        Length Field of .c4: array 
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 62 to 68        Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11,                      # bytes 69 to 72        Array[7]  to  Array[10]
        0x07,                                        # bytes 73              .c5: uint8_t
        0x29,                                        # bytes 74           .d: uint8_t
        0x02, 0x00, 0x00, 0x00,                      # bytes 75 to 78     Length Field of .e: struct
        0x2A,                                        # bytes 79               .e1: uint8_t
        0x2B,                                        # bytes 80               .e2: uint8_t
        0x1A, 0x00, 0x00, 0x00,                      # bytes 81 to 84     Length Field of .f: string
        0xEF, 0xBB, 0xBF,                            # bytes 85 to 87     BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,    # bytes 88 to 94     String
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,    # bytes 95 to 101    String
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,    # bytes 102 to 109   String
        0x21, 0x00,                                  # bytes 110 to 111   String, \0
        0x08, 0x00, 0x00, 0x00,                      # bytes 112 to 115   Length Field of .g: variant
        0x01, 0x00, 0x00, 0x00,                      # bytes 116 to 119   Type Field of .g
        0x2A, 0x00, 0x00, 0x00,                      # bytes 120 to 123   Variant(int32_t)
        0x12, 0x00, 0x00, 0x00,                      # bytes 124 to 127   Length Field of .h: vector
        0xFF, 0xFF, 0xFE, 0xFF, 0xFD, 0xFF, 0xFC,    # bytes 128 to 134   Vector[0]   to  Vector[6]
        0xFF, 0xFB, 0xFF, 0xFA, 0xFF, 0xFD, 0x00,    # bytes 135 to 141   Vector[7]   to  Vector[13]
        0xFE, 0x00, 0xFF, 0x00,                      # bytes 142 to 145   Vector[14]  to  Vector[17]
        0x0A, 0x00, 0x00, 0x00,                      # bytes 146 to 149   Length Field of .i: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,    # bytes 150 to 156   Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10,                            # bytes 157 to 159   Array[7]  to  Array[9]
    ])

PAYLOAD_STRUCT_TLV_DYNAMIC_LENGTH_FIELD = bytearray([  # TLV Struct
        0x9F, 0x00, 0x00, 0x00,                        # bytes 1 to 4       Length Field of top-level Struct
        0x00, 0x00,                                    # bytes 5 to 6       Tag for .a
        0x01,                                          # bytes 7            .a: uint8_t
        0x00, 0x01,                                    # bytes 8 to 9       Tag for .b
        0x02,                                          # bytes 10           .b: uint8_t
        0x50, 0x02,                                    # bytes 11 to 12     Tag for .c
        0x41,                                          # bytes 13           Length Field of .c: struct
        0x03,                                          # bytes 14               .c1: uint8_t
        0x04,                                          # bytes 15               .c2: uint8_t
        0x2B, 0x00, 0x00, 0x00,                        # bytes 16 to 19         Length Field of .c3: struct
        0x05,                                          # bytes 20                   .c31: uint8_t
        0x25, 0x00, 0x00, 0x00,                        # bytes 21 to 24             Length Field of .c32: struct
        0x06,                                          # bytes 25                       .c321: uint8_t
        0x1F, 0x00, 0x00, 0x00,                        # bytes 26 to 29                 Length Field of .c322: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,      # bytes 30 to 36                 Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,      # bytes 37 to 43                 Array[7]  to  Array[13]
        0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B,      # bytes 44 to 50                 Array[14] to  Array[20]
        0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22,      # bytes 51 to 57                 Array[21] to  Array[27]
        0x23, 0x24, 0x25,                              # bytes 58 to 60                 Array[28] to  Array[30]
        0x27,                                          # bytes 61                       .c323: uint8_t
        0x28,                                          # bytes 62                   .c33: uint8_t
        0x0B, 0x00, 0x00, 0x00,                        # bytes 63 to 66         Length Field of .c4: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,      # bytes 67 to 73         Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11,                        # bytes 74 to 77         Array[7]  to  Array[10]
        0x07,                                          # bytes 78               .c5: uint8_t
        0x00, 0x03,                                    # bytes 79 to 80     Tag for .d
        0x29,                                          # bytes 81           .d: uint8_t
        0x50, 0x04,                                    # bytes 82 to 83     Tag for .e: struct
        0x02,                                          # bytes 84           Length Field of .e: struct
        0x2A,                                          # bytes 85              .e1: uint8_t
        0x2B,                                          # bytes 86              .e2: uint8_t
        0x50, 0x05,                                    # bytes 87 to 88     Tag for .f
        0x1A,                                          # bytes 89           Length Field of .f: string
        0xEF, 0xBB, 0xBF,                              # bytes 90 to 92     BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,      # bytes 93 to 99     String
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,      # bytes 100 to 106   String
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,      # bytes 107 to 113   String
        0x21, 0x00,                                    # bytes 114 to 115   String, \0
        0x70, 0x06,                                    # bytes 116 to 117   Tag for .g
        0x08, 0x00, 0x00, 0x00,                        # bytes 118 to 121   Length Field of .g: variant
        0x01, 0x00, 0x00, 0x00,                        # bytes 122 to 125   Type Field of .g
        0x2A, 0x00, 0x00, 0x00,                        # bytes 126 to 129   Variant(int32_t)
        0x50, 0x07,                                    # bytes 130 to 131   Tag for .h
        0x12,                                          # bytes 132          Length Field of .h: vector
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,      # bytes 133 to 139   Vector[0]   to  Vector[6]
        0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,      # bytes 140 to 146   Vector[7]   to  Vector[13]
        0x33, 0x33, 0x33, 0x33,                        # bytes 147 to 150   Vector[14]  to  Vector[17]  
        0x50, 0x08,                                    # bytes 151 to 152   Tag for .i
        0x0A,                                          # bytes 153          Length Field of .i: array    
        0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,      # bytes 154 to 160   Array[0]  to  Array[6]
        0x1F, 0x1F, 0x1F,                              # bytes 161 to 163   Array[7]  to  Array[9]
    ])

PAYLOAD_STRUCT_TLV_WITH_MISSING_OPTIONAL_MEMBERS = bytearray([ # TLV Struct
        0x7D, 0x00, 0x00, 0x00,                        # bytes 1 to 4      Length Field of top-level Struct
        0x0F, 0xF7,                                    # bytes 5 to 6      Tag for .a
        0x01,                                          # bytes 7           .a: uint8_t
        0x0F, 0xF8,                                    # bytes 8 to 9      Tag for .b
        0x02,                                          # bytes 10          .b: uint8_t
        0x5F, 0xF9,                                    # bytes 11 to 12    Tag for .c 
        0x41,                                          # bytes 13          Length Field of .c: struct
        0x03,                                          # bytes 14            .c1: uint8_t
        0x04,                                          # bytes 15            .c2: uint8_t
        0x2B, 0x00, 0x00, 0x00,                        # bytes 16 to 19      Length Field of .c3: struct
        0x05,                                          # bytes 20                .c31: uint8_t
        0x25, 0x00, 0x00, 0x00,                        # bytes 21 to 24          Length Field of .c32: struct
        0x06,                                          # bytes 25  -                 .c321: uint8_t
        0x1F, 0x00, 0x00, 0x00,                        # bytes 26 to 29              Length Field of .c322: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,      # bytes 30 to 36              Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,      # bytes 37 to 43              Array[7]  to  Array[13]
        0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B,      # bytes 44 to 50              Array[14] to  Array[20]
        0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22,      # bytes 51 to 57              Array[21] to  Array[27]
        0x23, 0x24, 0x25,                              # bytes 58 to 60              Array[28] to  Array[30]
        0x27,                                          # bytes 61                    .c323: uint8_t
        0x28,                                          # bytes 62                .c33: uint8_t
        0x0B, 0x00, 0x00, 0x00,                        # bytes 63 to 66      Length Field of .c4: array
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,      # bytes 67 to 73      Array[0]  to  Array[6]
        0x0E, 0x0F, 0x10, 0x11,                        # bytes 74 to 77      Array[7]  to  Array[10]
        0x07,                                          # bytes 78            .c5: uint8_t
        0x0F, 0xFA,                                    # bytes 79 to 80    Tag for .d
        0x29,                                          # bytes 81          .d: uint8_t
        0x5F, 0xFB,                                    # bytes 82 to 83    Tag for .e
        0x02,                                          # bytes 84          Length Field of .e: struct
        0x2A,                                          # bytes 85              .e1: uint8_t
        0x2B,                                          # bytes 86              .e2: uint8_t
        0x5F, 0xFC,                                    # bytes 87 to 88    Tag for .f
        0x1A,                                          # bytes 89          Length Field of .f: string
        0xEF, 0xBB, 0xBF,                              # bytes 90 to 92    BOM
        0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73,      # bytes 93 to 99    String
        0x20, 0x61, 0x20, 0x74, 0x65, 0x73, 0x74,      # bytes 100 to 106  String
        0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67,      # bytes 107 to 113  String
        0x21, 0x00,                                    # bytes 114 to 115  String, \0
        0x7F, 0xFD,                                    # bytes 116 to 117  Tag for .g
        0x08, 0x00, 0x00, 0x00,                        # bytes 118 to 121  Length Field of .g: variant
        0x01, 0x00, 0x00, 0x00,                        # bytes 122 to 125  Type Field of .g
        0x2A, 0x00, 0x00, 0x00,                        # bytes 126 to 129  Variant(int32_t)
                                                       # missing vector h and Array i
    ])
