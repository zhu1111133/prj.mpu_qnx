//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_RUNTIME_RUNTIME_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_RUNTIME_RUNTIME_H_INCLUDED


#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"
#include "ara/com/com_error_domain.h"
#include "mock_delegatee.h"
#include "ara/com/runtime/runtimeMock.h"
namespace ara {

namespace com {

/** @brief Forward declaration of InstanceIdentifier. */
class InstanceIdentifier;

/** @brief Forward declaration of InstanceIdentifierContainer. */
using InstanceIdentifierContainer = ara::core::Vector<InstanceIdentifier>;

namespace runtime {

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
static ara::core::Result<ara::com::InstanceIdentifierContainer> ResolveInstanceIDs( ara::core::InstanceSpecifier modelName )
{
   return araComRuntimeMock::GetDelegatee().ResolveInstanceIDs( modelName );
}

} // namespace runtime

} // namespace com

} // namespace ara

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_RUNTIME_RUNTIME_H_INCLUDED
