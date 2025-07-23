#include "environment.h"

#include <ara/core/abort.h>

#include <algorithm>
#include <cstdlib>

using ara::core::Optional;
using ara::core::Span;
using ara::core::StringView;

namespace utils
{

Optional<StringView>
Environment::get(const utils::pmr::String& key, Span<char> outBuf) noexcept
{
    // get value
    const char* value { std::getenv(key.c_str()) };
    if (value == nullptr)
    {
        return ara::core::nullopt;
    }

    // check size
    StringView temporaryViewNoReturn { value };
    if (temporaryViewNoReturn.size() > outBuf.size())
    {
        return ara::core::nullopt;
    }

    // write output and return view
    static_cast<void>(std::copy(temporaryViewNoReturn.begin(), temporaryViewNoReturn.end(), outBuf.begin()));
    return StringView { outBuf.data(), temporaryViewNoReturn.size() };
}

StringView
Environment::processIdentifier() noexcept
{
    constexpr auto error { "Environment variable PROCESSIDENTIFIER not set or exceeds size limits, required by "
                           "ara::per" };

    static char buf[MAX_ENV_VALUE_SIZE] {};
    Span<char> bufSpan { buf, MAX_ENV_VALUE_SIZE - 1U };  // leave space because 'get' doesn't write null terminator
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Because static function local used to initialize a variable only once.", true);
    static StringView value { unwrapOrAbort(get("PROCESSIDENTIFIER", bufSpan), error) };

    return value;
}

StringView
Environment::executableVersion() noexcept
{
    constexpr auto error { "Environment variable EXECUTABLE_VERSION not set or exceeds size limits, required by "
                           "ara::per" };

    static char buf[MAX_ENV_VALUE_SIZE] {};
    Span<char> bufSpan { buf, MAX_ENV_VALUE_SIZE - 1U };  // leave space because 'get' doesn't write null terminator
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Because static function local used to initialize a variable only once.", true);
    static StringView value { unwrapOrAbort(get("EXECUTABLE_VERSION", bufSpan), error) };

    return value;
}

StringView
Environment::unwrapOrAbort(Optional<StringView> optValue, const char* abortMessage) noexcept
{
    if (optValue.has_value())
    {
        return *optValue;
    }
    else
    {
        ara::core::Abort(abortMessage);
    }
}

}  // namespace utils
