/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_SRC_PKCS7PADDING_HPP
#define CRYPTO_API_SRC_PKCS7PADDING_HPP

#include <cstdint>
#include <vector>

#include "CryptoGlobalMemoryPool.hpp"
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace padding
{
/// Perform PKCS7 padding
class Pkcs7 final
{
public:
    explicit Pkcs7(size_t blockSize): mBlockSize{blockSize}
    {
    }

    /// append required padding to given data
    core::Result<void> Pad(PmrVector<std::uint8_t>& data) const
    {
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] Overflow not possible. "data.size() % mBlockSize" is always smaller than "mBlockSize".
        const size_t padding{mBlockSize - data.size() % mBlockSize};

        // coverity[autosar_cpp14_a4_7_1_violation] static_cast<uint8_t>(padding) cannot lead to data loss.
        static_cast<void>(data.insert(data.cend(), padding, static_cast<uint8_t>(padding)));

        //clang-format on
        return {};
    }

    /// return given data without padding or error if padding is not valid
    core::Result<core::Vector<core::Byte>> Unpad(const core::Vector<core::Byte>& data) const
    {
        // check if input has a valid size
        if (data.empty() || (data.size() % mBlockSize != 0U))
        {
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
        }
        const uint8_t padding{static_cast<uint8_t>(data.back())};
        // check if padding is valid
        if ((padding < 1U) || (padding > mBlockSize))
        {
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidArgument);
        }
        core::Vector<core::Byte> result{};
        //SEM: Changed from vector::assign to vector::insert to avoid compiler warning (error) w.r.t. null argument 1
        //result.assign(data.begin(), data.end() - static_cast<long>(padding));
        result.insert(result.end(), data.begin(), data.end() - static_cast<long>(padding));
        return result;
    }

private:
    size_t mBlockSize{0U};
};

} // namespace padding
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
