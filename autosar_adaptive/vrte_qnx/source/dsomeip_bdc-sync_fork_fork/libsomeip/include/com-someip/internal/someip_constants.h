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

#ifndef SOMEIP_CONSTANTS_H
#define SOMEIP_CONSTANTS_H

#include "defines.h"
#include "enumeration_types.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
const event_id_t ANY_EVENT           = 0xFFFFU;
const method_id_t ANY_METHOD         = 0x7FFFU;
const service_id_t ANY_SERVICE       = 0xFFFFU;
const instance_id_t ANY_INSTANCE     = 0xFFFFU;
const eventgroup_id_t ANY_EVENTGROUP = 0xFFFFU;
const major_version_t ANY_MAJOR      = 0xFFU;
const minor_version_t ANY_MINOR      = 0xFFFFFFFFU;
const uint8_t MSG_ID_HEADER_SIZE     = 4U;
const uint8_t LEN_HEADER_SIZE        = 4U;

} // namespace someip
} // namespace com
} // namespace ara

#endif