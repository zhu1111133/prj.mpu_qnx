/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COM_E2E_TESTING_MOCK_E2EFACTORY_HPP
#define COM_E2E_TESTING_MOCK_E2EFACTORY_HPP

#include "e2e/E2EProfiles.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace e2e
{
namespace mock
{
class Mock_E2EFactory
{
public:
    MOCK_METHOD1(getE2EProtector, IE2EProtector*(const ProfileConfig&));
    MOCK_METHOD1(getE2EChecker, IE2EChecker*(const ProfileConfig&));
};

} // namespace mock
} // namespace e2e
} // namespace com

#endif // COM_E2E_TESTING_MOCK_PROFILE04_CHECKER_HPP
