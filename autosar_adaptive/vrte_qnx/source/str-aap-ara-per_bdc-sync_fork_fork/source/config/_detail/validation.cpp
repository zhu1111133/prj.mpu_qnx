/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "validation.h"

#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/array.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>

namespace config
{
namespace _detail
{

// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] bool
Validation::isUriStringValid(ara::core::StringView uriString) noexcept
{
    // check scheme
    ara::core::StringView path {};
    const ara::core::StringView schemeSeparator { "://" };
    auto schemeEndPos { uriString.find(schemeSeparator) };
    if (schemeEndPos != ara::core::StringView::npos)
    {
        // there is a scheme in the URI string, check if the scheme is file
        ara::core::StringView schemePrefix { uriString.substr(0U, schemeEndPos) };
        if (schemePrefix != "file")
        {
            ARA_PER_LOG_INFO() << "[URI string: " << uriString
                               << "] scheme is present in the URI string and it is not 'file://'";
            return false;
        }
        else
        {
            // scheme is file://, get path
            // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
            path = uriString.substr(schemePrefix.size() + schemeSeparator.size());
        }
    }
    else
    {
        path = uriString;
    }

    // check path length
    if (path.size() == 0U)
    {
        ARA_PER_LOG_INFO() << "[URI string: " << uriString << "] no path is present in the URI string";
        return false;
    }

    // check path start
    if (path[0U] != '/')
    {
        ARA_PER_LOG_INFO() << "[URI string: " << uriString << "] path in the URI string doesn't start with '/'";
        return false;
    }

    // check rejected substrings
    const ara::core::Array<ara::core::StringView, 7> rejectedSubstrings { ",", ";", "'\0'", "./", "../", "/.", "/.." };
    for (auto str : rejectedSubstrings)
    {
        auto strPos { path.find(str) };
        if (strPos != ara::core::StringView::npos)
        {
            ARA_PER_LOG_INFO() << "[URI string: " << uriString << "] forbidden substring'" << str
                               << "' is present in the path in the URI string";
            return false;
        }
    }

    // return success
    return true;
}

}  // namespace _detail
}  // namespace config
