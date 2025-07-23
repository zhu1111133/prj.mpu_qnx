#ifndef MOCK_CRYPTO_PROVIDER_REGISTRY_HPP_
#define MOCK_CRYPTO_PROVIDER_REGISTRY_HPP_

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "AraCoreResultHelper.hpp"
#include "providers/CryptoProviderRegistryFactory.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace test
{
class MockCryptoProviderRegistry : public CryptoProviderRegistry
{
public:
    static MockCryptoProviderRegistry* mPtr;

    MockCryptoProviderRegistry()
    {
        mPtr = this;
        ON_CALL(*this, GetFactory).WillByDefault(testing::Return(nullptr));
    }
    ~MockCryptoProviderRegistry()
    {
        mPtr = nullptr;
    }

    MOCK_METHOD(const Factory*,
                GetFactory,
                (ara::crypto::ipc::crypto_providers::CryptoProviderId provider));
};
} // namespace test
} // namespace providers
} // namespace crypto
} // namespace svc
#endif
