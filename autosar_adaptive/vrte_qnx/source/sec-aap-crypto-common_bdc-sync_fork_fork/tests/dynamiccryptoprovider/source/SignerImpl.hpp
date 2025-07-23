#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_SIGNERIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_SIGNERIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/Signer.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{

class SignerImpl : public Signer
{
public:
    SignerImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~SignerImpl();

    ara::crypto::CryptoErrc SetKey(std::uint32_t id) override;

    ara::crypto::CryptoErrc
    Sign(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc
    SignPreHashed(std::uint64_t hashFuncId,
                  ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                  size_t& signatureSize) override;

    ara::crypto::CryptoErrc
    SignPreHashedWithValue(const ara::crypto::ReadOnlyMemRegion in,
                           ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                           size_t& signatureSize) override;

private:
    ksp::IKeyStorageProvider& mKsp;
    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
