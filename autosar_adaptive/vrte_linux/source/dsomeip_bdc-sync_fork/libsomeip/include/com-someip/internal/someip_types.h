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

#ifndef SOMEIP_LIB_TYPES_H
#define SOMEIP_LIB_TYPES_H

#include "primitive_types.h"

#include <ara/core/map.h>
#include <tuple>

namespace ara
{
namespace com
{
namespace someip
{
using available_instance_key_t = std::tuple<service_id_t, instance_id_t, major_version_t, minor_version_t>;
using available_instance_map_t = ara::core::Map<available_instance_key_t, bool>;

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_TYPES_H
