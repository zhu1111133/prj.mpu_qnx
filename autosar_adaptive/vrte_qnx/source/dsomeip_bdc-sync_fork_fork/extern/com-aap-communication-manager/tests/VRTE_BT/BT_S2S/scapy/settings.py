# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

from test_utils import *

class ScapyRequest(Enum):
    kGetLatestU8            = 1
    kGetLatestU32           = 2
    kGetLatestI16           = 3
    kGetLatestI32           = 4
    kGetLatestStruct        = 5
    kGetLatestArray         = 6
    kGetLatestStructE2E     = 7
    kGetLatestEnum          = 8
    kGetSMState             = 9
    kGetE2EStatus           = 10
    kGetSMStateFromNonE2E   = 11
    kGetE2EStatusFromNonE2E = 12

class AdaptiveRequest(Enum):
    OFFER_INSTANCE                  = 1
    WAIT_FOR_EVENTS_SUBSCRIBE       = 2
    SEND_E2E_KOK_EVENTS             = 3
    SEND_E2E_KREPEATED_EVENTS       = 4
    SEND_E2E_KWRONGSEQUENCE_EVENTS  = 5
    SEND_E2E_KERROR_EVENTS          = 6
    SEND_E2E2_KOK_EVENTS            = 7
    SEND_E2E2_KREPEATED_EVENTS      = 8
    SEND_E2E2_KWRONGSEQUENCE_EVENTS = 9
    SEND_E2E2_KERROR_EVENTS         = 10
    RESET_COUNTER                   = 11
    EXIT_TEST_CASE                  = 12

class Settings:
    def __init__(self, src_ip, dst_ip):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        self.instance_19 = Instance(99,19,5000,0)
        self.instance_20 = Instance(99,20,5001,0)

        eventU8 = Event(1, TransportProtocol.UDP)
        eventU32 = Event(2, TransportProtocol.UDP)
        eventI16 = Event(3, TransportProtocol.UDP)
        eventI32 = Event(4, TransportProtocol.UDP)
        eventStruct = Event(5, TransportProtocol.UDP)
        eventArray = Event(6, TransportProtocol.UDP)
        eventE2E = Event(7, TransportProtocol.UDP)
        eventEnum = Event(8, TransportProtocol.UDP)
        eventE2E2 = Event(9, TransportProtocol.UDP)

        event_group_1 = EventGroup(1, [eventU8, eventU32, eventI16, eventI32, eventStruct, eventArray, eventEnum])
        event_group_e2e = EventGroup(2, [eventE2E, eventE2E2])

        self.event_groups = [event_group_1, event_group_e2e]

        self.notificationU8 = NotificationSettings(instance=self.instance_20, event=eventU8, ips=self.ips)
        self.notificationU32 = NotificationSettings(instance=self.instance_20, event=eventU32, ips=self.ips)
        self.notificationI16 = NotificationSettings(instance=self.instance_20, event=eventI16, ips=self.ips)
        self.notificationI32 = NotificationSettings(instance=self.instance_20, event=eventI32, ips=self.ips)
        self.notificationStruct = NotificationSettings(instance=self.instance_20, event=eventStruct, ips=self.ips)
        self.notificationArray = NotificationSettings(instance=self.instance_20, event=eventArray, ips=self.ips)
        self.notificationE2E = NotificationSettings(instance=self.instance_20, event=eventE2E, ips=self.ips)
        self.notificationEnum = NotificationSettings(instance=self.instance_20, event=eventEnum, ips=self.ips)
        self.notificationE2E2 = NotificationSettings(instance=self.instance_20, event=eventE2E2, ips=self.ips)


PAYLOAD_U8 = bytearray([0x52])
PAYLOAD_U32 = bytearray([0x01, 0xb6, 0x69, 0xaa])
PAYLOAD_I16 = bytearray([0xfd, 0xff])
PAYLOAD_I32 = bytearray([0x80, 0x2a])
PAYLOAD_STRUCT = bytearray([0x00, 0x00, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0x5e, 0xde, 0xf2, 0x40, 0x01])
PAYLOAD_ARRAY = bytearray([0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09])
PAYLOAD_ENUM = bytearray([0x00, 0x03])

PAYLOAD_E2E_1_OK = bytearray([
    0x00, 0x0d, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0xce, 0x85, 0x2a, 0xf6, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x81, 0xfa, 0x00,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xe8, 0xe4, 0x00, 0x06, 0x00,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xcc, 0x73, 0xe1, 0x2e, 0x37, 0xa7, 0xb4, 0xae, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x36, 0x00,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_2_OK = bytearray([
    0x00, 0x0d, 0x00, 0x01, 0x00, 0x00, 0x00, 0x65, 0xe7, 0x7e, 0x1c, 0xe9, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0xe0, 0x42, 0x01,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x9e, 0x50, 0x00, 0x06, 0x01,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x11, 0xda, 0x13, 0x50, 0xd7, 0x24, 0xc7, 0x03, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x7a, 0x01,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_3_OK = bytearray([
    0x00, 0x0d, 0x00, 0x02, 0x00, 0x00, 0x00, 0x65, 0x9d, 0x73, 0x46, 0xc8, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x62, 0x9a, 0x02,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x05, 0x8c, 0x00, 0x06, 0x02,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xe5, 0xf8, 0xaa, 0xf8, 0x59, 0xaf, 0x4d, 0x71, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0xae, 0x02,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_4_OK = bytearray([
    0x00, 0x0d, 0x00, 0x03, 0x00, 0x00, 0x00, 0x65, 0xb4, 0x88, 0x70, 0xd7, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x03, 0x22, 0x03,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x73, 0x38, 0x00, 0x06, 0x03,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x38, 0x51, 0x58, 0x86, 0xb9, 0x2c, 0x3e, 0xdc, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0xe2, 0x03,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_5_OK = bytearray([
    0x00, 0x0d, 0x00, 0x04, 0x00, 0x00, 0x00, 0x65, 0x69, 0x69, 0xf2, 0x8a, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x47, 0x3b, 0x04,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x22, 0x15, 0x00, 0x06, 0x04,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x9f, 0x65, 0x76, 0x82, 0xeb, 0xb6, 0x47, 0x10, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x1b, 0x04,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_5_NOK = bytearray([
    0x00, 0x0d, 0x00, 0x04, 0x00, 0x00, 0x00, 0x65, 0x69, 0x69, 0xf2, 0x8a, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x47, 0x3b, 0x04,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x22, 0x15, 0x00, 0x06, 0x04,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x9f, 0x65, 0x76, 0x82, 0xeb, 0xb6, 0x47, 0x10, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x2b, 0x04,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_6_OK = bytearray([
    0x00, 0x0d, 0x00, 0x05, 0x00, 0x00, 0x00, 0x65, 0x40, 0x92, 0xc4, 0x95, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x26, 0x83, 0x05,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x54, 0xa1, 0x00, 0x06, 0x05,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x42, 0xcc, 0x84, 0xfc, 0x0b, 0x35, 0x34, 0xbd, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x57, 0x05,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_7_OK = bytearray([
    0x00, 0x0d, 0x00, 0x06, 0x00, 0x00, 0x00, 0x65, 0x3a, 0x9f, 0x9e, 0xb4, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0xa4, 0x5b, 0x06,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xcf, 0x7d, 0x00, 0x06, 0x06,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xb6, 0xee, 0x3d, 0x54, 0x85, 0xbe, 0xbe, 0xcf, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x83, 0x06,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_7_REPETED = bytearray([
    0x00, 0x0d, 0x00, 0x06, 0x00, 0x00, 0x00, 0x65, 0x3a, 0x9f, 0x9e, 0xb4, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0xa4, 0x5b, 0x06,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xcf, 0x7d, 0x00, 0x06, 0x06,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xb6, 0xee, 0x3d, 0x54, 0x85, 0xbe, 0xbe, 0xcf, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x57, 0x05,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_8_OK = bytearray([
    0x00, 0x0d, 0x00, 0x07, 0x00, 0x00, 0x00, 0x65, 0x13, 0x64, 0xa8, 0xab, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0xc5, 0xe3, 0x07,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xb9, 0xc9, 0x00, 0x06, 0x07,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x6b, 0x47, 0xcf, 0x2a, 0x65, 0x3d, 0xcd, 0x62, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0xcf, 0x07,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_9_OK = bytearray([
    0x00, 0x0d, 0x00, 0x08, 0x00, 0x00, 0x00, 0x65, 0x10, 0xe2, 0xf0, 0x51, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x2c, 0x69, 0x08,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern 
    0x6d, 0x27, 0x00, 0x06, 0x08,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x6a, 0x5e, 0xce, 0x77, 0x8f, 0x84, 0x53, 0xd2, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x6c, 0x08,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])
