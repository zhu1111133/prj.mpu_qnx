/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_LOGGING_H
#define UTILS_LOGGING_H
#include "pretty_function.h"

#include <ara/log/logger.h>

#include <cstring>

namespace utils
{
// clang-format off
/// @note Inline function so that we don't need to mock it during test. In general don't want to mock logging stuff.
inline ara::log::Logger&
_getLogger() noexcept
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is safe because the static is a function local.", true);
    static ara::log::Logger& log { ara::log::CreateLogger("PER", "ARA_PER logging context") };
    return log;
}

// clang-format on

}  // namespace utils

#define ARA_PER_LOG_FATAL() (utils::_getLogger().LogFatal() << ARA_PER_PRETTY_FUNCTION)
#define ARA_PER_LOG_ERROR() (utils::_getLogger().LogError() << ARA_PER_PRETTY_FUNCTION)
#define ARA_PER_LOG_WARN() (utils::_getLogger().LogWarn() << ARA_PER_PRETTY_FUNCTION)
#define ARA_PER_LOG_INFO() (utils::_getLogger().LogInfo() << ARA_PER_PRETTY_FUNCTION)
#define ARA_PER_LOG_DEBUG() (utils::_getLogger().LogDebug() << ARA_PER_PRETTY_FUNCTION)
#define ARA_PER_LOG_VERBOSE() (utils::_getLogger().LogVerbose() << ARA_PER_PRETTY_FUNCTION)

// Convenience macro to allow changing the log level for all public interface logs
#define ARA_PER_LOG_PUBLIC_INTERFACE() (utils::_getLogger().LogInfo() << ARA_PER_PRETTY_FUNCTION)

// Standard log messages
#define ARA_PER_LOG_ALLOC_FAILED(size, type) ARA_PER_LOG_ERROR() << "Allocation failed, tried to allocate a" << type << "of size (" << size << ")"

#endif  // UTILS_LOGGING_H
