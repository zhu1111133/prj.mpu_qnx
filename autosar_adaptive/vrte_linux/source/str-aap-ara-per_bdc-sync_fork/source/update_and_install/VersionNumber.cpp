/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "VersionNumber.h"

#include "utils/chrono_measurement.h"
#include "utils/logging.h"

#include "ara/core/string.h"

#include <climits>
#include <regex>

namespace update_and_install
{

using utils::Log;

VersionNumber::VersionNumber() noexcept
{
    CHRONO_MEASUREMENT;
    major = "";
    minor = "";
    patch = "";
    build = "";
    isValidVersion = false;
}

VersionNumber::VersionNumber(const ara::core::String& version) noexcept
{
    CHRONO_MEASUREMENT;
    size_t curPos = 0U;
    size_t nextPos = 0U;

    ara::core::String verSubStr;

    major = "";
    minor = "";
    patch = "";
    build = "";
    // valid_number will be set to false wherever an error is encountered
    isValidVersion = true;

    // check if the version string matches the expected format
    std::regex filterExpr(regexRevisionLabel);
    if (std::regex_match(version.begin(), version.end(), filterExpr))
    {
        // version strings matches with expected format, proceed with processing

        // Hint: The handling of the version parts is done here sequentially without loop or other optimizations
        //       as the handling will change for the next AR-version and then the loop needs to be unrolled.

        // Get the major version
        curPos = nextPos;
        nextPos = version.find_first_of(".", curPos);
        if (nextPos != ara::core::String::npos)
        {
            major = version.substr(curPos, nextPos - curPos);
        }
        else
        {
            Log.LogError() << "Version string: " << version << " - Major version not found";
            isValidVersion = false;
        }

        // Get the minor version
        if ((nextPos != ara::core::String::npos) && isValidVersion)
        {
            curPos = nextPos + 1U;
            nextPos = version.find_first_of(".", curPos);
            if (nextPos != ara::core::String::npos)
            {
                minor = version.substr(curPos, nextPos - curPos);
            }
            else
            {
                Log.LogError() << "Version string: " << version << " - Minor version not found";
                isValidVersion = false;
            }
        }
        else
        {
            isValidVersion = false;
        }

        // Get the patch version
        if ((nextPos != ara::core::String::npos) && isValidVersion)
        {
            curPos = nextPos + 1U;
            nextPos = version.find_first_of(".-+", curPos);

            // check if build part is present in version string
            if (nextPos != ara::core::String::npos)
            {
                patch = version.substr(curPos, nextPos - curPos);
            }
            else
            {
                // there is no build part in version string
                patch = version.substr(curPos);
            }
        }
        else
        {
            isValidVersion = false;
        }

        // Also process the build number - this is currently not used, so do not fail if there is a problem
        if (nextPos != ara::core::String::npos)
        {
            build = version.substr(nextPos);
        }
        else
        {
            Log.LogDebug() << "Version string: " << version << " - build label not present";
        }
    }
    else
    {
        isValidVersion = false;
        Log.LogError() << "Version string: " << version << " - did not match the expected RevisionLabel format";
    }
}

bool
VersionNumber::isValid() const noexcept
{
    CHRONO_MEASUREMENT;
    return isValidVersion;
}

ara::core::String
VersionNumber::to_string() const noexcept
{
    CHRONO_MEASUREMENT;
    ara::core::String hlpr = "";
    hlpr += major;
    hlpr += ".";
    hlpr += minor;
    hlpr += ".";
    hlpr += patch;
    hlpr += build;
    return hlpr;
}

bool
VersionNumber::isLowerThan(const IVersionNumber& rhs) const noexcept
{
    CHRONO_MEASUREMENT;
    const VersionNumber* l_rhs = dynamic_cast<const VersionNumber*>(&rhs);
    if (l_rhs != nullptr)
    {
        return (major < l_rhs->major) || ((major == l_rhs->major) && isStringLower(minor, l_rhs->minor)) ||
               ((major == l_rhs->major) && (minor == l_rhs->minor) && isStringLower(patch, l_rhs->patch));
    }
    else
    {
        Log.LogError() << "isLowerThan: Cast failed - returning 'false'!";
        return false;
    }
}

bool
VersionNumber::isEqualTo(const IVersionNumber& rhs) const noexcept
{
    CHRONO_MEASUREMENT;
    const VersionNumber* l_rhs = dynamic_cast<const VersionNumber*>(&rhs);
    if (l_rhs != nullptr)
    {
        return ((major == l_rhs->major) && (minor == l_rhs->minor) && (patch == l_rhs->patch));
    }
    else
    {
        Log.LogError() << "isEqualTo: Cast failed - returning 'false'!";
        return false;
    }
}

std::shared_ptr<IVersionNumber>
make_sharedVersionNumber(const ara::core::String& version)
{
    CHRONO_MEASUREMENT;
    return std::make_shared<VersionNumber>(version);
}

bool
VersionNumber::isStringLower(const ara::core::String& lhs, const ara::core::String& rhs)
{
    bool result = false;

    if (lhs.length() < rhs.length())
    {
        result = true;
    }
    else if (lhs.length() > rhs.length())
    {
        // to return false
    }
    else
    {
        auto compResult = lhs.compare(rhs);
        if (compResult < 0)
        {
            result = true;
        }
    }
    return result;
}

}  // namespace update_and_install
