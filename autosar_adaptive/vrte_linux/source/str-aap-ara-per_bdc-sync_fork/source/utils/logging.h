/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_LOGGING_H
#define UTILS_LOGGING_H

#include <ara/core/string_view.h>
#include <ara/log/logger.h>

namespace utils
{
static ara::log::Logger& Log { ara::log::CreateLogger("PER", "ARA-PER logging context", ara::log::LogLevel::kVerbose) };

namespace _detail
{

#define ARA_PER_PRETTY_FUNCTION                                                 \
    ({                                                                          \
        constexpr const char* data = +__PRETTY_FUNCTION__;                      \
        constexpr std::size_t size = (sizeof __PRETTY_FUNCTION__) - 1U;         \
        constexpr ara::core::StringView sv(data, size);                         \
        constexpr auto name = ::utils::_detail::_compactPrettyFunctionImpl(sv); \
        name;                                                                   \
    })

/// @brief Custom __PRETTY_FUNCTION__ without parameters or return type.
inline constexpr ara::core::StringView
_compactPrettyFunctionImpl(ara::core::StringView prettyFunctionName) noexcept
{
    // examples:
    // int main()
    // T<U, X>::T() [with U = int; X = std::vector]
    // void T<U, X>::operator[](int (*)()) [with U = int; X = std::vector]
    // void {anonymous}::T<U, X>::operator[](int (*)()) [with U = int; X = std::vector]
    // void ns::detail::T<U, X>::operator[](int (*)()) [with U = int; X = std::vector]
    const char* p = prettyFunctionName.data();

    // remove template types: [with U = int; X = std::vector]
    std::size_t endPos = 0U;
    for (; endPos < prettyFunctionName.size(); ++endPos)
    {
        // check it's not operator[]
        if (p[endPos] == '[' && p[endPos - 1U] == ' ')
        {
            // put endPos on space before [
            --endPos;
            break;
        }
    }
    // endPos points to space before [

    // remove params: (int (*)())
    // put endPos on final closing bracket
    --endPos;
    std::ptrdiff_t stackSize = 1;
    for (; stackSize > 0; --endPos)
    {
        if (p[endPos - 1U] == ')')
        {
            ++stackSize;
        }
        else if (p[endPos - 1U] == '(')
        {
            --stackSize;
        }
    }
    // endPos points to opening bracket

    // remove function: ::operator[] or main()
    std::size_t startPos = endPos;
    while (p[startPos - 1U] != ':' && p[startPos - 1U] != ' ')
    {
        --startPos;
    }
    // startPos points to first character in name (e.g. o or m)

    // remove characters until space or > (check for template type)
    while (startPos != 0U && p[startPos - 1U] != ' ' && p[startPos - 1U] != '>')
    {
        --startPos;
    }

    // remove template params: T<U, X>
    if (startPos != 0U && p[startPos - 1U] == '>')
    {
        while (p[startPos--] != '<')
            ;
    }

    // remove all namespaces
    while (startPos != 0U && p[startPos - 1U] != ' ')
    {
        --startPos;
    }

    // finished
    return prettyFunctionName.substr(startPos, endPos - startPos);
}

}  // namespace _detail
}  // namespace utils

#endif  // UTILS_LOGGING_H
