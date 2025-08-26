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

#ifndef SOMEIP_CONFIGURATION_VALIDATOR_H
#define SOMEIP_CONFIGURATION_VALIDATOR_H

#include "config_types.h"
#include "enumeration_types.h"
#include "log_manager.h"

#include <algorithm>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <array>
#include <fstream>
#include <limits>
#include <memory>
#include <sstream>

#define D_EMPTY_STRING ""
#define D_UINT8_MAX_RANGE std::numeric_limits<uint8_t>::max()
#define D_UINT8_ZERO static_cast<uint8_t>(0)
#define D_UINT8_ONE static_cast<uint8_t>(1)
#define D_UINT16_MAX_RANGE std::numeric_limits<uint16_t>::max()
#define D_UINT16_ZERO static_cast<uint16_t>(0)
#define D_UINT16_ONE static_cast<uint16_t>(1)
#define D_UINT32_MAX_RANGE std::numeric_limits<uint32_t>::max()
#define D_UINT32_ZERO static_cast<uint32_t>(0)
#define D_UMEDIUMINT_MAX_RANGE static_cast<uint32_t>(0xFFFFFF)

#define D_SERVICE_ID_MIN static_cast<uint16_t>(0x0001)
#define D_SERVICE_ID_MAX static_cast<uint16_t>(0xFFFD)
#define D_INSTANCE_ID_MIN static_cast<uint16_t>(0x0001)
#define D_INSTANCE_ID_MAX static_cast<uint16_t>(0xFFFF)
#define D_METHOD_ID_MIN static_cast<uint16_t>(0x0001)
#define D_METHOD_ID_MAX static_cast<uint16_t>(0x7FFE)
#define D_EVENT_ID_MIN static_cast<uint16_t>(0x8001)
#define D_EVENT_ID_MAX static_cast<uint16_t>(0xFFFE)

#define D_TTL_MIN static_cast<uint32_t>(1)
#define D_MAJOR_MAX static_cast<uint8_t>(0xFE)
#define D_MINOR_MAX static_cast<uint32_t>(0xFFFFFFFF)
#define D_EVENTGROUP_ID_MIN static_cast<uint16_t>(0x0001)
#define D_EVENTGROUP_ID_MAX static_cast<uint16_t>(0xFFFE)
#define D_UNICAST_MAX 0xDFFFFFFF
#define D_MULTICAST_MIN 0xE0000000
#define D_MULTICAST_MAX 0xEFFFFFFF
#define D_NETMASK_MAX 0xFFFFFFFF
#define D_TIMER_MIN 0
#define D_TIMER_MAX 4294967.295
#define D_UDP_RX_BUFFER_MIN static_cast<uint32_t>(1)

#define D_CONFIG_PROTOCOL_TCP "tcp"
#define D_CONFIG_PROTOCOL_UDP "udp"
#define D_CONFIG_TRUE "true"
#define D_CONFIG_FALSE "false"

#define D_IPV4_ADDR_MIN static_cast<uint32_t>(0x00000000)
#define D_IPV4_ADDR_USABLE_HOSTS_MAX static_cast<uint32_t>(0xFFFFFFFE)
#define D_ONE_BIT_POS static_cast<uint8_t>(1)

namespace ara
{
namespace com
{
namespace someip
{
class config_validator
{
public:
    static bool is_float(const ara::core::String& p_str);
    static bool is_valid_hex(const ara::core::String& p_hex_string);

    static E_Error_Code is_valid_num(const ara::core::String& p_num_str, e_config_id_type& p_num_format);
    static E_Error_Code is_valid_bool(const ara::core::String& p_str, bool& p_bool);

    static E_Error_Code is_valid_ipv4_address(const ara::core::String& p_address, e_config_ipv4 ipv4_type);
    static E_Error_Code is_valid_protocol(const ara::core::String& p_str, protocol_type& p_type);

    static bool is_ipv4_netmask(const ara::core::String& addr);

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static config_param_s<uint8_t> validate_vlan_priority(std::shared_ptr<socket_options> options, bool is_reliable);
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
