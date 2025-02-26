/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "VersionNumber.h"

#include "utils/checked_arithmetic.h"
#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"

#include <ara/core/string_view.h>

#include <climits>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized" //SEM: Added to avoid 'may be used uninitialized' error in <regex>
#include <regex>
#pragma GCC diagnostic pop
namespace persistency
{

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 3 * VERSION_MAX
VersionNumber::VersionNumber() noexcept : IVersionNumber {}, m_alloc(GLOBAL_MEM::get().get_memory_resource())
{
    CHRONO_MEASUREMENT;
    major = "";
    minor = "";
    patch = "";
    isValidVersion = false;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 3 * VERSION_MAX
// coverity[autosar_cpp14_a15_5_2_violation] The design of the program does not raise the std::terminate exception.
// coverity[autosar_cpp14_a15_5_3_violation] The design of the program does not raise the std::terminate exception.
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
VersionNumber::VersionNumber(const ara::core::StringView& version) noexcept
    : IVersionNumber {}
    , m_alloc(GLOBAL_MEM::get().get_memory_resource())
{
    CHRONO_MEASUREMENT;

    ara::core::StringView verSubStr {};

    major = "";
    minor = "";
    patch = "";
    // valid_number will be set to false wherever an error is encountered
    isValidVersion = true;

    // check if the version string matches the expected format
    // coverity[autosar_cpp14_a15_4_2_violation] The design of the program does not raise the std::regex_error exception.
    const std::regex filterExpr { regexRevisionLabel };

    using BidirIt = typename decltype(verSubStr)::const_iterator;
    std::match_results<BidirIt> match {};

    if (std::regex_match(version.begin(), version.end(), match, filterExpr))
    {
        // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "An implicit conversion changes the underlying signedness of the expression, this has to be addressed and fixed.", true)
        major = ara::core::StringView(match[1]);
        // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "An implicit conversion changes the underlying signedness of the expression, this has to be addressed and fixed.", true)
        minor = ara::core::StringView(match[2]);
        // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "An implicit conversion changes the underlying signedness of the expression, this has to be addressed and fixed.", true)
        patch = ara::core::StringView(match[3]);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Version string: '" << version
                            << "' did not match the expected format (see StrongRevisionLabelString in the TPS "
                               "manifest)";
        isValidVersion = false;
    }
}

bool
VersionNumber::isValid() const noexcept
{
    CHRONO_MEASUREMENT;
    return isValidVersion;
}

bool
VersionNumber::isLowerThan(const IVersionNumber& rhs) const noexcept
{
    CHRONO_MEASUREMENT;
    const VersionNumber* l_rhs { dynamic_cast<const VersionNumber*>(&rhs) };
    if (l_rhs != nullptr)
    {
        return (major < l_rhs->major) || ((major == l_rhs->major) && isStringLower(minor, l_rhs->minor)) ||
               ((major == l_rhs->major) && (minor == l_rhs->minor) && isStringLower(patch, l_rhs->patch));
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Cast failed - returning 'false'!";
        return false;
    }
}

bool
VersionNumber::isEqualTo(const IVersionNumber& rhs) const noexcept
{
    CHRONO_MEASUREMENT;
    const VersionNumber* l_rhs { dynamic_cast<const VersionNumber*>(&rhs) };
    if (l_rhs != nullptr)
    {
        return ((major == l_rhs->major) && (minor == l_rhs->minor) && (patch == l_rhs->patch));
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Cast failed - returning 'false'!";
        return false;
    }
}

std::shared_ptr<IVersionNumber>
make_sharedVersionNumber(const ara::core::StringView& version)
{
    CHRONO_MEASUREMENT;
    return std::make_shared<VersionNumber>(version);
}

bool
VersionNumber::isStringLower(const ara::core::StringView& lhs, const ara::core::StringView& rhs)
{
    bool result { false };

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
        auto compResult { lhs.compare(rhs) };
        if (compResult < 0)
        {
            result = true;
        }
    }
    return result;
}

}  // namespace persistency
