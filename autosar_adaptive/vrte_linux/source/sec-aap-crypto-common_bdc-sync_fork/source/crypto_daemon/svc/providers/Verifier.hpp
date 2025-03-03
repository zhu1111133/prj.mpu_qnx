#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_VERIFIER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_VERIFIER_HPP_

#include <memory>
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
class Verifier
{
public:
    using Uptr = std::unique_ptr<Verifier>;

    Verifier() = default;

    virtual ~Verifier() = default;

    virtual ara::crypto::CryptoErrc SetKey(std::uint32_t id) = 0;

    virtual ara::crypto::CryptoErrc Verify(ara::crypto::ReadOnlyMemRegion value,
                                           ara::crypto::ReadOnlyMemRegion signature,
                                           ara::crypto::ReadOnlyMemRegion context,
                                           bool& result) const noexcept = 0;

    virtual ara::crypto::CryptoErrc VerifyPrehashed(ara::crypto::CryptoAlgId hashAlgId,
                                                    ara::crypto::ReadOnlyMemRegion hashValue,
                                                    std::uint32_t signatureId,
                                                    ara::crypto::ReadOnlyMemRegion context,
                                                    bool& result) const noexcept = 0;

    virtual ara::crypto::CryptoErrc VerifyPrehashed(std::uint64_t hashFuncId,
                                                    std::uint32_t signatureId,
                                                    ara::crypto::ReadOnlyMemRegion context,
                                                    bool& result) const noexcept = 0;

    virtual ara::crypto::CryptoErrc VerifyPrehashed(std::uint64_t hashFuncId,
                                                    ara::crypto::ReadOnlyMemRegion signature,
                                                    ara::crypto::ReadOnlyMemRegion context,
                                                    bool& result) const noexcept = 0;

protected:
    Verifier(const Verifier&) = default;
    Verifier& operator=(const Verifier&) = default;
    Verifier(Verifier&&) = default;
    Verifier& operator=(Verifier&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
