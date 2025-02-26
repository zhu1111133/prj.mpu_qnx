#ifndef DAEMON_MOCKS_MOCKKEYSTORAGEPROVIDERFACTORY_HPP
#define DAEMON_MOCKS_MOCKKEYSTORAGEPROVIDERFACTORY_HPP

#include <gmock/gmock.h>
#include <vector>
#define private public
#include "ksp/KeyStorageProviderFactory.hpp"
#undef private
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/IKeyStorageProvider.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto::ksp;

class MockKeyStorageProviderFactory
{
public:
    static MockKeyStorageProviderFactory* s_mockKSPFactory;
    MockKeyStorageProviderFactory()
    {
        s_mockKSPFactory = this;
    }
    virtual ~MockKeyStorageProviderFactory()
    {
        s_mockKSPFactory = nullptr;
    }

    MOCK_METHOD(IKeyStorageProvider&,
                GetKeyStorageProvider,
                ());
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
