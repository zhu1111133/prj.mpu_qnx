#include "../mocks/MockKeyStorageProviderFactory.hpp"
#include "StubConfigFactoryEcucfg.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/KeyStorageProviderFactory.hpp"

using namespace svc::crypto::ksp;
using namespace ara::crypto;
using namespace ara::crypto::daemon::test;

KeyStorageProviderFactory::KeyStorageProviderFactory()
{
}

MockKeyStorageProviderFactory* MockKeyStorageProviderFactory::s_mockKSPFactory = nullptr;

svc::crypto::ksp::IKeyStorageProvider&
KeyStorageProviderFactory::GetKeyStorageProvider()
{
    return MockKeyStorageProviderFactory::s_mockKSPFactory->GetKeyStorageProvider();
}
