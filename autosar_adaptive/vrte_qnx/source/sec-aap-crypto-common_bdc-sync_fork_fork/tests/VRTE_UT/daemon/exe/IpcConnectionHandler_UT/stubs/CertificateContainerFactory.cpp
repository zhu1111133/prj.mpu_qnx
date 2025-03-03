#include "certificates/CertificateContainerFactory.hpp"

#include "MockCertManagerConfig.hpp"
#include "MockCertificateContainer.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{

CertificateContainerFactory& CertificateContainerFactory::GetInstance()
{
    static CertificateContainerFactory instance;
    return instance;
}

testing::NiceMock<MockCertManagerConfig> certManagerConfig;

CertificateContainerFactory::CertificateContainerFactory(): mConfig{certManagerConfig}
{
    mCertContainer.push_back(std::make_unique<testing::NiceMock<MockCertificateContainer>>());
    mCertContainerByCryptoProviderHandle.insert(
        {ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, *mCertContainer.back()});
}

ara::core::Result<std::reference_wrapper<ICertificateContainer>>
CertificateContainerFactory::Get(ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const
{
    ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderId{provider};
    if (cryptoProviderId == ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED)
    {
        cryptoProviderId = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;
    }
    auto it = mCertContainerByCryptoProviderHandle.find(cryptoProviderId);
    if (it == mCertContainerByCryptoProviderHandle.end())
        return ara::core::Result<std::reference_wrapper<ICertificateContainer>>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument);
    return std::ref(it->second);
}

bool CertificateContainerFactory::init(const std::string& certstorePathPrefix)
{
    return true;
}

} // namespace certstore
} // namespace crypto
} // namespace svc
