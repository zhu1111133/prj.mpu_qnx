/*
 * Copyright (C) 2015   Jeremy Chen jeremyczhen@163.com
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __SOMEIPTYPES_H__
#define __SOMEIPTYPES_H__

#include "common_defs.h"

typedef uint16_t                SipServiceId_t;
typedef uint16_t                SipInstanceId_t;
typedef uint16_t                SipMethodId_t;
typedef uint16_t                SipEventGroupId_t;
typedef uint16_t                SipClientId_t;
typedef uint16_t                SipSessionId_t;

#define SOMEIP_E_OK                             0x0
#define SOMEIP_E_NOT_OK                         0x1
#define SOMEIP_E_UNKNOWN_SERVICE                0x2
#define SOMEIP_E_UNKNOWN_METHOD                 0x3
#define SOMEIP_E_NOT_READY                      0x4
#define SOMEIP_E_NOT_REACHABLE                  0x5
#define SOMEIP_E_TIMEOUT                        0x6
#define SOMEIP_E_WRONG_PROTOCOL_VERSION         0x7
#define SOMEIP_E_WRONG_INTERFACE_VERSION        0x8
#define SOMEIP_E_MALFORMED_MESSAGE              0x9
#define SOMEIP_E_WRONG_MESSAGE_TYPE             0xA
#define SOMEIP_E_E2E_REPEATED                   0xB
#define SOMEIP_E_E2E_WRONG_SEQUENCE             0xC
#define SOMEIP_E_E2E                            0xD
#define SOMEIP_E_E2E_NOT_AVAILABLE              0xE
#define SOMEIP_E_E2E_NO_NEW_DATA                0xF

#define SOMEIP_MSG_REQUEST                      0x0
#define SOMEIP_MSG_REQUEST_NO_RETURN            0x1
#define SOMEIP_MSG_NOTIFICATION                 0x2
#define SOMEIP_MSG_RESPONSE                     0x80
#define SOMEIP_MSG_ERROR                        0x81

#define SOMEIP_MSG_SIDEBAND_REQUEST             0xE
#define SOMEIP_MSG_REQUEST_SIDEBAND_NO_RETURN   0xF
#define SOMEIP_MSG_SIDEBAND_RESPONSE            0x8E
#define SOMEIP_MSG_SIDEBAND_ERROR               0x8F

#define SOMEIP_MSG_UNKNOWN_TYPE                 0xFF

#define SOMEIP_MSG_IS_EXTENDED_TYPE(_type)      (!!((_type) & (1 << 3)))

#define SOMEIP_MSG_TP_REQUEST                   0x20
#define SOMEIP_MSG_TP_REQUEST_NO_RETURN         0x21
#define SOMEIP_MSG_TP_NOTIFICATION              0x22
#define SOMEIP_MSG_TP_RESPONSE                  0xa0
#define SOMEIP_MSG_TP_ERROR                     0xa1

#define SOMEIP_OPT_CONFIG                       0x1
#define SOMEIP_OPT_LOAD_BALANCE                 0x2
#define SOMEIP_OPT_IPV4_ENDPOINT                0x4
#define SOMEIP_OPT_IPV4_MCAST                   0x14
#define SOMEIP_OPT_IPV4_SD_ENDPOINT             0x24
#define SOMEIP_OPT_IPV6_ENDPOINT                0x6
#define SOMEIP_OPT_IPV6_MCAST                   0x16
#define SOMEIP_OPT_IPV6_SD_ENDPOINT             0x26

#define SOMEIP_ENTRY_FIND_SERVICE               0x0
#define SOMEIP_ENTRY_OFFER_SERVICE              0x1
#define SOMEIP_ENTRY_SUBSCRIBE                  0x6
#define SOMEIP_ENTRY_UNSUBSCRIBE                0x6
#define SOMEIP_ENTRY_SUBSCRIBE_ACK              0x7
#define SOMEIP_ENTRY_SUBSCRIBE_NACK             0x7

#define SOMEIP_POS_SERVICE_ID                   0
#define SOMEIP_POS_TOTAL_LENGTH                 4
#define SOMEIP_POS_TYPE                         14
#define SOMEIP_POS_ENTRIES_ARRAY                20

#define SOMEIP_PROTO_TCP                        0x6
#define SOMEIP_PROTO_UDP                        0x11

#define SOMEIP_PREFIX_LENGTH                    8
#define SOMEIP_ENTRY_LENGTH                     16
#define SOMEIP_FULL_HEAD_LENGTH                 16

#define SOMEIP_BYTES_TO_WORD(_buf)              (uint16_t(((_buf)[0]) << 8 | (_buf)[1]))
#define SOMEIP_BYTES_TO_LONG(_buf) (uint32_t(((_buf)[0]) << 24 | \
                                             ((_buf)[1]) << 16 | \
                                             ((_buf)[2]) << 8  | \
                                             ((_buf)[3]) << 0))
#define SOMEIP_SD_SERVICE                       0xFFFF
#define SOMEIP_SD_INSTANCE                      0x0000
#define SOMEIP_SD_METHOD                        0x8100
#define SOMEIP_SD_CLIENT                        0x0
#define SOMEIP_SD_INTERFACE_VERSION             0x1
#define SOMEIP_SD_PROTOCOL_VERSION              0x1

#define SOMEIP_OFFER_REPETITIONS_BASE_DELAY     50
#define SOMEIP_OFFER_REPETITIONS_MAX            5
#define SOMEIP_OFFER_CYCLIC_ANNOUNCE_DELAY      1500

#define SOMEIP_FINDER_REPETITIONS_BASE_DELAY    SOMEIP_OFFER_REPETITIONS_BASE_DELAY
#define SOMEIP_FINDER_REPETITIONS_MAX           SOMEIP_OFFER_REPETITIONS_MAX

#define SOMEIP_DEFAULT_SD_PORT                  30490
#define SOMEIP_DEFAULT_SD_MULTICAST_IP          "224.244.224.245"
#define SOMEIP_DEFAULT_SD_INTERFACE             FDB_IP_ALL_INTERFACE

#define SOMEIP_DEFAULT_INTERFACE_VERSION        0
#define SOMEIP_DEFAULT_PROTOCOL_VERSION         SOMEIP_SD_PROTOCOL_VERSION
#define SOMEIP_DEFAULT_TTL                      0
#define SOMEIP_DEFAULT_MAJOR_VERSION            0
#define SOMEIP_DEFAULT_MINOR_VERSION            0

#define SOMEIP_ALL_INSTANCE_ID                  0xFFFF
#define SOMEIP_ALL_EVENTGRPUP                   0xFFFF
#define SOMEIP_ANY_MAJOR_VERSION                0xFF
#define SOMEIP_ANY_MINOR_VERSION                0xFFFFFFFF

#define SOMEIP_TTL_INFINATE                     0xFFFFFF

#define someip_swap_ipv4_ip(_ip) (((_ip) & 0xFF) << 24)       | \
                                 (((_ip) & 0xFF00) << 8)      | \
                                 (((_ip) & 0xFF0000) >> 8)    | \
                                 (((_ip) & 0xFF000000) >> 24)

#define SOMEIP_WORD_BYTE0(x) (uint8_t((x) & 0xFF))
#define SOMEIP_WORD_BYTE1(x) (uint8_t((x) >> 8))

#define SOMEIP_LONG_BYTE0(x) (uint8_t((x) & 0xFF))
#define SOMEIP_LONG_BYTE1(x) (uint8_t(((x) >> 8) & 0xFF))
#define SOMEIP_LONG_BYTE2(x) (uint8_t(((x) >> 16) & 0xFF))
#define SOMEIP_LONG_BYTE3(x) (uint8_t(((x) >> 24) & 0xFF))

#define SOMEIP_LONG_WORD0(x) (uint16_t((x) & 0xFFFF))
#define SOMEIP_LONG_WORD1(x) (uint16_t(((x) >> 16) & 0xFFFF))

#define IS_POWER_OF_TWO(x) !(x & (x - 1))

#endif
