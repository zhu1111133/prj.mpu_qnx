#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYWRAPPER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYWRAPPER_HPP_

#include <memory>

#include "crypto_error_domain.h"
#include "datastore/KeyWrapper.hpp"
#include "guid.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
class KeyWrapper
{
public:
    using Uptr = std::unique_ptr<KeyWrapper>;

    KeyWrapper() = default;

    virtual ~KeyWrapper() = default;

    virtual ara::crypto::CryptoErrc SetKey(std::uint32_t id) = 0;
    virtual ara::crypto::CryptoErrc
    WrapKeyMaterial(std::uint32_t objId, std::uint8_t* out, size_t& outSize) = 0;
    virtual ara::crypto::CryptoErrc UnwrapSeed(const std::uint8_t* in,
                                               size_t inSize,
                                               std::uint64_t algId,
                                               std::uint32_t allowedUsage,
                                               std::uint32_t& keyId,
                                               ara::crypto::Guid& generator,
                                               std::size_t& keyActualSize,
                                               std::uint64_t& version) = 0;
    virtual ara::crypto::CryptoErrc UnwrapKey(const std::uint8_t* in,
                                              size_t inSize,
                                              std::uint64_t algId,
                                              std::uint32_t allowedUsage,
                                              std::uint32_t& keyId1,
                                              std::uint32_t& keyId2,
                                              ara::crypto::Guid& generator,
                                              std::size_t& keyActualSize1,
                                              std::size_t& keyActualSize2,
                                              std::uint64_t& version) = 0;

    virtual ara::crypto::CryptoErrc
    UnwrapData(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) = 0;
    virtual ara::crypto::CryptoErrc
    WrapData(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) = 0;

    void SetDataWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper)
    {
        mDataWrapper = dataWrapper;
    }

protected:
    KeyWrapper(const KeyWrapper&) = default;
    KeyWrapper& operator=(const KeyWrapper&) = default;
    KeyWrapper(KeyWrapper&&) = default;
    KeyWrapper& operator=(KeyWrapper&&) = default;

    datastore::keywrapper::DataWrapper::Sptr mDataWrapper{};
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
