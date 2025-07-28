/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_COM_RUNTIME_RUNTIME_H
#define ARA_COM_RUNTIME_RUNTIME_H

#include "mocks/ara/com/runtime/Mock_runtime.hpp"

namespace ara
{
namespace com
{
namespace runtime
{
namespace mockin
{
/** @brief Pointer for redirection to the actual mock object. */
static ::testing::NiceMock<testing::Mock_runtime>* MockRuntime;
} // namespace mockin

inline ara::core::Result<ara::com::InstanceIdentifierContainer> ResolveInstanceIDs(
    ara::core::InstanceSpecifier instanceSpecifier)
{
    return mockin::MockRuntime->ResolveInstanceIDs(instanceSpecifier);
}

} // namespace runtime
} // namespace com
} // namespace ara

#endif // ARA_COM_RUNTIME_RUNTIME_H
