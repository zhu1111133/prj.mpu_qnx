#include "KeyStorageProviderFactory.hpp"

#include <functional>

#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"

#include "ksp/KeySlotManager.hpp"
#include "ksp/KeyStorageProvider.hpp"
#include "ksp/MemoryManagerHeap.hpp"
#include "ksp/RamKeyContainer.hpp"

#include "config/ConfigFactory.hpp"

#include "util/CryptoLog.hpp"

using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace keystore
{
KeyStorageProviderFactory::KeyStorageProviderFactory(): m_config(config::GetInstance())
{
}

KeyStorageProviderFactory& KeyStorageProviderFactory::GetInstance()
{
    static KeyStorageProviderFactory instance;
    return instance;
}

ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
KeyStorageProviderFactory::Get(const ara::core::InstanceSpecifier& iSpec, uid_t peerUid) const
{
    auto keySlotId = m_config.getKeySlotId(iSpec, peerUid);
    if (keySlotId.HasValue())
    {
        return Get(*keySlotId);
    }
    return ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
        CryptoErrc::kUnsupported);
}

ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
KeyStorageProviderFactory::Get(KeySlotIdType keySlotId) const
{
    auto providerHandle = m_config.getAssociatedProviderHandle(keySlotId);
    if (providerHandle.HasValue())
    {
        return Get(*providerHandle);
    }
    return ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
        CryptoErrc::kUnsupported);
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
        CryptoErrc::kUnsupported);
}

bool KeyStorageProviderFactory::init()
{
    // TODO: This needs to be refactored -> Propably some portitions need to be part of generated
    // code
    std::shared_ptr<IMemoryManager> pMemoryManager = std::make_shared<MemoryManagerHeap>();
    std::shared_ptr<IRamKeyContainer> pramKeyContainer =
        std::make_shared<RamKeyContainer>(pMemoryManager);
    std::shared_ptr<IKeySlotManager> pkeySlotManager =
        std::make_shared<KeySlotManager>(pMemoryManager, pramKeyContainer);

    m_keyStorageProvider.emplace_back(std::make_unique<KeyStorageProvider>(pMemoryManager,
                                                             pramKeyContainer,
                                                             pkeySlotManager,
                                                             config::GetInstance()));
    m_keyStorageProvidersByCryptoProviderHandle.insert(
        {ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, *m_keyStorageProvider.back()});
    m_keyStorageProvider.emplace_back(std::make_unique<KeyStorageProvider>(pMemoryManager,
                                                             pramKeyContainer,
                                                             pkeySlotManager,
                                                             config::GetInstance()));

    m_keyStorageProvidersByCryptoProviderHandle.insert(
        {ara::crypto::ipc::crypto_providers::DUMMY_CP, *m_keyStorageProvider.back()});
    return true;
}

} // namespace keystore
} // namespace crypto
} // namespace svc
