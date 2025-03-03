/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_COM_RUNTIME_TESTING_RUNTIME_HPP
#define ARA_COM_RUNTIME_TESTING_RUNTIME_HPP

#include "ara/com/types.h"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
/** @brief Forward declaration of InstanceIdentifier. */
// class InstanceIdentifier;

/** @brief Forward declaration of InstanceIdentifierContainer. */
// using InstanceIdentifierContainer = ara::core::Vector<InstanceIdentifier>;

namespace runtime
{
namespace testing
{
/**
 * @brief Mock class with mocks for all static function in the runtime namespace.
 */
class Mock_runtime
{
public:
    MOCK_METHOD1(ResolveInstanceIDs, ara::core::Result<InstanceIdentifierContainer>(ara::core::InstanceSpecifier));
};

} // namespace testing

} // namespace runtime
} // namespace com
} // namespace ara

#endif // ARA_COM_RUNTIME_TESTING_RUNTIME_HPP
