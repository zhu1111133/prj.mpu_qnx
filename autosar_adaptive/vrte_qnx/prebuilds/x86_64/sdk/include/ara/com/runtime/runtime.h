/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_COM_RUNTIME_RUNTIME_H
#define ARA_COM_RUNTIME_RUNTIME_H

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"

namespace ara
{
namespace com
{
/** @brief Forward declaration of InstanceIdentifier. */
class InstanceIdentifier;

/** @brief Forward declaration of InstanceIdentifierContainer. */
using InstanceIdentifierContainer = ara::core::Vector<InstanceIdentifier>;

namespace runtime
{
/**
 * @brief Translate the InstanceSpecifier to a list of InstanceIdentifiers.
 *
 * The size of the list could be 0, 1 or greater than 1 depending on the match.
 *
 * @param modelName The InstanceSpecifier to be translated.
 * @return ara::core::Result<ara::com::InstanceIdentifierContainer> An InstanceIdentifier list if successful, otherwise
 * an error code indicating the error.
 *
 * Possible error codes are:
 * - ara::com::ComErrc::kInstanceIDCouldNotBeResolved: ResolveInstanceIDs() failed to resolve InstanceId from
 * InstanceSpecifier, i.e. is not mapped correctly.
 *
 * @remark
 * {SWS_CM_EXT_00118_1}
 */
ara::core::Result<ara::com::InstanceIdentifierContainer> ResolveInstanceIDs(ara::core::InstanceSpecifier modelName);

} // namespace runtime
} // namespace com
} // namespace ara

#endif // ARA_COM_RUNTIME_RUNTIME_H
