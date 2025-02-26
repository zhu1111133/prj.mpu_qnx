#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_MACIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_MACIMPL_HPP_

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/Mac.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class MacImpl : public Mac
{
public:
    MacImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~MacImpl();

    MacImpl(const MacImpl&) = delete;
    MacImpl& operator=(const MacImpl&) = delete;
    MacImpl(MacImpl&&) = delete;
    MacImpl& operator=(MacImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t id,
                                   const ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion in) override;

    ara::crypto::CryptoErrc Start(const std::uint32_t objId) override;

    ara::crypto::CryptoErrc Update(const ara::crypto::ReadOnlyMemRegion in) override;

    ara::crypto::CryptoErrc Update(const std::uint32_t objId) override;

    ara::crypto::CryptoErrc Finish(bool makeSignature,
                                   size_t& outSize,
                                   ara::crypto::cryp::CryptoObject::COIdentifier& outCoid) override;

    ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc
    Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result) override;

    ara::core::Result<bool>
    Verify(ara::crypto::ReadOnlyMemRegion dataIn,
           std::size_t truncationLength,
           ara::crypto::ReadOnlyMemRegion expectedMAC,
           ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept override;

    ara::core::Result<std::size_t>
    Generate(ara::crypto::ReadOnlyMemRegion dataIn,
             std::size_t truncationLength,
             ara::crypto::ReadWriteMemRegion out,
             ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept override;

private:
    ara::crypto::CryptoErrc createSignature(size_t& outSize,
                                            ara::crypto::cryp::CryptoObject::COIdentifier& outCoid);

    ksp::IKeyStorageProvider& mKsp;
    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
    std::uint32_t mKeyId{0U};
    std::vector<std::uint8_t> mMsg{};
    std::array<std::uint8_t, api::utils::AES_BLOCK_SIZE_16> mDigest{};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
