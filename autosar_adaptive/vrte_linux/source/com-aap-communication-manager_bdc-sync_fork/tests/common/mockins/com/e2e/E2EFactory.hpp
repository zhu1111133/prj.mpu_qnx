/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef E2EFACTORY_HPP
#define E2EFACTORY_HPP

#include "mocks/com/e2e/Mock_E2EFactory.hpp"

namespace com
{
namespace e2e
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
static Mock_E2EFactory* MockE2EFactory;

} // namespace mock

inline namespace mockin
{
/** @brief Wrapper functions to call the static object's functions. */

static inline IE2EProtector* getE2EProtector(const ProfileConfig& profileConfig)
{
    return mock::MockE2EFactory->getE2EProtector(profileConfig);
}

static inline IE2EChecker* getE2EChecker(const ProfileConfig& profileConfig)
{
    return mock::MockE2EFactory->getE2EChecker(profileConfig);
}

} // namespace mockin
} // namespace e2e
} // namespace com

#endif