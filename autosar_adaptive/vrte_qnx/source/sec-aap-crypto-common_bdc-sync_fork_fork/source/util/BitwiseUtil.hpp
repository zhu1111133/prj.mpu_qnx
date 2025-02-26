/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_UTIL_BITWISE_UTIL_HPP
#define CRYPTO_UTIL_BITWISE_UTIL_HPP

#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"
#include "ara/core/result.h"
#include "ara/core/span.h"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{

/// Compare numBits from both byte spans(starting with MSB for the last byte)
inline ara::core::Result<bool>
BitwiseCompare(ara::core::Span<const uint8_t> l, ara::core::Span<const uint8_t> r, size_t numBits)
{
    // get number of full bytes
    const auto numBytes = numBits / 8U;

    // get extra bits for last byte
    const auto extraBits = static_cast<uint8_t>(numBits % 8U);

    // check if numBits overflows buffers
    const auto expectedLen = (extraBits == 0U) ? numBytes : numBytes + 1U;
    if (expectedLen > l.size())
    {
        LOG_ERROR << "requested numBits overflows lhs span";
        return ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
    if (expectedLen > r.size())
    {
        LOG_ERROR << "requested numBits overflows rhs span";
        return ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    uint8_t result{0U};

    // compare full bytes
    for (size_t i{0U}; i < numBytes; ++i)
    {
        result = result | (l[i] ^ r[i]);
    }

    // stop if no extra bits
    if (extraBits == 0U)
    {
        return result == 0;
    }

    // take extra bits starting with MSB
    const auto mask = static_cast<uint8_t>(0xff << (8U - extraBits));

    // compare last byte
    result = result | ((l[numBytes] & mask) ^ (r[numBytes] & mask));

    return result == 0U;
}

/// Copy numBits from in to out(starting with MSB for the last byte)
inline ara::core::Result<size_t>
BitwiseCopy(ara::core::Span<uint8_t> out, ara::core::Span<const uint8_t> in, size_t numBits)
{
    const auto numBytes = numBits / 8;

    // copy full bytes
    if (numBytes != 0U)
    {
        const auto result = ara::crypto::util::safemem::Copy(out, in, numBytes);
        if (!result)
        {
            LOG_ERROR << "failed to copy full bytes";
            return ara::core::Result<size_t>::FromError(result.Error());
        }
    }

    // check for extra bits
    const auto extraBits = static_cast<uint8_t>(numBits % 8U);
    if (extraBits == 0U)
    {
        // stop if no extra bits
        return {numBytes};
    }

    // check if there's enough space in out for extra bits
    if ((numBytes + 1) > out.size())
    {
        LOG_ERROR << "no space in output for last byte";
        return ara::core::Result<size_t>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    // take numBits starting with MSB and set them into out
    const auto mask = static_cast<uint8_t>(0xff << (8U - extraBits));
    out[numBytes] = in[numBytes] & mask;

    return numBytes + 1;
}

} // namespace crypto
} // namespace ara

#endif
