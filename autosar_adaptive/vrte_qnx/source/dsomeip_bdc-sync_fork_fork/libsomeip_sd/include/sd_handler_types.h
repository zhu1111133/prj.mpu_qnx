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

#ifndef SOMEIP_SD_HANDLER_TYPES_H
#define SOMEIP_SD_HANDLER_TYPES_H

#include "ara/core/map.h"
#include "enumeration_types.h"
#include "primitive_types.h"

#include <functional>

namespace ara
{
namespace com
{
namespace someip
{
using sd_availability_handler_t = std::function<void(service_id_t,
                                                     instance_id_t,
                                                     major_version_t,
                                                     minor_version_t,
                                                     const ara::core::Map<protocol_type, endpoint_t>&,
                                                     bool,
                                                     bool,
                                                     bool,
                                                     e_availability_status)>;
using sd_subscription_handler_t = std::function<
    void(service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const endpoint_t&, bool, bool, bool, bool)>;
using sd_subscriber_handler_t = std::function<void(service_id_t,
                                                   instance_id_t,
                                                   major_version_t,
                                                   eventgroup_id_t,
                                                   const ara::core::Map<protocol_type, endpoint_t>&,
                                                   bool,
                                                   bool,
                                                   bool,
                                                   bool)>;
using sd_tcp_state_handler_t  = std::function<
    void(service_id_t, instance_id_t, major_version_t, const ara::core::Map<protocol_type, endpoint_t>&, bool&)>;

} // namespace someip
} // namespace com
} // namespace ara

#endif
