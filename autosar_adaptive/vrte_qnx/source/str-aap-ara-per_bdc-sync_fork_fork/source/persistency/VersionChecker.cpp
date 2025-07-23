/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "VersionChecker.h"
#include "VersionNumber.h"

#include "utils/chrono_measurement.h"

#include <sys/types.h>

#include <fstream>

namespace persistency
{

VersionChecker::EComparisonResult
VersionChecker::compareVersions(const ara::core::StringView& currentVersion,
                                const ara::core::StringView& storedVersion) const noexcept
{
    CHRONO_MEASUREMENT;
    VersionChecker::EComparisonResult retVal { EComparisonResult::invalid };

    std::shared_ptr<IVersionNumber> currentVersionPtr { make_sharedVersionNumber(currentVersion) };
    std::shared_ptr<IVersionNumber> storedStorageVersionPtr { make_sharedVersionNumber(storedVersion) };

    // Only if all versions are valid they can be compared
    if (storedStorageVersionPtr->isValid() && currentVersionPtr->isValid())
    {
        if (storedStorageVersionPtr->isLowerThan(*currentVersionPtr))
        {
            retVal = EComparisonResult::newer;
        }
        else if (storedStorageVersionPtr->isGreaterThan(*currentVersionPtr))
        {
            retVal = EComparisonResult::older;
        }
        else
        {
            retVal = EComparisonResult::equal;
        }
    }
    else
    {
        retVal = EComparisonResult::invalid;
    }

    return retVal;
}

std::shared_ptr<IVersionChecker>
make_sharedVersionChecker()
{
    CHRONO_MEASUREMENT;
    return std::make_shared<VersionChecker>();
}

}  // namespace persistency
