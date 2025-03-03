/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_VERSION_CHECKER_H
#define MOCK_VERSION_CHECKER_H

#include "persistency/IVersionChecker.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

using persistency::IVersionChecker;

class MockVersionChecker : public IVersionChecker
{
public:
    MOCK_METHOD(EComparisonResult, mock_compareVersions, (const ara::core::StringView&, const ara::core::StringView&), (const, noexcept));

    EComparisonResult
    compareVersions(const ara::core::StringView& currentVersion, const ara::core::StringView& storedVersion) const noexcept
    {
        return mock_compareVersions(currentVersion, storedVersion);
    }
};

std::shared_ptr<MockVersionChecker> mockVersionCheckerPtr;

namespace persistency
{
std::shared_ptr<IVersionChecker>
make_sharedVersionChecker()
{
    return mockVersionCheckerPtr;
}
}  // namespace persistency

#endif  // MOCK_VERSION_CHECKER_H
