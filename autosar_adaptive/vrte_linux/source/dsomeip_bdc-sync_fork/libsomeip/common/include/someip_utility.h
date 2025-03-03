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

#ifndef SOMEIP_IP_UTILITY_H
#define SOMEIP_IP_UTILITY_H

#include "ara/core/string.h"
#include "enumeration_types.h"
#include "primitive_types.h"

#include <algorithm>
#include <ara/core/vector.h>
#include <random>

namespace ara
{
namespace com
{
namespace someip
{
class someip_utility
{
public:
    static ip_addr_t convert_ipv4_address_from_string(const ara::core::String& _ip_address);
    static ip_addr_t convert_ipv4_address_from_string(const ara::core::String& _ip_address, E_Error_Code& error_code);
    static ara::core::String convert_ipv4_addr_to_string(ip_addr_t addr);
    static uint32_t get_random_num(uint32_t min, uint32_t max);
    static bool is_unsigned_integer(const ara::core::String& _string);
    static uint32_t get_uint32_value(const ara::core::Vector<uint8_t>& buffer, uint32_t offset);

private:
    static ara::core::Vector<ara::core::String> split_string(const ara::core::String& _string, char _delimiter);
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IP_UTILITY_H
