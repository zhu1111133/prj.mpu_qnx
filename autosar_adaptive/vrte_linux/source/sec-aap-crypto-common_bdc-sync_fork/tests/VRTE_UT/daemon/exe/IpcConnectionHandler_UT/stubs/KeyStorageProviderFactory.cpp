#include "ksp/KeyStorageProviderFactory.hpp"

#include "MockKeyStorageProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace keystore
{

KeyStorageProviderFactory::KeyStorageProviderFactory(): m_config(config::GetInstance())
{
    m_keyStorageProvider.emplace_back(
        new testing::NiceMock<ara::crypto::daemon::test::MockKeyStorageProvider>);
    m_keyStorageProvidersByCryptoProviderHandle.insert({
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        *m_keyStorageProvider.back(),
    });
}

KeyStorageProviderFactory& KeyStorageProviderFactory::GetInstance()
{
    static KeyStorageProviderFactory instance;
    return instance;
}

ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
KeyStorageProviderFactory::Get(const ara::core::InstanceSpecifier& iSpec, uid_t peerUid) const
{
    return ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
        ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
KeyStorageProviderFactory::Get(KeySlotIdType keySlotId) const
{
    return ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
        ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
KeyStorageProviderFactory::Get(ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderHandle) const
{
    auto ksp = m_keyStorageProvidersByCryptoProviderHandle.find(cryptoProviderHandle);
    if (ksp != m_keyStorageProvidersByCryptoProviderHandle.end())
    {
        return std::ref(ksp->second);
    }
    return ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
        ara::crypto::CryptoErrc::kUnsupported);
}

bool KeyStorageProviderFactory::init()
{
    return true;
}

} // namespace keystore
} // namespace crypto
} // namespace svc
