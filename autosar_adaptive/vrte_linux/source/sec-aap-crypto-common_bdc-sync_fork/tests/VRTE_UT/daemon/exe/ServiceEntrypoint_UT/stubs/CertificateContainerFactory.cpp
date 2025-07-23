#include "certificates/CertificateContainerFactory.hpp"

#include "MockCertManagerConfig.hpp"
#include "MockCertificateContainer.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

bool certFactoryInitFails = false;

}
} // namespace daemon
} // namespace crypto
} // namespace ara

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
        {ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, *mCertContainer.back()});
}

ara::core::Result<std::reference_wrapper<ICertificateContainer>>
CertificateContainerFactory::Get(ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderHandle) const
{
    auto it = mCertContainerByCryptoProviderHandle.find(cryptoProviderHandle);
    if (it == mCertContainerByCryptoProviderHandle.end())
        return ara::core::Result<std::reference_wrapper<ICertificateContainer>>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument);
    return std::ref(it->second);
}

bool CertificateContainerFactory::init(const std::string& certstorePathPrefix)
{
    return !ara::crypto::daemon::ut::certFactoryInitFails;
}

} // namespace certstore
} // namespace crypto
} // namespace svc
