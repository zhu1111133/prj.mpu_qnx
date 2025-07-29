#ifndef CRYPTO_API_SRC_PKCS7PADDING_HPP
#define CRYPTO_API_SRC_PKCS7PADDING_HPP

#include <cstdint>
#include <vector>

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
    void Pad(std::vector<uint8_t>& data) const
    {
        const auto padding = mBlockSize - data.size() % mBlockSize;
        static_cast<void>(data.insert(data.end(), padding, static_cast<uint8_t>(padding)));
    }

    /// return given data without padding or error if padding is not valid
    core::Result<core::Vector<core::Byte>> Unpad(const core::Vector<core::Byte>& data) const
    {
        // check if input has a valid size
        if (data.empty() || (data.size() % mBlockSize != 0U))
        {
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
        }
        const auto padding = static_cast<uint8_t>(data.back());
        // check if padding is valid
        if ((padding < 1U) || (padding > mBlockSize))
        {
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidArgument);
        }
        core::Vector<core::Byte> result;
        result.assign(data.begin(), data.end() - static_cast<long>(padding));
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
