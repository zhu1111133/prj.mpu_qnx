//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef PIPC_SA_UTILS_STRINGVIEW_HPP
#define PIPC_SA_UTILS_STRINGVIEW_HPP

#include <cstring>
#include <iostream>

#if defined(PIPC_SA_USE_ARA_DEPS)
#    include "ara/log/logger.h"
#endif

namespace pipc_sa
{
namespace utils
{
/**
 * @brief String reference.
 *
 */
class StringView
{
public:
    /**
     * @brief Construct a new String View object.
     */
    explicit StringView(const char* str) noexcept : str_(str)
    {
    }

    /**
     * @brief Returns the length of the string
     *
     * @return size_t
     */
    size_t length() const noexcept
    {
        return std::strlen(data());
    }

    bool isValid() const noexcept
    {
        return str_ != nullptr;
    }

    /**
     * @brief Returns the underlying data.
     */
    const char* data() const noexcept
    {
        return str_;
    }

private:
    const char* str_{nullptr};
};

#if defined(PIPC_SA_USE_ARA_DEPS)
/**
 * @brief Operator << to be able to use ara::log with StringView.
 */
inline ara::log::LogStream& operator<<(ara::log::LogStream& stream, StringView str)
{
    stream << str.data();
    return stream;
}
#else
/**
 * @brief Operator << to be able to use std::cout with StringView.
 */
inline std::ostream& operator<<(std::ostream& stream, StringView str)
{
    stream << str.data();
    return stream;
}
#endif

/**
 * @brief Operator == to be able to compare StringView.
 */
inline bool operator==(StringView str1, StringView str2)
{
    return strcmp(str1.data(), str2.data()) == 0;
}

/**
 * @brief Operator != to be able to compare StringView.
 */
inline bool operator!=(StringView str1, StringView str2)
{
    return !(str1 == str2);
}

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_STRINGVIEW_HPP
