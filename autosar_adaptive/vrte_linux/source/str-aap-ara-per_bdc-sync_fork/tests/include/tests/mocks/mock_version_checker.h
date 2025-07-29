/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_VERSION_CHECKER_H
#define MOCK_VERSION_CHECKER_H

#include "update_and_install/IVersionChecker.h"

#include <gmock/gmock.h>

using ara::core::String;

using update_and_install::IVersionChecker;

class MockVersionChecker : public IVersionChecker
{
public:
    MOCK_METHOD(EComparisonResult, mock_compareVersions, (const String&, const String&), (const, noexcept));

    EComparisonResult
    compareVersions(const String& currentVersion, const String& storedVersion) const noexcept
    {
        return mock_compareVersions(currentVersion, storedVersion);
    }
};

std::shared_ptr<MockVersionChecker> mockVersionCheckerPtr;

namespace update_and_install
{
std::shared_ptr<IVersionChecker>
make_sharedVersionChecker()
{
    return mockVersionCheckerPtr;
}
}  // namespace update_and_install

#endif  // MOCK_VERSION_CHECKER_H
