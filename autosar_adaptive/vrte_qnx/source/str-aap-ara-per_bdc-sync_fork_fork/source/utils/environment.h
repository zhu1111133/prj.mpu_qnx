#ifndef UTILS_ENVIRONMENT_H
#define UTILS_ENVIRONMENT_H

#include "utils/pmr.h"

#include <ara/core/optional.h>
#include <ara/core/span.h>
#include <ara/core/string_view.h>

namespace utils
{
/// @brief Utility helper to access environment variables.
class Environment
{
public:
    /// @brief   Attempts to read the contents of an environment variable into a buffer.
    /// @returns A StringView of the input buffer containing the value on success, otherwise nullopt if the environment
    ///          variable is not set, or if the buffer is not large enough.
    /// @warning No null terminator is written to outBuf.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Optional<ara::core::StringView>
    get(const utils::pmr::String& key, ara::core::Span<char> outBuf) noexcept;

    /// @brief Cached value of the environment variable PROCESSIDENTIFIER, if set.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::StringView
    processIdentifier() noexcept;

    /// @brief Cached value of the environment variable EXECUTABLE_VERSION, if set.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::StringView
    executableVersion() noexcept;

private:
    /// @brief Unwraps the result of get(...), calling abort if it is nullopt.
    /// @note  This is done in its own function rather than inline to make unit testing easier.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::StringView
    unwrapOrAbort(ara::core::Optional<ara::core::StringView> optValue, const char* abortMessage) noexcept;

    // arbitrary value that should be big enough for all our cached environment values
    static constexpr std::size_t MAX_ENV_VALUE_SIZE { 4096U };
};

}  // namespace utils

#endif  // UTILS_ENVIRONMENT_H
