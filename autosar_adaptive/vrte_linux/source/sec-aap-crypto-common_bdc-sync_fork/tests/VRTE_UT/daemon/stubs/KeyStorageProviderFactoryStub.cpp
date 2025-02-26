#include "../mocks/MockKeyStorageProviderFactory.hpp"
#include "StubConfigFactoryEcucfg.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/KeyStorageProviderFactory.hpp"

using namespace svc::crypto::keystore;
using namespace ara::crypto;
using namespace ara::crypto::daemon::test;

KeyStorageProviderFactory::KeyStorageProviderFactory(): m_config(config::GetInstance())
{
}

MockKeyStorageProviderFactory* MockKeyStorageProviderFactory::s_mockKSPFactory = nullptr;

KeyStorageProviderFactory& KeyStorageProviderFactory::GetInstance()
{
    return MockKeyStorageProviderFactory::s_mockKSPFactory->GetInstance();
}

ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
KeyStorageProviderFactory::Get(KeySlotIdType keySlotId) const
{
    return MockKeyStorageProviderFactory::s_mockKSPFactory->Get(keySlotId);
}

ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
KeyStorageProviderFactory::Get(ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderHandle) const
{
    return MockKeyStorageProviderFactory::s_mockKSPFactory->Get(cryptoProviderHandle);
}

ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
KeyStorageProviderFactory::Get(const ara::core::InstanceSpecifier& iSpec, uid_t peerUid) const
{
    return MockKeyStorageProviderFactory::s_mockKSPFactory->Get(iSpec, peerUid);
}
