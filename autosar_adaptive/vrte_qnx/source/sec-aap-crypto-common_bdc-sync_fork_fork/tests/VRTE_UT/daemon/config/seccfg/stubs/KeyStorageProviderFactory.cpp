#include "ksp/KeyStorageProviderFactory.hpp"

#include "MockKeyStorageProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace ksp
{
KeyStorageProviderFactory::KeyStorageProviderFactory()
{
}

IKeyStorageProvider&
KeyStorageProviderFactory::GetKeyStorageProvider()
{
    static std::unique_ptr<IKeyStorageProvider> instance = std::make_unique<testing::NiceMock<ara::crypto::daemon::test::MockKeyStorageProvider>>();;
    return std::ref(*instance);
}

} // namespace ksp
} // namespace crypto
} // namespace svc
