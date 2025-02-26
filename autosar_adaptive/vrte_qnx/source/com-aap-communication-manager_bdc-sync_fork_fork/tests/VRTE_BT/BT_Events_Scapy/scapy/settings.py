#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2024 by DENSO CORPORATION and ETAS GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and ETAS GmbH.
# Any unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

from test_utils import *

class RequestTypeClient(Enum):
    OFFER_INSTANCE                       = 1
    WAIT_FOR_EVENTS_SUBSCRIBE            = 2
    SEND_PROFILE04_KOK_EVENTS            = 3
    SEND_PROFILE04_KREPEATED_EVENTS      = 4
    SEND_PROFILE04_KWRONGSEQUENCE_EVENTS = 5
    SEND_PROFILE04_KERROR_EVENTS         = 6
    SEND_PROFILE05_KOK_EVENTS            = 7
    SEND_PROFILE05_KREPEATED_EVENTS      = 8
    SEND_PROFILE05_KWRONGSEQUENCE_EVENTS = 9
    SEND_PROFILE05_KERROR_EVENTS         = 10
    SEND_PROFILE06_KOK_EVENTS            = 11
    SEND_PROFILE06_KREPEATED_EVENTS      = 12
    SEND_PROFILE06_KWRONGSEQUENCE_EVENTS = 13
    SEND_PROFILE06_KERROR_EVENTS         = 14
    SEND_PROFILE07_KOK_EVENTS            = 15
    SEND_PROFILE07_KREPEATED_EVENTS      = 16
    SEND_PROFILE07_KWRONGSEQUENCE_EVENTS = 17
    SEND_PROFILE07_KERROR_EVENTS         = 18
    SEND_PROFILE11_KOK_EVENTS            = 19
    SEND_PROFILE11_KREPEATED_EVENTS      = 20
    SEND_PROFILE11_KWRONGSEQUENCE_EVENTS = 21
    SEND_PROFILE11_KERROR_EVENTS         = 22
    SEND_PROFILE_DISABLED_EVENTS         = 23
    RESET_COUNTER                        = 24
    CHECK_SUBSCRIBESTATE_PENDING         = 25
    CHECK_SUBSCRIBESTATE_SUBSCRIBED      = 26

class RequestTypeServer(Enum):
    OFFER_INSTANCE            = 1
    SEND_EACH_PROFILES_EVENTS = 2
    CHECK_PROFILE04_OK        = 3
    CHECK_PROFILE05_OK        = 4
    CHECK_PROFILE06_OK        = 5
    CHECK_PROFILE07_OK        = 6
    CHECK_PROFILE11_OK        = 7
    CHECK_FAIL                = 8

class Settings:
    def __init__(self, src_ip, dst_ip):
        self.ips = Ips(src_ip=src_ip, dst_ip=dst_ip)

        self.instance = Instance(2004,2004,2104,0)
        event_profile04 = Event(301, TransportProtocol.UDP)
        event_profile05 = Event(302, TransportProtocol.UDP)
        event_profile06 = Event(303, TransportProtocol.UDP)
        event_profile07 = Event(304, TransportProtocol.UDP)
        event_profile11 = Event(305, TransportProtocol.UDP)
        event_profileDisabled = Event(306, TransportProtocol.UDP)

        event_group1 = EventGroup(1, [event_profile04, event_profile05, event_profile06, event_profile07, event_profile11, event_profileDisabled])
        self.event_groups = [event_group1]

        self.notification_profile04 = NotificationSettings(instance=self.instance, event=event_profile04, ips=self.ips)
        self.notification_profile05 = NotificationSettings(instance=self.instance, event=event_profile05, ips=self.ips)
        self.notification_profile06 = NotificationSettings(instance=self.instance, event=event_profile06, ips=self.ips)
        self.notification_profile07 = NotificationSettings(instance=self.instance, event=event_profile07, ips=self.ips)
        self.notification_profile11 = NotificationSettings(instance=self.instance, event=event_profile11, ips=self.ips)
        self.notification_profileDisabled = NotificationSettings(instance=self.instance, event=event_profileDisabled, ips=self.ips)

class ProfileType(Enum):
    PROFILE04       = 0
    PROFILE05       = 1
    PROFILE06       = 2
    PROFILE07       = 3
    PROFILE11       = 4
    PROFILEDISABLED = 5

CORRECT_STRING_PAYLOAD = bytearray([
    0x08,                                              # Length Field of String
    0xef, 0xbb, 0xbf,                                  # BOM
    0x41, 0x42, 0x43, 0x44, 0x00,                      # String, \0
])
