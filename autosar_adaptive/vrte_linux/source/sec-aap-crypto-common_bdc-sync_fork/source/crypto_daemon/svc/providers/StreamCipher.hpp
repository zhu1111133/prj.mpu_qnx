#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_STREAMCIPHER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_STREAMCIPHER_HPP_

#include <memory>

#include "ara/crypto/common/base_id_types.h"

namespace svc
{
namespace crypto
{
namespace providers
{
class StreamCipher
{
public:
    using Uptr = std::unique_ptr<StreamCipher>;

    StreamCipher() = default;

    virtual ~StreamCipher() = default;

    virtual ara::crypto::CryptoErrc CtrEncrypt(const std::uint8_t* in,
                                               const size_t inSize,
                                               std::uint8_t* out,
                                               const size_t outSize) = 0;

    virtual ara::crypto::CryptoErrc CtrDecrypt(const std::uint8_t* in,
                                               const size_t inSize,
                                               std::uint8_t* out,
                                               const size_t outSize) = 0;

    virtual ara::crypto::CryptoErrc CtrSetKey(const std::uint32_t iKeyId,
                                              ara::crypto::CryptoTransform transform) = 0;

    virtual ara::crypto::CryptoErrc CtrSetIV(const std::uint8_t* iIV, const size_t sizeIV) = 0;

    virtual ara::crypto::CryptoErrc CtrSetIV(const std::uint32_t iKeyId) = 0;

    virtual ara::crypto::CryptoErrc CtrSeek(const std::int64_t offset, bool fromBegin) = 0;

    virtual ara::crypto::CryptoErrc CbcEncrypt(const std::uint8_t* in,
                                               const size_t inSize,
                                               std::uint8_t* out,
                                               const size_t outSize) = 0;

    virtual ara::crypto::CryptoErrc CbcDecrypt(const std::uint8_t* in,
                                               const size_t inSize,
                                               std::uint8_t* out,
                                               const size_t outSize) = 0;

    virtual ara::crypto::CryptoErrc CbcSetKey(const std::uint32_t iKeyId,
                                              ara::crypto::CryptoTransform transform) = 0;

    virtual ara::crypto::CryptoErrc CbcSetIV(const std::uint8_t* iIV, const size_t sizeIV) = 0;

    virtual ara::crypto::CryptoErrc CbcSetIV(const std::uint32_t iKeyId) = 0;

protected:
    StreamCipher(const StreamCipher&) = default;
    StreamCipher& operator=(const StreamCipher&) = default;
    StreamCipher(StreamCipher&&) = default;
    StreamCipher& operator=(StreamCipher&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
