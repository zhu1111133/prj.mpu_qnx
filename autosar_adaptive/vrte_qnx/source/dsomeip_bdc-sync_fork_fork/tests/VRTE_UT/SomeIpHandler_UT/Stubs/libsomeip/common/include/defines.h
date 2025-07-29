//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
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
constexpr uint16_t SOMEIP_SID_MAGIC_COOKIE        = 0xFFFFU;
constexpr uint16_t SOMEIP_MID_MAGIC_COOKIE_SERVER = 0x8000U;
constexpr uint16_t SOMEIP_MID_MAGIC_COOKIE_CLIENT = 0x0000U;
constexpr uint8_t TP_FLAG                         = 0x20U;
constexpr uint16_t UNDEFINED_PORT                 = 0U;
constexpr int TCP_MAX_PEER_CONNECTION             = 1200;
#define COM_PROTOCOL_VERSION (0x1)
constexpr uint32_t SOMEIP_HDR_LEN                 = 8U;
constexpr uint32_t SOMEIP_HDR_FULL_LEN            = 16U;
constexpr uint32_t IDX_SERVICE_ID                 = 0U;
constexpr uint32_t IDX_METHOD_ID                  = 2U;
constexpr uint32_t IDX_LENGTH                     = 4U;
constexpr uint8_t IDX_SIGNAL_BASED_PAYLOAD        = 8U;
constexpr uint32_t IDX_REQUEST_ID                 = 8U;
constexpr uint32_t IDX_INTERFACE_VER              = 13U;
constexpr uint32_t IDX_MESSAGE_TYPE               = 14U;
constexpr uint8_t IDX_PAYLOAD                     = 16U;
constexpr uint8_t SIGNALBASED_HDR_FULL_LEN        = 8U;
const uint16_t MIN_SESSION_ID                     = 0x1U;
const uint16_t MAX_SESSION_ID                     = 0xFFFFU;
const uint16_t ZERO_SESSION_ID                    = 0x0U;

} // namespace someip
} // namespace com
} // namespace ara

#endif /* SRC_INTERFACE_DEFINES_HPP_ */
