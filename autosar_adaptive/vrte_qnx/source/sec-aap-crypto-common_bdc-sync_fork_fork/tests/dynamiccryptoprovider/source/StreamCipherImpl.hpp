#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_STREAMCIPHERIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_STREAMCIPHERIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/StreamCipher.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class StreamCipherImpl : public StreamCipher
{
public:
    StreamCipherImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~StreamCipherImpl();

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId,
                                   const ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion iv) override;

    ara::crypto::CryptoErrc Start(const std::uint32_t objId) override;

    ara::crypto::CryptoErrc Seek(const std::int64_t offset, const bool fromBegin) override;

    ara::crypto::CryptoErrc ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                          ara::crypto::ReadWriteMemRegion out) override;

    ara::crypto::CryptoErrc
    ProcessSingleShot(const ara::crypto::ReadWriteMemRegion dataOut,
                      const ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) override;

    ara::crypto::CryptoErrc FinishBlock(const ara::crypto::ReadOnlyMemRegion in,
                                        ara::crypto::ReadWriteMemRegion out) override;

private:
    ksp::IKeyStorageProvider& mKsp;
    ara::crypto::CryptoAlgId mAlgId{};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
