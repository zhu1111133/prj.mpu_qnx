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

#ifndef SOMEIP_LIB_SD_DEFINES_H
#define SOMEIP_LIB_SD_DEFINES_H

#include "entry_impl.h"
#include "option_impl.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
enum class offer_service_state : uint8_t
{
    NOT_READY = 0x00,
    READY     = 0x01,
};

enum class service_phase : uint8_t
{
    INIT         = 0x00,
    INITIAL_WAIT = 0x01,
    REPETITION   = 0x02,
    MAIN         = 0x03,
};

/**
 * \struct state_handling_cfg_s
 * \brief Structure containing config info for state handling
 */
struct state_handling_cfg_s
{
    config_param_s<delay_t> init_delay_min{};
    config_param_s<delay_t> init_delay_max{};
    config_param_s<uint32_t> rep_base_delay{};
    config_param_s<uint8_t> rep_max{};
};

/**
 * \struct src_dst_endpoint_s
 * \brief Struct containing config info for destination endpoints
 */
struct src_dst_endpoint_s
{
    /* RULECHECKER_comment(1, 2, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ip_endpoint_t src_endpoint{};
    ip_endpoint_t dst_endpoint{};

    inline bool operator==(const src_dst_endpoint_s& value) const
    {
        return ((src_endpoint == value.src_endpoint) && (dst_endpoint == value.dst_endpoint));
    }

    inline bool operator<(const src_dst_endpoint_s& value) const
    {
        return (std::tie(src_endpoint, dst_endpoint) < std::tie(value.src_endpoint, value.dst_endpoint));
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_DEFINES_H
