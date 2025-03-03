// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
/// @copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @attention Disclaimer - This is currently under development, therefore
/// it should not be used by clients
//==============================================================================

#ifndef ARA_TSYNC_TSYNC_HPP_INCLUDED
#define ARA_TSYNC_TSYNC_HPP_INCLUDED
#include "ara/core/map.h"
#include "ara/core/result.h"

namespace ara {
namespace tsync {

/**
 * @brief Type specifying the mapping of lower level timebase identifiers to
 * adaptive timebase resources.
 */
using TsyncIdentifierMap = ara::core::Map<uint32_t, ara::core::StringView>;

/**
 * @brief Initializes adaptive timebase resources and maps these to lower level
 * timebase identifiers of a tsync domain.
 *
 * This method shall be called by the entity managing the lifecycle of timebase
 * resources. The values for the passed in timebases shall be obtained from the ECU
 * configuration.
 *
 * @returns A result object that indicates whether the timebase resources
 * were successfully initialized.
 */
ara::core::Result<void> InitializeTimeBaseResources(const TsyncIdentifierMap& tbrs);

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_TSYNC_HPP_INCLUDED
