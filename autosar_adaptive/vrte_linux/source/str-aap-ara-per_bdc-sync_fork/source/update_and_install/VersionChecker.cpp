/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "VersionChecker.h"
#include "VersionNumber.h"

#include "utils/chrono_measurement.h"

#include "ara/core/string.h"

#include <sys/types.h>

#include <fstream>

namespace update_and_install
{

VersionChecker::EComparisonResult
VersionChecker::compareVersions(const ara::core::String& currentVersion,
                                const ara::core::String& storedVersion) const noexcept
{
    CHRONO_MEASUREMENT;
    VersionChecker::EComparisonResult retVal = EComparisonResult::invalid;

    std::shared_ptr<IVersionNumber> currentVersionptr = make_sharedVersionNumber(currentVersion);
    std::shared_ptr<IVersionNumber> storedSWCVersionptr = make_sharedVersionNumber(storedVersion);

    // Only if all versions are valid they can be compared
    if (storedSWCVersionptr->isValid() && currentVersionptr->isValid())
    {
        if (storedSWCVersionptr->isLowerThan(*currentVersionptr))
        {
            retVal = EComparisonResult::newer;
        }
        else if (storedSWCVersionptr->isGreaterThan(*currentVersionptr))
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

}  // namespace update_and_install
