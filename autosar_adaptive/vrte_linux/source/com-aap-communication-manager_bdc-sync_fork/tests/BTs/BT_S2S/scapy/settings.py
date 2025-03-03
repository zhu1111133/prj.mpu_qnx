# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

from test_utils import *

class RequestType(Enum):
    kGetLatestU8          = 1
    kGetLatestU32         = 2
    kGetLatestI16         = 3
    kGetLatestI32         = 4
    kGetLatestStruct      = 5
    kGetLatestArray       = 6
    kGetLatestStructE2E   = 7
    kGetSMState           = 8
    kGetE2EStatus         = 9
    kGetSMStateFromNonE2E = 10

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

        event_group_1 = EventGroup(1, [eventU8, eventU32, eventI16, eventI32, eventStruct, eventArray])
        event_group_e2e = EventGroup(2, [eventE2E])

        self.event_groups = [event_group_1, event_group_e2e]

        self.notificationU8 = NotificationSettings(instance=self.instance_20, event=eventU8, ips=self.ips)
        self.notificationU32 = NotificationSettings(instance=self.instance_20, event=eventU32, ips=self.ips)
        self.notificationI16 = NotificationSettings(instance=self.instance_20, event=eventI16, ips=self.ips)
        self.notificationI32 = NotificationSettings(instance=self.instance_20, event=eventI32, ips=self.ips)
        self.notificationStruct = NotificationSettings(instance=self.instance_20, event=eventStruct, ips=self.ips)
        self.notificationArray = NotificationSettings(instance=self.instance_20, event=eventArray, ips=self.ips)
        self.notificationE2E = NotificationSettings(instance=self.instance_20, event=eventE2E, ips=self.ips)


PAYLOAD_U8 = bytearray([0x52])
PAYLOAD_U32 = bytearray([0x01, 0xb6, 0x69, 0xaa])
PAYLOAD_I16 = bytearray([0xfd, 0xff])
PAYLOAD_I32 = bytearray([0x80, 0x2a])
PAYLOAD_STRUCT = bytearray([0x00, 0x00, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0x5e, 0xde, 0xf2, 0x40, 0x01])
PAYLOAD_ARRAY = bytearray([0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09])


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

PAYLOAD_E2E_8_WRONG_SEQUENCE = bytearray([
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
    0xe2, 0x03,                                                             # E2E header of Profile11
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

PAYLOAD_E2E_9_NOK = bytearray([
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
    0x6d, 0x08,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_10_OK = bytearray([
    0x00, 0x0d, 0x00, 0x09, 0x00, 0x00, 0x00, 0x65, 0x39, 0x19, 0xc6, 0x4e, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x4d, 0xd1, 0x09,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x1b, 0x93, 0x00, 0x06, 0x09,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xb7, 0xf7, 0x3c, 0x09, 0x6f, 0x07, 0x20, 0x7f, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload 
    0x20, 0x09,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_10_NOK = bytearray([
    0x00, 0x0d, 0x00, 0x09, 0x00, 0x00, 0x00, 0x65, 0x39, 0x19, 0xc6, 0x4e, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x4d, 0xd1, 0x09,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x1b, 0x93, 0x00, 0x06, 0x09,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xb7, 0xf7, 0x3c, 0x09, 0x6f, 0x07, 0x20, 0x7f, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload 
    0x2d, 0x09,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_11_OK = bytearray([
    0x00, 0x0d, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x65, 0x43, 0x14, 0x9c, 0x6f, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0xcf, 0x09, 0x0a,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x80, 0x4f, 0x00, 0x06, 0x0a,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x43, 0xd5, 0x85, 0xa1, 0xe1, 0x8c, 0xaa, 0x0d, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0xf4, 0x0a,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_11_NOK = bytearray([
    0x00, 0x0d, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x65, 0x43, 0x14, 0x9c, 0x6f, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0xcf, 0x09, 0x0a,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x80, 0x4f, 0x00, 0x06, 0x0a,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x43, 0xd5, 0x85, 0xa1, 0xe1, 0x8c, 0xaa, 0x0d, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0xfc, 0x0a,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_12_OK = bytearray([
    0x00, 0x0d, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x65, 0x6a, 0xef, 0xaa, 0x70, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0xae, 0xb1, 0x0b,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xf6, 0xfb, 0x00, 0x06, 0x0b,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x9e, 0x7c, 0x77, 0xdf, 0x01, 0x0f, 0xd9, 0xa0, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x83, 0x06,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_13_OK = bytearray([
    0x00, 0x0d, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x65, 0xb7, 0x0e, 0x28, 0x2d, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0xea, 0xa8, 0x0c,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern 
    0xa7, 0xd6, 0x00, 0x06, 0x0c,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x39, 0x48, 0x59, 0xdb, 0x53, 0x95, 0xa0, 0x6c, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0xcf, 0x07,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_14_OK = bytearray([
    0x00, 0x0d, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x65, 0x9e, 0xf5, 0x1e, 0x32, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x8b, 0x10, 0x0d,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xd1, 0x62, 0x00, 0x06, 0x0d,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0xe4, 0xe1, 0xab, 0xa5, 0xb3, 0x16, 0xd3, 0xc1, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x6c, 0x08,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])

PAYLOAD_E2E_15_OK = bytearray([
    0x00, 0x0d, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x65, 0xe4, 0xf8, 0x44, 0x13, # E2E header of Profile04
    0xff,                                                                   # Payload
    0x55,                                                                   # Unused bitpattern
    0x09, 0xc8, 0x0e,                                                       # E2E header of Profile05
    0x55,                                                                   # Unused bitpattern
    0xfe, 0xfd, 0xff,                                                       # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x4a, 0xbe, 0x00, 0x06, 0x0e,                                           # E2E header of Profile06
    0x01,                                                                   # Payload
    0x55, 0x55,                                                             # Unused bitpattern
    0x10, 0xc3, 0x12, 0x0d, 0x3d, 0x9d, 0x59, 0xb3, 0x00, 0x00,             # E2E header of Profile07
    0x00, 0x1c, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x68,             # E2E header of Profile07
    0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,                         # Payload
    0x20, 0x09,                                                             # E2E header of Profile11
    0xfb,                                                                   # Payload
    0x01,                                                                   # Payload
    0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55                                # Unused bitpattern
])
