#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_VERIFIERIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_VERIFIERIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/Verifier.hpp"

#include <optional>

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{

class VerifierImpl : public Verifier
{
public:
    VerifierImpl(svc::crypto::ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~VerifierImpl();

    ara::crypto::CryptoErrc SetKey(std::uint32_t id) override;

    ara::crypto::CryptoErrc Verify(ara::crypto::ReadOnlyMemRegion value,
                      ara::crypto::ReadOnlyMemRegion signature,
                      ara::crypto::ReadOnlyMemRegion context,
                      bool& result) const noexcept override;

    ara::crypto::CryptoErrc VerifyPrehashed(ara::crypto::CryptoAlgId hashAlgId,
                               ara::crypto::ReadOnlyMemRegion hashValue,
                               std::uint32_t signatureId,
                               ara::crypto::ReadOnlyMemRegion context,
                               bool& result) const noexcept override;

    ara::crypto::CryptoErrc VerifyPrehashed(std::uint64_t hashFuncId,
                               std::uint32_t signatureId,
                               ara::crypto::ReadOnlyMemRegion context,
                               bool& result) const noexcept override;

    ara::crypto::CryptoErrc VerifyPrehashed(std::uint64_t hashFuncId,
                               ara::crypto::ReadOnlyMemRegion signature,
                               ara::crypto::ReadOnlyMemRegion context,
                               bool& result) const noexcept override;

private:
    svc::crypto::ksp::IKeyStorageProvider& mKsp;

    std::uint32_t mKeyId{0};
    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
