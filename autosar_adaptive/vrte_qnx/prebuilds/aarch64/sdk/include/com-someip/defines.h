//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2025 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#ifndef SRC_INTERFACE_DEFINES_H_
#define SRC_INTERFACE_DEFINES_H_

#include "primitive_types.h"

#include <iostream>

namespace ara
{
namespace com
{
namespace someip
{
constexpr uint32_t SOMEIP_MSG_TYPE_IDX            = 14U;
constexpr uint32_t SOMEIP_MSG_HEADER_BYTES        = 16U;
constexpr uint16_t SOMEIP_PAYLOAD_LIMIT           = 1392U;
constexpr uint8_t SOMEIP_PV_HEADER                = 0x1U;
constexpr uint16_t SOMEIP_SID_MAGIC_COOKIE        = 0xFFFFU;
constexpr uint16_t SOMEIP_CID_MAGIC_COOKIE        = 0xDEADU;
constexpr uint32_t SOMEIP_LEN_MAGIC_COOKIE        = 0x00000008U;
constexpr uint8_t SOMEIP_PVER_MAGIC_COOKIE        = 0x01U;
constexpr uint8_t SOMEIP_IVER_MAGIC_COOKIE        = 0x01U;
constexpr uint16_t SOMEIP_SES_ID_MAGIC_COOKIE     = 0xBEEFU;
constexpr uint16_t SOMEIP_MID_MAGIC_COOKIE_SERVER = 0x8000U;
constexpr uint16_t SOMEIP_MID_MAGIC_COOKIE_CLIENT = 0x0000U;

constexpr uint8_t SOMEIP_VER_ERROR_RESPONSE       = 0x01U;
constexpr uint32_t SOMEIP_LEN_ERROR_RESPONSE      = 0x00000008U;

constexpr int SD_ENTRY_SIZE                              = 16;
constexpr uint16_t SD_METHOD_ID                          = 0x8100U;
constexpr uint16_t SD_SERVICE_ID                         = 0xFFFFU;
constexpr uint16_t SD_CLIENT_ID                          = 0x0000U;
constexpr uint8_t SD_PROTOCOL_VERSION                    = 0x01U;
constexpr uint8_t SD_INTERFACE_VERSION                   = 0x01U;
constexpr uint8_t SD_MESSAGE_TYPE                        = 0x02U;
constexpr uint8_t SD_RETURN_CODE                         = 0x00U;
constexpr uint32_t SD_MESSAGE_HEADER_SIZE                = 12U;
constexpr uint32_t SD_ENTRIES_HEADER_SIZE                = 4U;
constexpr uint32_t SD_OPTIONS_HEADER_SIZE                = 4U;
constexpr uint16_t SD_IPv4_ENDPOINT_MULTICAST_OPT_LENGTH = 0x0009U;
constexpr uint16_t SD_IPv4_ENDPOINT_OPTION_LENGTH        = 0x0009U;
constexpr uint32_t SD_LENGTH_OF_ENTRIES_IDX              = 20U;
constexpr size_t SD_ENTRIES_ARRAY_IDX                    = 24U;
constexpr uint16_t SD_OPTION_LENGTH_SIZE                 = 2U;
constexpr uint16_t SD_OPTION_TYPE_SIZE                   = 1U;

constexpr uint8_t TP_FLAG                  = 0x20U;
constexpr uint16_t TP_OFFSET_BASE          = 16U;
constexpr uint32_t TP_REORDER_MAX_DISTANCE = 3U;
constexpr uint8_t TP_MORE_SEGMENTS_FLAG    = 0x1U;
constexpr uint8_t TP_LAST_SEGMENT_FLAG     = 0x0U;

constexpr uint32_t TIME_ONE_SECOND_IN_MS_VAL = 1000U;
constexpr int64_t TIME_TIMEOUT_SECONDS       = 5;
constexpr int64_t TIME_TIMEOUT_USECONDS      = 0;
constexpr int64_t TIME_TIMEWAIT_ONE_SECOND   = 1;

constexpr uint16_t UNDEFINED_PORT     = 0U;
constexpr size_t MAX_BUFFER_LEN       = 65507U;
constexpr size_t UDP_MTU              = 1500U;
constexpr int MAX_RETRY_COUNT         = 65535;
constexpr int TCP_MAX_PEER_CONNECTION = 20;
#define COM_PROTOCOL_VERSION (0x1)
constexpr int NO_FLAG              = 0;
constexpr int EMPTY                = 0;
constexpr int FAIL_VALUE           = -1;
constexpr int UNINITIALIZED_SOCKET = -1;

constexpr uint64_t SIZEOF_KB_IN_BYTES = 1024U;
constexpr uint64_t SIZEOF_MB_IN_BYTES = 1024U * SIZEOF_KB_IN_BYTES;

constexpr uint32_t TP_HDR_LEN                = 4U;
constexpr uint32_t SD_HDR_LEN                = 12U;
constexpr uint32_t SOMEIP_HDR_LEN            = 8U;
constexpr uint32_t SOMEIP_HDR1_LEN           = 8U;
constexpr uint32_t SOMEIP_HDR2_LEN           = 8U;
constexpr uint32_t SOMEIP_HDR_FULL_LEN       = 16U;
constexpr uint32_t SOMEIP_AND_TP_HDR_LEN     = SOMEIP_HDR_LEN + TP_HDR_LEN;
constexpr size_t SOMEIP_AND_TP_HDR_FULL_LEN  = SOMEIP_HDR_FULL_LEN + TP_HDR_LEN;
constexpr uint32_t SOMEIP_SD_HDR_LEN         = SOMEIP_HDR_LEN + SD_HDR_LEN;
constexpr size_t SOMEIP_SD_HDR_FULL_LEN      = SOMEIP_HDR_FULL_LEN + SD_HDR_LEN;

constexpr uint32_t IDX_MESSAGE_ID          = 0U;
constexpr uint32_t IDX_SERVICE_ID          = 0U;
constexpr uint32_t IDX_METHOD_ID           = 2U;
constexpr uint32_t IDX_LENGTH              = 4U;
constexpr uint8_t IDX_SIGNAL_BASED_PAYLOAD = 8U;
constexpr uint32_t IDX_REQUEST_ID          = 8U;
constexpr uint32_t IDX_CLIENT_ID           = 8U;
constexpr uint32_t IDX_SESSION_ID          = 10U;
constexpr uint32_t IDX_PROTOCOL_VER        = 12U;
constexpr uint32_t IDX_INTERFACE_VER       = 13U;
constexpr uint32_t IDX_MESSAGE_TYPE        = 14U;
constexpr uint32_t IDX_RETURN_CODE         = 15U;
constexpr uint8_t IDX_PAYLOAD              = 16U;
constexpr uint32_t IDX_TP_OFFSET           = 16U;
constexpr uint32_t IDX_TP_MORE_FLAG        = 19U;
constexpr uint32_t IDX_TP_PAYLOAD          = 20U;

constexpr uint16_t MASK_MSB_METHOD_ID = 0x7FU;
constexpr uint16_t MASK_MSB_EVENT_ID  = 0x80U;

constexpr uint32_t IDX_SD_ENTRIES_LENGTH = 20U;
constexpr uint32_t IDX_SD_ENTRIES_ARRAY  = 24U;

constexpr uint8_t SIGNALBASED_HDR_FULL_LEN = 8U;

constexpr uint8_t MAX_RETRY_SUBSCRIBE = 255U;

const uint16_t MIN_SESSION_ID  = 0x1U;
const uint16_t MAX_SESSION_ID  = 0xFFFFU;
const uint16_t ZERO_SESSION_ID = 0x0U;
const size_t ERROR_MSG_SIZE    = 1024U;

} // namespace someip
} // namespace com
} // namespace ara

#endif /* SRC_INTERFACE_DEFINES_HPP_ */
