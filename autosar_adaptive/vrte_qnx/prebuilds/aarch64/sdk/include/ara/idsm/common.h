//==============================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------------------------------
// copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef IDSM_LIB_COMMON_H
#define IDSM_LIB_COMMON_H

#include <cstdint>

#include "ara/core/span.h"

namespace ara
{
namespace idsm
{
/**
 * @brief ContextDataType used for sending context data to the IdsM
 * @traceid{SWS_AIDSM_10201}@tracestatus{draft}
 */
using ContextDataType = ara::core::Span<std::uint8_t>;

/**
 * @brief TimestampType used for setting optional sensor-specific timestamp for
 * events
 * @note Only 62 least-significant bits are used as timestamp value and stored
 * or transmitted, respectively
 * @traceid{SWS_AIDSM_10202}@tracestatus{draft}
 */
using TimestampType = std::uint64_t;

/**
 * @brief CountType used for setting optional count for events pre-qualified by
 * sensors
 * @traceid{SWS_AIDSM_10203}@tracestatus{draft}
 */
using CountType = std::uint16_t;
} // namespace idsm
} // namespace ara

#endif // IDSM_LIB_COMMON_H
