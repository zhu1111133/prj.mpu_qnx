#ifndef CRYPTO_API_SAFEMEMFUNCTIONS_HPP
#define CRYPTO_API_SAFEMEMFUNCTIONS_HPP

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>

#include "ara/core/result.h"
#include "ara/core/span.h"
#include "ara/crypto/common/crypto_error_domain.h"

#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace util
{
namespace safemem
{

/// @brief Safe version of memcpy
///
/// @details Checks destination and source to be not null and their size not zero.
/// It also checks that the count is not zero or bigger than destination size or source size.
///
/// @param dest The destination container(core::Span,core::Vector etc.)
/// @param src The source container(core::Span,core::Vector etc.)
/// @param count The number of bytes to copy from source to destination
///
/// @return Empty result on succesful copy, result containing and error on failure
///
// clang-format off
// RULECHECKER_comment(3, 1, check_cheap_to_copy_in_parameter, "cannot pass by value since it can receive types which are not cheap to copy", true)
// clang-format on
template<typename D, typename S>
core::Result<void> Copy(D& dest, const S& src, size_t count)
{
    static_assert(std::is_same<typename D::value_type, uint8_t>() ||
                      std::is_same<typename D::value_type, char>() ||
                      std::is_same<typename D::value_type, core::Byte>(),
                  "dest value_type must be uint8_t or core::Byte");

    static_assert(std::is_same<typename S::value_type, uint8_t>() ||
                      std::is_same<typename S::value_type, char>() ||
                      std::is_same<typename S::value_type, core::Byte>(),
                  "src value_type must be uint8_t or core::Byte");

    if (count == 0U)
    {
        LOG_ERROR << "count is zero";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    if (core::size(dest) == 0U)
    {
        LOG_ERROR << "dest size is 0";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (core::data(dest) == nullptr)
    {
        LOG_ERROR << "dest ptr is null";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    if (core::size(src) == 0U)
    {
        LOG_ERROR << "src size is 0";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (core::data(src) == nullptr)
    {
        LOG_ERROR << "src ptr is null";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    if (count > core::size(dest))
    {
        LOG_ERROR << "count(" << count << ") > dest size(" << core::size(dest) << ")";
        return core::Result<void>::FromError(CryptoErrc::kInsufficientCapacity);
    }
    if (count > core::size(src))
    {
        LOG_ERROR << "count(" << count << ") > src size(" << core::size(src) << ")";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    static_cast<void>(memcpy(core::data(dest), core::data(src), count));

    return {};
}

} // namespace safemem
} // namespace util
} // namespace crypto
} // namespace ara

#endif
